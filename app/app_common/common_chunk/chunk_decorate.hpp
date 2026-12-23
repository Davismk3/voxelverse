#pragma once

#include "chunk.hpp"

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_structures/foliage.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_generate/point_climate.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_utility/random.hpp"
#include "../../../engine/engine_utility/safe.hpp"

void decorateChunk(World& world, ChunkId chunk);
