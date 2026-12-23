# Voxelverse

<!-- TODO: replace with a GIF of flying from the surface to a moon -->
![Voxelverse](docs/media/hero.gif)

A voxel sandbox game with procedurally generated cube planets and moons you can walk around, build on, and fly between. Written from scratch in C++ and OpenGL, with no third-party game engine.

**Play:** [itch.io]([https://ITCH_LINK_HERE](https://davismk3.itch.io/voxelverse)) · **Videos:** [YouTube](https://www.youtube.com/watch?v=E6bTc7cDSr4) · **Community:** [Discord](https://DISCORD_LINK_HERE)

---

## Features

- **Planet-scale worlds:** cube-sphere planets and moons with gravity that follows the surface, and seamless travel from the ground to orbit.
- **Plate-local river generation:** continent-scale rivers that always flow downhill, generated from local information only, so they work in worlds created piece by piece as you explore. See the paper: [arXiv:2610.00301](https://arxiv.org/abs/2610.00301).
- **Procedural terrain and climate:** tectonic-plate landmasses, mountains, caves, glaciers, and climate-dependent foliage.
- **Lighting and atmosphere:** day/night cycles, visible moons, and fog that is limited to bodies with atmospheres.
- **Block physics:** unsupported blocks and floating trees fall; liquids can be built in.
- **Building and flight:** rockets with fuel and wiring, boats with cloth sails.
- **Saving and loading** of whole worlds, stored outside the executable.

## Building from source

Requirements: a C++17 compiler, CMake 3.21+, GLFW 3, and OpenGL.

```sh
# macOS (Homebrew)
brew install cmake glfw

cmake -S other -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/game_single
```

<!-- TODO before publishing: vendor glad and stb into this repo (currently read from VOXEL_ENGINE_VENDOR_DIR outside the project) and confirm a clean clone builds on macOS and Windows. Add Windows steps. -->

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
- **River generation reference code:** [GITHUB_LINK_HERE]
- **Engine template:** [GITHUB_LINK_HERE]

## Licenses

<!-- TODO: choose a code license before making the repo public. -->
- **Code:** license to be decided.
- **Art, sounds and other game assets:** © Michael K. Davis III, all rights reserved.
- **Third-party libraries** keep their own licenses: [magic_enum](app/app_vendor/magic_enum/LICENSE) (MIT), [nlohmann/json](app/app_vendor/nlohmann/LICENSE.MIT) (MIT), GLFW (zlib), glad, and stb.
