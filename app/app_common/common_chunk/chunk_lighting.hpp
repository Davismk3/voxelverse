#pragma once

#include "chunk.hpp"
#include "../../app_config.hpp"
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)

void lightChunk(World& world, ChunkId& chunk, ChunkAllCubeStates& r_chunk_cube_data_unique);
