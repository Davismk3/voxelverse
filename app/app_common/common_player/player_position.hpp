#pragma once

#include "player.hpp"
#include "player_orientation.hpp"

#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../engine/engine_platform/input.hpp"
#include "../common_utility/utility_aabb.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../engine/engine_utility/vector.hpp"

struct CubesPlayerIsInside {
    std::array<CubeParameters, 3> cube_data_shared_array;
    std::array<Vector3I, 3> cube_position_in_world_array;
};

void updatePositionInSpace(Player& r_player, float delta_time);
void updatePositionInWorld(Player& r_player, World& r_world, float delta_time);
