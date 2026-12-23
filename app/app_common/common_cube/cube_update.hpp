#pragma once

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_chunk/chunk_update.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "cube_physics/physics_basic.hpp"

void swapCubes(World& world, CubeState& r_source_cube_state,  Vector3I source_cube_world_position, CubeState& r_destination_cube_state, Vector3I destination_cube_world_position);
void replaceCubes(World& world, CubeState& r_source_cube_state,  Vector3I source_cube_world_position, CubeState& r_destination_cube_state, Vector3I destination_cube_world_position);
