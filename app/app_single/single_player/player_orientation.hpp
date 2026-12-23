#pragma once

#include "player.hpp"

#include "../single_utility/utility_queries.hpp"
#include "../single_world/world.hpp"
#include "../single_controls/controls_state.hpp"
#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_utility/quaternion.hpp"
#include "../single_utility/utility_aabb.hpp"

void updateOrientation(Player& r_player, float delta_time);
void updateGravity_World(Player& r_player, World& r_world, float delta_time);
void updateGravity_Space(Player& r_player, Vector3D gravity, float delta_time);
