#pragma once

#include "player.hpp"
#include "player_orientation.hpp"

#include "../single_utility/utility_queries.hpp"
#include "../single_world/world.hpp"
#include "../single_controls/controls_state.hpp"
#include "../../../engine/engine_platform/input.hpp"
#include "../single_utility/utility_aabb.hpp"
#include "../../../engine/engine_utility/vector.hpp"

struct CubesPlayerIsInside {
    std::array<CubeParameters, 3> cube_data_shared_array;
    std::array<Vector3I, 3> cube_position_in_world_array;
};

void updatePositionInSpace(Player& r_player, float delta_time);
void updatePositionInWorld(Player& r_player, World& r_world, float delta_time);
