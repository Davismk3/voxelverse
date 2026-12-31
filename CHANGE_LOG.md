# Changelog

Notable changes to Voxelverse, newest first. Versions ending in `.c` are the C++ builds; builds are published on [itch.io](https://davismk3.itch.io/voxelverse).

For changes made or recommended by Claude Code, see [CLAUDE_LOG.md](CLAUDE_LOG.md).

## Unreleased

- The repository now builds from a fresh clone: the CMake build files, the game config and the glad/stb dependencies are included, and the build supports macOS, Windows and Linux (GLFW is downloaded automatically if it isn't installed).
- Faster chunk loading: chunks that need lighting and meshing are now tracked as they are generated, so all-air and all-solid chunks skip those steps, and chunks above a known all-air chunk in the same column are filled with air without running terrain generation. In a headless benchmark, chunks around spawn finish loading 1.58× faster with identical geometry.

## 0.0.7.c (2026-11-25)

- Improved river generation: rivers now form proper valleys, as in the Python version.
- Experimental player-world interaction mode for the upcoming survival mode.

## 0.0.6.c

- Improved river generation: rivers are slightly less common, flow farther, and begin only in wet areas at higher altitudes.
- Improved player inventory selection.
- Improved world generation.
- Improved moon visibility during the day.
- Expanded block physics to other block types; floating trees and other floating objects now fall.
- Added multi-threading for world generation.
- Added glaciers.

## 0.0.5.c

- Fixed level saving and loading.
- Fixed loaded worlds generating incorrect terrain.
- Fixed world and sun positions not saving.
- Fixed worlds occasionally not generating when creating a new level.
- Improved flight mechanics and controls.
- Improved river generation.
- Added a controls guide to the pause menu.
- Added foliage in arid hot desert and wet hot temperate climates.
- Removed the fog effect on moon LODs, since moons have no atmospheres.

## 0.0.4.c

- First successful test build.
