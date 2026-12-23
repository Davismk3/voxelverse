#pragma once

#include "../single_world/world.hpp"
#include "../single_player/player.hpp"
#include "../single_utility/utility_queries.hpp"
#include "../single_chunk/chunk_update.hpp"

#include "cube_physics/physics_basic.hpp"
#include "cube_physics/physics_chemistry.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>

/*
rename this script to cube_physics, then make a cube_physics directory to store all physics, flood fill, weather, chemistry, etc. mechanics.
*/

void updateActiveCubes(World& world);  // Update cubes in the active cubes array.
void addActiveCube(World& world, Vector3I cube_world_position);  // Add a cube to the active cubes array.
void removeActiveCube(World& world, Vector3I cube_world_position);  // remove a cube from the active cubes array.

void updateFloodFillCubes(World& world);
void addFloodFillCube(World& world, Vector3I cube_world_position, int flood_count = 50);
void removeFloodFillCube(World& world, Vector3I cube_world_position);
