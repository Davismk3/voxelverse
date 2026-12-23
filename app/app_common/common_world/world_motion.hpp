#pragma once

#include "world.hpp"

#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_level/level.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)

void updateWorldOrbit(Level& r_level, World& r_world, Player& r_player, float& g_delta_time);
void updateWorldRotation(Level& r_level, World& r_world, Player& r_player, float& g_delta_time);
