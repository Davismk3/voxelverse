#pragma once

#include "level.hpp"

#include "../single_player/player.hpp"
#include "../single_screen/screen_simulation.hpp"
#include "../single_cube/cube_update.hpp"
#include "../single_chunk/chunk_update.hpp"
#include "../single_world/world_lighting.hpp"
#include "../single_world/world_motion.hpp"
#include "../single_player/player_position.hpp"
#include "../single_player/player_interact.hpp"

void levelUpdate(Level& r_level, Player& r_player, SimulationData& r_simulation_data, SimulationMenuManager& r_menu_manager, GlobalScreenData& g_global_screen_data, float& r_time_elapsed);
