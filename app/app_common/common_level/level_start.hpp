#pragma once

#include "level.hpp"
#include "level_save.hpp"
#include "level_custom.hpp"  // Line added by Claude Code. (Entry 48)

#include "../common_screen/screen.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_generate.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_start.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_motion.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_utility/safe.hpp"

void startLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data);
