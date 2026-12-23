#pragma once

#include "../../engine/engine_platform/window.hpp"
#include "../../engine/engine_platform/input.hpp"
#include "../../engine/engine_render/context.hpp"
#include "../../engine/engine_utility/time.hpp"
#include "../app_common/common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../app_common/common_controls/controls.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../app_common/common_screen/screen.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <memory>

class ApplicationSingle {
public:

    // MAIN APP/GAME LOOP
    void run();

private:

    // Initialize App
    void initialize();

    // Process App Input
    void processInput();

    // Update App
    void update(float& delta_time);

    // Render App
    void render();

    // Shutdown APP
    void shutdown();

    // App Data
    Window              m_window;
    Input               m_input;
    Timer               m_timer;
    ScreenManager       m_screen_manager;
    GlobalScreenData    m_screen_global_data;
    ControlsState       m_controls_state;
    FramebufferExtent   m_framebuffer_extent;
    bool                running;
};
