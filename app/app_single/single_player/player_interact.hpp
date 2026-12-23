#pragma once

#include "player.hpp"

#include "../single_chunk/chunk_update.hpp"

#include "../single_utility/utility_queries.hpp"
#include "../single_world/world.hpp"
#include "../single_controls/controls_state.hpp"
#include "../single_utility/utility_aabb.hpp"

#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_utility/quaternion.hpp"

// these should maybe be in separate player_input and player_interaction files...? perhaps as they each scale
void playerProcessInput(Player& r_player, Input& r_input, ControlsState& g_controls_state);
void PlayerUpdateInteraction(Player& r_player, World& r_world, float m_time_elapsed);
