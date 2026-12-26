$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root
if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) { throw "Install CMake 3.20+ first." }
if (-not (Get-Command git -ErrorAction SilentlyContinue)) { throw "Install Git first." }
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
Write-Host "Build finished." -ForegroundColor Green
