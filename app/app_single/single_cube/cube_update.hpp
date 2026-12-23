#pragma once

#include "../single_world/world.hpp"
#include "../single_player/player.hpp"
#include "../single_utility/utility_queries.hpp"
#include "../single_chunk/chunk_update.hpp"

#include "cube_physics/physics_basic.hpp"

void swapCubes(World& world, CubeState& r_source_cube_state,  Vector3I source_cube_world_position, CubeState& r_destination_cube_state, Vector3I destination_cube_world_position);
void replaceCubes(World& world, CubeState& r_source_cube_state,  Vector3I source_cube_world_position, CubeState& r_destination_cube_state, Vector3I destination_cube_world_position);
