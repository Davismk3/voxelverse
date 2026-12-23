#pragma once

#include "level.hpp"
#include "level_save.hpp"
#include "level_custom.hpp"  // Line added by Claude Code. (Entry 48)

#include "../single_screen/screen.hpp"
#include "../single_world/world_generate.hpp"
#include "../single_world/world_start.hpp"
#include "../single_world/world_motion.hpp"

#include "../../../engine/engine_utility/safe.hpp"

void startLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data);
