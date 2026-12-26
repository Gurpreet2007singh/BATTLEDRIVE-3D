$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot
$Exe = @("$Root\build\battledrive.exe","$Root\build\Release\battledrive.exe") | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $Exe) { throw "Build first: .\scripts\build_windows.ps1" }
Start-Process $Exe -WorkingDirectory $Root
