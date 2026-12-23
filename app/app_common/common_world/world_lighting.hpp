#pragma once

#include "world.hpp"

#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <iostream>

void updateArtificialLighting(World& world);
void updateNaturalLighting_Local(World& world);
void updateNaturalLighting_Global(World& world);
void updateCubeLight(World& world, Vector3I cube_world_position, const CubeParameters& new_cube_data_shared, CubeState& r_cube_data_unique, CubeState& old_cube_data_unique, AxisDirection world_face);
/* void updateSkyLighting(Player& player, World& world, Vector3F& r_sky_color, bool& r_is_night); */  // Line removed by Claude Code. (Entry 41)
void updateSkyLighting(Player& player, World& world, Vector3F& r_sky_color, bool& r_is_night, float& r_night_amount);  // Line significantly edited by Claude Code. (Entry 41)
