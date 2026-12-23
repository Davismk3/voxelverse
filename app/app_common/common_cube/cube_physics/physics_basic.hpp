#pragma once

#include "../../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../common_cube/cube_parameters.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../../engine/engine_utility/random.hpp"

#include "../cube_update.hpp"

#include "physics_structs.hpp"

void updateCubePhysics(World& world, CubePhysicsData& neighbor_cubes_physics_data, Vector3I cube_world_position, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, ChunkAllCubeStates r_chunk_all_cube_data_unique, ChunkId chunk, bool& r_is_moving, std::uint8_t& r_cooldown);
