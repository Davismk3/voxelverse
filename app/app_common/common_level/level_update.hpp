#pragma once

#include "level.hpp"

#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_screen/screen_simulation.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_cube/cube_update.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_chunk/chunk_update.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_lighting.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_motion.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_player/player_position.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_player/player_interact.hpp"  // Line slightly edited by Claude Code. (Entry 52)

void levelUpdate(Level& r_level, Player& r_player, SimulationData& r_simulation_data, SimulationMenuManager& r_menu_manager, GlobalScreenData& g_global_screen_data, float& r_time_elapsed);
