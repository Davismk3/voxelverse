#pragma once

#include "chunk.hpp"
#include "chunk_generate.hpp"
#include "chunk_decorate.hpp"

#include "../single_world/world.hpp"
#include "../single_screen/screen.hpp"
#include "../single_utility/utility_queries.hpp"
#include "../single_chunk/chunk_mesh.hpp"
#include "../single_cube/cube_physics.hpp"
#include "../single_world/world_lighting.hpp"
#include "../single_chunk/chunk_lighting.hpp"

#include "../../../engine/engine_utility/vector.hpp"
#include "../../../engine/engine_utility/safe.hpp"

#include <iostream>

// Unload All Chunks Within Render Distance
void unloadInactiveChunks(World& world);

// Update All Chunks Within Render Distance
void updateActiveChunks(Player& r_player, World& r_world, GlobalScreenData& g_screen_data);

// Update/Replace A Cube In A Chunk
void updateCubeInChunk(World& r_world, Vector3I cube_world_position, CubeState& r_new_cube_state, bool player_interaction = false);
