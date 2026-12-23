#pragma once

#include "player.hpp"

#include "../common_chunk/chunk_update.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_aabb.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_utility/quaternion.hpp"

// these should maybe be in separate player_input and player_interaction files...? perhaps as they each scale
void playerProcessInput(Player& r_player, Input& r_input, ControlsState& g_controls_state);
void PlayerUpdateInteraction(Player& r_player, World& r_world, float m_time_elapsed);
