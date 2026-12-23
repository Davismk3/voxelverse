#pragma once

#include "../../../engine/engine_platform/input.hpp"
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_screen/screen.hpp"  // Line slightly edited by Claude Code. (Entry 52)

void developerControls(Input& input, ScreenManager& screen_manager);
void userControls(Input& input, ScreenManager& screen_manager, ControlsState& controls_state, Window& window);
