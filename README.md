# BATTLEDRIVE 3D
C++20 3D car-combat prototype built with raylib 5.5.

## Requirements
Windows 10/11, Git, CMake 3.20+, Visual Studio 2022 with Desktop development with C++.
First build requires internet because CMake downloads raylib 5.5.

## Build
```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\scripts\build_windows.ps1
```

## Run
```powershell
.\scripts\run_windows.ps1
```

## Controls
W/S accelerate/reverse; A/D steer; Left Shift nitro; Left mouse fire; Escape pause.

## Implemented
- C++20 / CMake project
- Procedural 3D arena
- Player vehicle and chase camera
- Acceleration, steering, braking/reverse and nitro
- Enemy cars with basic pursuit AI
- Projectile combat, health and score HUD

## Not yet implemented
Online multiplayer, browser/WebAssembly build, audio, imported vehicle models, persistent profiles and advanced suspension. These must be built and tested in later milestones.
