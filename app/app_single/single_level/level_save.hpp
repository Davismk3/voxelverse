#pragma once

#include "../../../engine/engine_utility/data.hpp"

#include "../single_player/player.hpp"
#include "../single_world/world.hpp"

#include "../single_cube/cube_parameters.hpp"
#include "../single_cube/cube_state.hpp"

#include "../single_utility/utility_paths.hpp"

#include "level.hpp"

#include <vector>

void saveLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data);
void loadLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data);
/* void loadLevelHeader(const std::string& level_name, LevelPreset& r_level_preset, std::vector<int>& r_world_seeds); */  // Line removed by Claude Code. (Entry 47)
void loadLevelHeader(const std::string& level_name, LevelPreset& r_level_preset, std::vector<WorldParameters>& r_world_parameters);  // Line significantly edited by Claude Code. (Entry 47) (reads the level preset and every world's saved parameters before the worlds are built)
