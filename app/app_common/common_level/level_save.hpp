#pragma once

#include "../../../engine/engine_utility/data.hpp"

#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../common_cube/cube_parameters.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_cube/cube_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../common_utility/utility_paths.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "level.hpp"

#include <vector>

void saveLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data);
void loadLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data);
/* void loadLevelHeader(const std::string& level_name, LevelPreset& r_level_preset, std::vector<int>& r_world_seeds); */  // Line removed by Claude Code. (Entry 47)
void loadLevelHeader(const std::string& level_name, LevelPreset& r_level_preset, std::vector<WorldParameters>& r_world_parameters);  // Line significantly edited by Claude Code. (Entry 47) (reads the level preset and every world's saved parameters before the worlds are built)
