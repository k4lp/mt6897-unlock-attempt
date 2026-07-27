# Double-click or: powershell -ExecutionPolicy Bypass -File C:\UnlockPOCOX6Pro\WAIT_BROM.ps1
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
Set-Location C:\mtkclient
Write-Host "Waiting for BROM — power off phone, hold Vol+ and Vol-, plug USB" -ForegroundColor Cyan
python mtk.py gettargetconfig --skipwdt
pause
