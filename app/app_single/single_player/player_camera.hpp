#pragma once

#include "player.hpp"

#include "../single_chunk/chunk_update.hpp"

#include "../single_utility/utility_queries.hpp"
#include "../single_world/world.hpp"
#include "../single_controls/controls_state.hpp"
#include "../single_utility/utility_aabb.hpp"

#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_utility/quaternion.hpp"

Matrix4F getViewMatrix(Player& r_player);
Matrix4F getViewMatrix_CameraRelative(Player& r_player);
Matrix4F getProjMatrix(float aspect);
Matrix4F getProjMatrix_Large(float aspect);