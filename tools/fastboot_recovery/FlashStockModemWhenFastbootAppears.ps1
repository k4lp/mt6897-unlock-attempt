[CmdletBinding()]
param(
    [switch]$ArmFlash,
    [string]$FastbootPath = 'C:\platform-tools\fastboot.exe',
    [string]$ImagePath = 'C:\UnlockPOCOX6Pro\firmware\stock\duchamp_OS3.0.7.0_WNLINXM\duchamp_in_global_images_OS3.0.7.0.WNLINXM_16.0\images\modem.img'
)

$ErrorActionPreference = 'Stop'

# -----------------------------------------------------------------------------
# Verify every local input before allowing the waiting flash command to start.
# -----------------------------------------------------------------------------
$expectedLength = 106856896
$expectedSha256 = 'A40AC5D609F390483B3C9CEF658AB16EE829F599BCE6B09F94FB4DAA99615CC4'

if (-not (Test-Path -LiteralPath $FastbootPath -PathType Leaf)) {
    throw "fastboot.exe was not found at: $FastbootPath"
}

if (-not (Test-Path -LiteralPath $ImagePath -PathType Leaf)) {
    throw "Stock modem image was not found at: $ImagePath"
}

$image = Get-Item -LiteralPath $ImagePath
if ($image.Length -ne $expectedLength) {
    throw "Stock modem length mismatch. Expected $expectedLength, got $($image.Length)."
}

$actualSha256 = (Get-FileHash -Algorithm SHA256 -LiteralPath $ImagePath).Hash
if ($actualSha256 -ne $expectedSha256) {
    throw "Stock modem SHA-256 mismatch. Expected $expectedSha256, got $actualSha256."
}

Write-Host 'Verified stock POCO X6 Pro (duchamp) modem image.'
Write-Host "Length : $($image.Length)"
Write-Host "SHA-256: $actualSha256"
Write-Host ''
Write-Host 'Target: modem_ab only (the stock Xiaomi flash_all.bat uses this target).'
Write-Host 'This script does not enumerate, bind, or communicate with MediaTek COM6.'

if (-not $ArmFlash) {
    Write-Host ''
    Write-Host 'Verification only. No device command was sent.'
    Write-Host 'Run again with -ArmFlash to wait for a fastboot device and flash modem_ab.'
    exit 0
}

# -----------------------------------------------------------------------------
# Start one contained fastboot write and preserve its complete terminal result.
# -----------------------------------------------------------------------------
$logDirectory = Join-Path $PSScriptRoot 'logs'
if (-not (Test-Path -LiteralPath $logDirectory)) {
    New-Item -ItemType Directory -Path $logDirectory | Out-Null
}

$timestamp = Get-Date -Format 'yyyyMMdd-HHmmss'
$logPath = Join-Path $logDirectory "fastboot-modem-ab-$timestamp.log"

Write-Host ''
Write-Host 'ARMED: waiting for a fastboot device.'
Write-Host 'Disconnect every other Android device before continuing.'
Write-Host 'Enter fastboot with Power + Volume Down; do not use Volume Up.'
Write-Host ''

& $FastbootPath flash modem_ab $ImagePath 2>&1 | Tee-Object -LiteralPath $logPath
$fastbootExitCode = $LASTEXITCODE

Write-Host ''
Write-Host "fastboot exit code: $fastbootExitCode"
Write-Host "log: $logPath"
exit $fastbootExitCode
