# RocketRace

Racing game on a small planet, in C++20 and DirectX 11, with PhysX for the physics and FMOD for the sound.

[Watch the video](https://www.youtube.com/watch?v=WZbpfEnJUI4)

## Requirements

- Windows 10 or 11, with a graphics card that supports DirectX 11
- Visual Studio 2026 with the "Desktop development with C++" workload (v145 tools, Windows 10/11 SDK)

All the libraries (PhysX, FMOD, Effects11, ImGui, DirectXTex, RapidJSON) are included in `ThirdParty/`.

## Build and run

1. Open `RocketRace.sln` and choose `Debug` or `Release` in `x64`.
2. Build: the exe and the DLLs are created in `Binaries/<Configuration>/`.
3. Run from Visual Studio (F5): the working directory is `Game/`, which contains `Data/`.

From the command line:

```
MSBuild RocketRace.sln -p:Configuration=Release -p:Platform=x64
```

## Create a version to share

```
powershell -ExecutionPolicy Bypass -File Tools/Package.ps1
```

Creates `Package/RocketRace/` (exe, DLLs, Visual C++ runtime, shaders, `Data/`) and `Package/RocketRace.zip`, ready to send.
Options: `-NoBuild` (reuses the existing Release build), `-NoZip`.

## Repository layout

```
RocketRace.sln
Tools/Package.ps1        creates the zip to share
ThirdParty/              external libraries
Game/
  RocketRace.vcxproj
  Source/                C++ code (one folder per module: Audio, Camera, Core, Device, Effects, ...)
  Shaders/               HLSL effects (.fx), compiled to .cso in Binaries/<Configuration>/Shaders
  Icons/                 icon of the exe
  Data/                  what the game loads at run time, copied as is into the zip
    Models/  Textures/  Audio/Banks/  Audio/Music/  Fonts/
Assets/                  asset sources, never shipped
  Models/                Blender files (masterChaud, masterFroid, ...), original models, scriptBlender.py
  FMOD/                  FMOD Studio project (Build → Game/Data/Audio/Banks)
```

The files written by the game are in the `UserData\` folder, next to `RocketRace.exe`:
`save.bin` (best score), `imgui.ini` (Debug only) and `Cache/` (precomputed meshes and PhysX collisions,
rebuilt automatically when a model changes; this folder can be deleted safely).

## Controls (QWERTY or AZERTY)

| Key | Action |
|---|---|
| W (Z on AZERTY) | Drive forward |
| S | Reverse |
| A (Q on AZERTY) / D | Turn left / right |
| Space | Put the vehicle back upright |
| Esc (or the pause button at the top right) | Pause (the volume is set in the menu) |
| Alt+Enter | Full screen |
| R / E | Turn the radio on or off / change station |
| C | Horn |
| V | Vehicle camera (switches between first and third person) |
| B | Rear camera |

### Debug only

The Release version (and so the zip) has neither these keys nor the ImGui settings window.

| Key | Action |
|---|---|
| 1 | Pixelation effect (6 s) |
| 2 | Rainbow color effect (6 s) |
| 3 | Night effect (6 s) |
| 4 | Window resizing effect (6 s) |
| 5 | Boost effect (6 s) |
| F | Free camera (V to go back to the vehicle) |
| L | Level camera, seen from above (V to go back to the vehicle) |
