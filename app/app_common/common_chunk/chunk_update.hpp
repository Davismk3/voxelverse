#pragma once

#include "chunk.hpp"
#include "chunk_generate.hpp"
#include "chunk_decorate.hpp"

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_screen/screen.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_chunk/chunk_mesh.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_cube/cube_physics.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_lighting.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_chunk/chunk_lighting.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_utility/vector.hpp"
#include "../../../engine/engine_utility/safe.hpp"

#include <iostream>

// Unload All Chunks Within Render Distance
void unloadInactiveChunks(World& world);

// Update All Chunks Within Render Distance
void updateActiveChunks(Player& r_player, World& r_world, GlobalScreenData& g_screen_data);

// Update/Replace A Cube In A Chunk
void updateCubeInChunk(World& r_world, Vector3I cube_world_position, CubeState& r_new_cube_state, bool player_interaction = false);
