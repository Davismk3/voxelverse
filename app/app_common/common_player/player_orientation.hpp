#pragma once

#include "player.hpp"

#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_utility/quaternion.hpp"
#include "../common_utility/utility_aabb.hpp"  // Line slightly edited by Claude Code. (Entry 52)

void updateOrientation(Player& r_player, float delta_time);
void updateGravity_World(Player& r_player, World& r_world, float delta_time);
void updateGravity_Space(Player& r_player, Vector3D gravity, float delta_time);
