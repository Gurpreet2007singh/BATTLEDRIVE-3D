# BATTLEDRIVE 3D

C++20 3D car-combat prototype built with Raylib 5.5.

## Requirements

- Windows 10/11
- Git
- CMake 3.20+
- Visual Studio with Desktop development with C++

The first build requires internet because CMake downloads Raylib 5.5.

## Build

```powershell
.\scripts\build_windows.ps1
```

## Run

```powershell
.\scripts\run_windows.ps1
```

## Controls

- W/S: Accelerate and reverse
- A/D: Steer
- Left Shift: Nitro
- Left Mouse: Fire
- Escape: Pause

## Implemented

- C++20 / CMake project
- Procedural 3D arena
- Player vehicle and chase camera
- Acceleration, steering, braking/reverse and nitro
- Enemy cars with basic pursuit AI
- Projectile combat, health and score HUD

## Planned Features

- Online multiplayer
- Browser/WebAssembly build
- Audio
- Imported vehicle models
- Persistent profiles
- Advanced suspension