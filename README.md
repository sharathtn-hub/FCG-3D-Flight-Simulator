# 3D Flight Simulator & Radar Navigation Display

A real-time C++ flight-simulator prototype that combines a procedurally generated 3D landscape, a controllable aircraft, chase and free cameras, and flight navigation instruments. The project is built with CMake and Ninja and renders through OpenGL, GLU, and FreeGLUT.

## Project Objectives

- Demonstrate a modular C++ real-time graphics application.
- Render a navigable 3D scene with procedural terrain and an aircraft model.
- Integrate basic flight controls and simplified aircraft motion.
- Present flight telemetry through an HUD, artificial horizon, and radar-style display.
- Provide optional altitude/heading autopilot and autonomous demo flight.

## Features

- Procedural mountain, hill, and valley terrain with elevation-based colors and surface normals, viewed beneath a gradient sky dome with procedural soft cloud puffs.
- Procedural low-poly jet aircraft, attitude transforms, and throttle-scaled exhaust effect.
- Simplified flight model with pitch, roll, rudder, throttle, heading changes, airspeed, altitude, and terrain clearance.
- Chase camera that smoothly follows the aircraft and a keyboard-controlled free inspection camera.
- HUD airspeed and altitude tapes, vertical-speed indicator, heading ribbon, throttle indicator, and artificial horizon.
- North-up radar scope with terrain samples, static waypoint markers, ownship heading, and rotating sweep.
- Altitude and heading hold autopilot (`O`) and a gentle autonomous demo profile (`M`).
- Resizable window, FPS/telemetry title, and 24-bit BMP screenshots (`P`).
- HUD and radar visibility toggles (`H` and `N`).

## Technologies

- C++17
- OpenGL fixed-function pipeline, GLU, and FreeGLUT
- CMake 3.20 or newer
- Ninja
- MSYS2 UCRT64 MinGW-w64 GCC on Windows

## Requirements

### Software

- Windows 10/11 (the checked-in CMake post-build step currently targets Windows).
- MSYS2 UCRT64 environment with GCC/G++, CMake, Ninja, OpenGL development files, GLU, and FreeGLUT.
- A terminal or IDE configured to use the MSYS2 UCRT64 `bin` directory.

Install the corresponding MSYS2 packages from the UCRT64 shell, for example:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-freeglut
```

The project expects `C:\msys64\ucrt64\bin\libfreeglut.dll`, as specified by the Windows post-build command in `CMakeLists.txt`.

### Hardware

- A graphics device and driver supporting the OpenGL compatibility/fixed-function pipeline.
- Keyboard and display.
- No special CPU or memory requirements; performance depends on the OpenGL driver and display resolution.

## Project Structure

```text
FCG/
├── assets/
│   ├── configs/flight_parameters.json  # Reference parameters; not loaded at runtime
│   └── resources/README.txt            # Reserved for optional future assets
├── include/
│   ├── aircraft/                       # Aircraft model and flight state
│   ├── avionics/                       # HUD, artificial horizon, radar, text rendering
│   ├── camera/                         # Chase and free cameras
│   ├── core/                           # Application, configuration, frame timing
│   ├── graphics/                       # Renderer, lighting, skybox, palette
│   ├── input/                          # Keyboard state and edge detection
│   ├── math/                           # Vector and math helpers
│   ├── physics/                        # Flight physics and autopilot
│   └── terrain/                        # Height synthesis and terrain mesh
├── src/                                # Implementations; all .cpp files are globbed by CMake
├── .vscode/                            # MSYS2 UCRT64 CMake, build, and launch settings
├── CMakeLists.txt
└── README.md
```

The `build/` directory contains generated CMake/Ninja files and the executable; it is not source and should be retained for incremental builds. The root-level BMP files are captured benchmark/user screenshots, not build intermediates.

## Installation, Configure, and Build

Open PowerShell in the project root:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
& "C:\msys64\ucrt64\bin\cmake.exe" -S . -B build -G Ninja `
  "-DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe" `
  "-DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/ninja.exe"
& "C:\msys64\ucrt64\bin\cmake.exe" --build build --parallel
```

The configure command reuses `build/`; it does not delete the build directory. The checked-in VS Code tasks configure and build with the same UCRT64 compiler and Ninja paths.

## Run

From the project root in PowerShell:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
.\build\FlightSimulator.exe
```

Run from the project root so screenshot files are saved in the project directory.

## Keyboard Controls

| Key | Action |
|---|---|
| `W` / `S` | Pitch down / pitch up; pitch holds when released with autopilot off |
| `A` / `D` | Roll left / roll right |
| `Q` / `E` | Rudder left / rudder right |
| `Shift` or `=` / `+` / `]` | Increase throttle |
| `Ctrl` or `-` / `_` / `[` | Decrease throttle |
| `Space` | Smoothly level pitch and roll |
| `C` | Cycle Chase → Free → Chase camera views |
| `Arrow keys` | Look around in free-camera mode |
| `W` / `S` / `A` / `D` | Move in free-camera mode |
| `Page Up` / `Page Down` | Move vertically in free-camera mode |
| `R` | Reset the aircraft flight state |
| `P` | Capture one BMP screenshot per press |
| `H` | Toggle HUD visibility |
| `N` | Toggle radar visibility |
| `O` | Toggle autopilot |
| `M` | Toggle demo mode |
| `Escape` | Exit |

In free-camera mode, `W/S/A/D` also continue to control aircraft pitch and roll; the camera and aircraft inputs are not separated. The simulator starts in Chase View.

## Module Overview

- **`core`** — FreeGLUT callbacks, application loop, viewport updates, and delta-time/FPS measurement.
- **`input`** — Tracks regular and special keys and offers one-shot key-press detection for toggles.
- **`math`** — Vector operations, angle conversion, clamping, and interpolation.
- **`terrain`** — Height function, finite-difference normals, generated terrain mesh, and terrain elevation lookup.
- **`aircraft`** — Shared flight telemetry and the geometric aircraft model.
- **`physics`** — Keyboard-driven flight-state integration, ground clearance, and autopilot target corrections.
- **`camera`** — Smooth chase and keyboard-controlled free inspection cameras.
- **`graphics`** — OpenGL world rendering, lighting, atmospheric sky, resize handling, and BMP framebuffer capture.
- **`avionics`** — HUD instruments, artificial horizon, radar symbology, and bitmap-font rendering.
- **`assets/configs`** — Parameter reference JSON; it is currently not parsed by the application.

## Autopilot and Demo Modes

Autopilot captures the current altitude and heading when enabled, then applies rate-limited pitch and roll adjustments through the shared flight state. Manual controls remain available and can affect flight while the autopilot is engaged. Demo mode enables autopilot and adds a slow heading/bank profile; switching demo mode off leaves autopilot enabled. Turning autopilot off also ends demo mode.

## Regression/Validation Notes

- CMake recursively includes the project’s `.cpp` implementations; the existing source tree has no separate duplicate module implementations.
- The application has no registered CTest tests. Feature behavior is therefore checked by code/build inspection unless separately exercised in the running simulator.
- Window resize handling clamps zero-sized dimensions and updates the viewport and perspective aspect ratio.
- `P` is handled as a one-shot press, avoiding repeated framebuffer captures while the key is held.

## Known Limitations

- Flight dynamics are deliberately simplified and are not a high-fidelity aerodynamic or 6-DOF model.
- Autopilot holds the captured altitude/heading; demo mode is a procedural profile, not waypoint navigation.
- Radar terrain sampling is a visual proximity aid, not sensor simulation. Waypoints are fixed in source, and the radar's 1 km range is not driven by the reference JSON's 15 km setting.
- The parameter JSON is not loaded by the application.
- Free-camera WASD keys also actuate the aircraft.
- HUD layout is designed for normal desktop window sizes; very small windows can clip instrument labels.
- OpenGL display lists and fixed-function rendering require a compatibility-profile implementation.
- Screenshot and benchmark outputs are BMP files written relative to the process working directory.
