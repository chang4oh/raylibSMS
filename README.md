# raylibSMS

A C++ and raylib 3D rendering research project exploring scalable visualization for drone swarm simulations and light shows. The current prototype focuses on rendering large numbers of objects efficiently, interactive camera navigation, and real-time color and lighting updates.

## Features

- Instanced rendering of 10,000 independently colored cubes
- Custom OpenGL shaders for per-instance colors and lighting
- Dynamic color updates using a vertex buffer
- Editor-style and free-flight 3D camera movement
- Interactive camera and lighting controls with Dear ImGui
- Frames per second (FPS) display for performance observation

## Technology Stack

| Technology | Version |
| --- | --- |
| GNU C++ compiler (G++) | 15.2 |
| C++ | C++26 (as configured in CMake) |
| CMake | 4.2 or later |
| raylib | 6.0 |
| Dear ImGui | 1.92.8 |
| rlImGui | Raylib_6_0 |

## Build on Windows

The current CMake configuration expects a locally installed raylib static library and the ImGui source files under `C:/raylib`.

```text
C:/raylib/
├── include/
├── lib/
│   └── libraylib.a
├── imgui-1.92.8/
└── rlImGui-Raylib_6_0/
```

Install a compatible C++ compiler, CMake, and Ninja. Adjust `RAYLIB_ROOT` in `CMakeLists.txt` if the libraries are installed elsewhere.

```bash
git clone https://github.com/chang4oh/raylibSMS.git
cd raylibSMS
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build --target main SMS
```

Launch either rendering prototype:

```bash
./build/main.exe
./build/SMS.exe
```

Build the `main` and `SMS` targets explicitly: the other demonstration targets currently share camera code but do not include the ImGui dependency in CMake.

## Controls

| Input | Action |
| --- | --- |
| W / A / S / D | Move camera |
| Space / Left Ctrl | Move up / down |
| Left Shift | Increase movement speed |
| Hold right mouse button | Rotate camera view |
| Mouse wheel | Adjust movement speed |
| Tab | Switch between editor and fly modes |
| I / K, J / L, U / O | Move the light along the Z, X, and Y axes in `main` |

The Camera panel also allows adjustment of movement speed, mouse sensitivity, sprint multiplier, and field of view (FOV). The Light panel in `main` controls the light position and ambient lighting.

## Source Files

| File | Purpose |
| --- | --- |
| `main.cpp` | Instanced cube rendering with interactive lighting |
| `SMS.cpp` | Alternative 10,000-cube rendering prototype |
| `CustomCamera.h`, `CustomCamera.cpp` | Reusable camera navigation and ImGui controls |
| `maindrawcube.cpp` | Baseline rendering demo with 1,000 individually drawn cubes |
| `tutorial.cpp` | raylib blocks game learning example |
| `settings.h` | Shared application settings and asset paths |
| `CMakeLists.txt` | Windows build configuration for separate executables |
| `OldCMakeLists.txt` | Previous dependency and build configuration |
| `assets/`, `resources/` | Application assets and tutorial resources |

## Research Direction

The current project is a rendering prototype, not yet a complete flight simulator. It provides a foundation for future drone formation visualization, position updates, message-driven light patterns, collision detection, trajectory planning, and rendering performance evaluation.

## Dependencies and Credits

- [raylib](https://github.com/raysan5/raylib)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [rlImGui](https://github.com/raylib-extras/rlImGui)
- The included blocks game tutorial is credited to Ramon Santamaria (raysan5), as documented in its source file.

## Author

Chang Oh
