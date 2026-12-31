<p align="center">
  <img src="docs/media/banner.png" alt="Voxelverse" width="100%">
</p>

<p align="center">
  <b>A voxel sandbox of cube planets and moons, built from scratch in C++ and OpenGL.</b>
</p>

<p align="center">
  <a href="https://davismk3.itch.io/voxelverse">Play Now!</a> ·
  <a href="https://www.youtube.com/watch?v=E6bTc7cDSr4">YouTube</a> ·
  <a href="https://discord.gg/6ZAcz5FZm">Discord</a> ·
  <a href="https://arxiv.org/abs/2610.00301">Plate-Local River Paper</a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white" alt="C++17">
  <img src="https://img.shields.io/badge/OpenGL-3D-5586A4?logo=opengl&logoColor=white" alt="OpenGL">
  <img src="https://img.shields.io/badge/CMake-3.21%2B-064F8C?logo=cmake&logoColor=white" alt="CMake 3.21+">
  <img src="https://img.shields.io/badge/platform-macOS%20%7C%20Windows-lightgrey" alt="Platforms: macOS, Windows">
  <a href="https://arxiv.org/abs/2610.00301"><img src="https://img.shields.io/badge/arXiv-2610.00301-B31B1B?logo=arxiv&logoColor=white" alt="arXiv 2610.00301"></a>
  <img src="https://img.shields.io/badge/status-early%20development-orange" alt="Status: early development">
</p>

Walk around, build on, and fly between procedurally generated cube planets and moons. Voxelverse runs on its own engine, with no third-party game engine underneath.

<p align="center">
  <img src="docs/media/gameplay.gif" alt="Flying from a planet's surface out to space" width="720">
</p>

## Features

- **Planet-scale worlds:** cube-sphere planets and moons with gravity that follows the surface, and seamless travel from the ground to orbit.
- **Plate-local river generation:** continent-scale rivers that always flow downhill, generated from local information only, so they work in worlds created piece by piece as you explore ([paper](https://arxiv.org/abs/2610.00301)).
- **Procedural terrain and climate:** tectonic-plate landmasses, mountains, caves, glaciers, and climate-dependent foliage.
- **Lighting and atmosphere:** day/night cycles, visible moons, and fog limited to bodies with atmospheres.
- **Block physics:** unsupported blocks and floating trees fall; liquids can be built in.
- **Building and flight:** rockets with fuel and wiring, boats with cloth sails.
- **Saving and loading** of whole worlds, stored outside the executable.

## Prerequisites

- A C++17 compiler (Clang, GCC, or MSVC)
- [CMake](https://cmake.org/) 3.21 or newer
- OpenGL 3.3
- [GLFW](https://www.glfw.org/) 3 (optional: if CMake can't find it, GLFW 3.4 is downloaded and built automatically, which needs Git)

glad and stb are included in `app/app_vendor/`, so no other setup is needed.

## Building from source

```sh
# macOS (Homebrew)
brew install cmake glfw

# Linux (Debian/Ubuntu); GLFW is optional, see above
sudo apt install build-essential cmake libglfw3-dev libgl1-mesa-dev

# Windows: install Visual Studio (Desktop C++) and CMake, then use the same
# commands below in a Developer PowerShell; the game is build\Release\game_single.exe

cmake -S other -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j --config Release
./build/game_single
```

The build copies `app/app_assets` and `engine/engine_assets` next to the executable. The macOS steps are tested; the Linux and Windows steps are untested.

## Project structure

The code is split into a reusable engine and the game built on it.

```
engine/            Reusable engine: windowing/platform, rendering, objects, networking, utilities
  engine_assets/   Engine shaders
  engine_docs/     Engine architecture and file-format notes
app/               The game
  app_single/      Single-player game: main loop, screens, controls, world generation
  app_client/      Multiplayer client (in progress)
  app_server/      Multiplayer server (in progress)
  app_common/      Code shared by client and server
  app_assets/      Shaders, textures, sounds, heightmaps
  app_vendor/      Third-party libraries (see Licenses)
other/             CMake build files, packaging scripts, tools
```

The main loop lives in `app/app_single/single_main.cpp`: `ApplicationSingle` owns the window, timer, graphics context, input and screen manager, and runs `processInput()` → `update()` → `render()` each frame. More detail is in [`app/app_docs/SYS_ARCHITECTURE.md`](app/app_docs/SYS_ARCHITECTURE.md) and [`engine/engine_docs/ENGINE_ARCHITECTURE.md`](engine/engine_docs/ENGINE_ARCHITECTURE.md).

## Modding and contributing

Forks and mods are welcome. Bug reports are appreciated; open an issue with your OS, the game version, and steps to reproduce. I'm not accepting large pull requests yet while the architecture is still changing, so please open an issue before starting on one.

## Related work

- **Paper:** M. Davis, *Plate-Local River Generation: Deterministic, Terrain-Aware, Downhill-Flowing Rivers for Infinite Procedural Worlds*, [arXiv:2610.00301](https://arxiv.org/abs/2610.00301)
- **River generation reference code:** [plate-local-river-generation](https://github.com/Davismk3/plate-local-river-generation)
- **Engine template:** [light-game-framework](https://github.com/Davismk3/light-game-framework)

## Licenses

<!-- TODO: choose a code license before making the repo public, then add a license badge above. -->
- **Code:** license to be decided.
- **Art, sounds and other game assets:** © Michael K. Davis III, all rights reserved.
- **Third-party libraries** keep their own licenses: [magic_enum](app/app_vendor/magic_enum/LICENSE) (MIT), [nlohmann/json](app/app_vendor/nlohmann/LICENSE.MIT) (MIT), GLFW (zlib), glad, and stb.
