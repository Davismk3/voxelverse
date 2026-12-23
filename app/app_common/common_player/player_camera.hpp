#pragma once

#include "player.hpp"

#include "../common_chunk/chunk_update.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_aabb.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_utility/quaternion.hpp"

Matrix4F getViewMatrix(Player& r_player);
Matrix4F getViewMatrix_CameraRelative(Player& r_player);
Matrix4F getProjMatrix(float aspect);
Matrix4F getProjMatrix_Large(float aspect);