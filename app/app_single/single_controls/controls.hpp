#pragma once

#include "../../../engine/engine_platform/input.hpp"
#include "../single_controls/controls_state.hpp"
#include "../single_screen/screen.hpp"

void developerControls(Input& input, ScreenManager& screen_manager);
void userControls(Input& input, ScreenManager& screen_manager, ControlsState& controls_state, Window& window);
