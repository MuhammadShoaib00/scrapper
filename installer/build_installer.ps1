Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

$iscc = @(
    "C:\Program Files (x86)\Inno Setup 6\ISCC.exe",
    "C:\Program Files\Inno Setup 6\ISCC.exe"
) | Where-Object { Test-Path $_ } | Select-Object -First 1

if (-not $iscc) {
    Write-Error "Inno Setup 6 not found. Install via: winget install JRSoftware.InnoSetup --scope machine"
    exit 1
}

Write-Host "Generating wizard images..." -ForegroundColor Cyan
& "$PSScriptRoot\gen_images.ps1"

Write-Host "Building installer..." -ForegroundColor Cyan
& $iscc "$PSScriptRoot\scrapper_setup.iss"

if ($LASTEXITCODE -eq 0) {
    $out = "$PSScriptRoot\output\Scrapper_Setup_v2.0.exe"
    $size = [math]::Round((Get-Item $out).Length / 1MB, 1)
    Write-Host ""
    Write-Host "SUCCESS  $out  ($size MB)" -ForegroundColor Green
} else {
    Write-Error "ISCC failed (exit $LASTEXITCODE)"
}
