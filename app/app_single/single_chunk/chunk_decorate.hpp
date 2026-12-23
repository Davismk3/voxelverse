#pragma once

#include "chunk.hpp"

#include "../single_world/world.hpp"
#include "../single_utility/utility_queries.hpp"
#include "../single_world/world_state.hpp"
#include "../single_world/world_structures/foliage.hpp"
#include "../single_world/world_generate/point_climate.hpp"

#include "../../../engine/engine_utility/random.hpp"
#include "../../../engine/engine_utility/safe.hpp"

void decorateChunk(World& world, ChunkId chunk);
