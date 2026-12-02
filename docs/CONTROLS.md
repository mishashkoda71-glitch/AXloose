# AXloose Overlay

A lightweight Windows desktop crosshair overlay. It does not read or modify CS2 memory, inspect opponents, change game assets, or interact with anti-cheat software.

## Keyboard controls

| Key | Action |
| --- | --- |
| INSERT | Show or hide the information panel |
| F6 | Show or hide the crosshair |
| F7 | Cycle crosshair color |
| F8 | Cycle crosshair size |
| END | Exit AXloose |

The overlay is click-through so it does not capture normal mouse input.

## Build on Windows 11

Requirements:
- Visual Studio 2022 Build Tools or Visual Studio with the Desktop development with C++ workload
- CMake 3.21 or newer

From the repository root, run:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

The executable is created at `build\Release\AXloose.exe`.

## GitHub Actions

Every push to `main` and every pull request targeting `main` triggers the Windows Build workflow. A successful run uploads the `AXloose-Windows-x64` artifact.

## Scope

This project currently provides only a configurable visual crosshair and status panel. It does not provide aim assistance, player ESP, skin modification, anti-cheat bypasses, or ban protection.
