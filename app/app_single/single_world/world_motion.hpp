#pragma once

#include "world.hpp"

#include "../single_player/player.hpp"
#include "../single_level/level.hpp"
#include "../single_utility/utility_queries.hpp"

void updateWorldOrbit(Level& r_level, World& r_world, Player& r_player, float& g_delta_time);
void updateWorldRotation(Level& r_level, World& r_world, Player& r_player, float& g_delta_time);
