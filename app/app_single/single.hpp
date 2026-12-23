#pragma once

#include "../../engine/engine_platform/window.hpp"
#include "../../engine/engine_platform/input.hpp"
#include "../../engine/engine_render/context.hpp"
#include "../../engine/engine_utility/time.hpp"
#include "single_controls/controls_state.hpp"
#include "single_controls/controls.hpp"
#include "single_screen/screen.hpp"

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
