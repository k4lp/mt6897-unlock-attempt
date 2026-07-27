param(
    [string]$ComPort = '',
    [string]$PackDirectory = 'C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6',
    [string]$AuthFile = 'C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\auth_sv5.auth',
    [string]$OutputDirectory = 'C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out',
    [int]$WaitSeconds = 180
)

$ErrorActionPreference = 'Stop'

# Re-enter through 32-bit Windows PowerShell because all native V6 DLLs are x86.
if ([IntPtr]::Size -ne 4) {
    $powershell32 = Join-Path $env:WINDIR 'SysWOW64\WindowsPowerShell\v1.0\powershell.exe'
    $childArguments = @(
        '-NoProfile',
        '-ExecutionPolicy', 'Bypass',
        '-File', $PSCommandPath,
        '-PackDirectory', $PackDirectory,
        '-AuthFile', $AuthFile,
        '-OutputDirectory', $OutputDirectory,
        '-WaitSeconds', [string]$WaitSeconds
    )
    if (-not [string]::IsNullOrWhiteSpace($ComPort)) {
        $childArguments += @('-ComPort', $ComPort)
    }
    & $powershell32 @childArguments
    exit $LASTEXITCODE
}

# Refuse to run unless the original Xiaomi signer exists.
$accountAuth = Get-Process -Name 'account_auth' -ErrorAction SilentlyContinue
if ($null -eq $accountAuth) {
    throw 'account_auth.exe is not running; start and authenticate the original Xiaomi signer first.'
}

# Compile the x86 host before waiting so no startup work consumes the short
# BROM enumeration window after the MediaTek port appears.
$source = Join-Path $PSScriptRoot 'NativeV6ConnectOnly.cs'
Add-Type -Path $source

# Detect the short-lived BROM device through PnP. Win32_SerialPort omits this
# MediaTek driver on this machine even while Device Manager shows its COM port.
function Find-BromPort {
    $devices = Get-PnpDevice -PresentOnly -ErrorAction SilentlyContinue |
        Where-Object {
            $_.InstanceId -match 'VID_0E8D&PID_0003' -or
            $_.FriendlyName -match 'MediaTek USB Port'
        }

    foreach ($device in $devices) {
        if ($device.FriendlyName -match '\((COM\d+)\)') {
            return [pscustomobject]@{
                DeviceID = $Matches[1]
                Name = $device.FriendlyName
                PNPDeviceID = $device.InstanceId
            }
        }
    }
    return $null
}

$port = $null
if ([string]::IsNullOrWhiteSpace($ComPort)) {
    $deadline = [DateTime]::UtcNow.AddSeconds($WaitSeconds)
    while ($null -eq $port -and [DateTime]::UtcNow -lt $deadline) {
        $port = Find-BromPort
        if ($null -eq $port) {
            Write-Host "`r[v6] Waiting for MediaTek BROM VID_0E8D&PID_0003..." -NoNewline
            Start-Sleep -Milliseconds 100
        }
    }
    Write-Host
    if ($null -eq $port) {
        throw "MediaTek BROM did not appear within $WaitSeconds seconds."
    }
    $ComPort = $port.DeviceID
}
else {
    $ComPort = $ComPort.Trim().ToUpperInvariant()
    if ($ComPort -notmatch '^COM\d+$') {
        throw "Invalid COM port '$ComPort'. Expected a value such as COM6."
    }
    $port = [pscustomobject]@{
        DeviceID = $ComPort
        Name = "pre-armed $ComPort"
        PNPDeviceID = ''
    }
}

Write-Host '[v6] Original account_auth signer is running.'
Write-Host "[v6] Target: $($port.Name)"
Write-Host '[v6] No enter-mode, execute-command, DA upload, or storage API is present in this host.'

try {
    [XiaomiMtkAuth.NativeV6ConnectOnly]::Run(
        $PackDirectory,
        $ComPort,
        $AuthFile,
        $OutputDirectory,
        $WaitSeconds
    )
}
catch {
    Write-Error $_
    exit 1
}
