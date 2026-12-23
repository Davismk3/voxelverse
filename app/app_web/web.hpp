#pragma once  // Line added by Claude Code. (Entry 52)

#include "../../engine/engine_platform/window.hpp"  // Line added by Claude Code. (Entry 52)
#include "../../engine/engine_platform/input.hpp"  // Line added by Claude Code. (Entry 52)
#include "../../engine/engine_render/context.hpp"  // Line added by Claude Code. (Entry 52)
#include "../../engine/engine_utility/time.hpp"  // Line added by Claude Code. (Entry 52)
#include "../app_common/common_controls/controls_state.hpp"  // Line added by Claude Code. (Entry 52)
#include "../app_common/common_controls/controls.hpp"  // Line added by Claude Code. (Entry 52)
#include "../app_common/common_screen/screen.hpp"  // Line added by Claude Code. (Entry 52)

#include <memory>  // Line added by Claude Code. (Entry 52)

class ApplicationWeb {  // Line added by Claude Code. (Entry 52) (browser twin of ApplicationSingle)
public:  // Line added by Claude Code. (Entry 52)

    // MAIN APP/GAME LOOP  // Line added by Claude Code. (Entry 52)
    void run();  // Line added by Claude Code. (Entry 52) (starts the loop and returns; the browser then calls frame once per display refresh)

private:  // Line added by Claude Code. (Entry 52)

    // One Pass of the Loop  // Line added by Claude Code. (Entry 52)
    static void frame(void* p_application);  // Line added by Claude Code. (Entry 52) (static so it can be passed to emscripten_set_main_loop_arg)

    // Initialize App  // Line added by Claude Code. (Entry 52)
    void initialize();  // Line added by Claude Code. (Entry 52)

    // Process App Input  // Line added by Claude Code. (Entry 52)
    void processInput();  // Line added by Claude Code. (Entry 52)

    // Update App  // Line added by Claude Code. (Entry 52)
    void update(float& delta_time);  // Line added by Claude Code. (Entry 52)

    // Render App  // Line added by Claude Code. (Entry 52)
    void render();  // Line added by Claude Code. (Entry 52)

    // Shutdown APP  // Line added by Claude Code. (Entry 52)
    void shutdown();  // Line added by Claude Code. (Entry 52)

    // App Data  // Line added by Claude Code. (Entry 52)
    Window              m_window;  // Line added by Claude Code. (Entry 52)
    Input               m_input;  // Line added by Claude Code. (Entry 52)
    Timer               m_timer;  // Line added by Claude Code. (Entry 52)
    ScreenManager       m_screen_manager;  // Line added by Claude Code. (Entry 52)
    GlobalScreenData    m_screen_global_data;  // Line added by Claude Code. (Entry 52)
    ControlsState       m_controls_state;  // Line added by Claude Code. (Entry 52)
    FramebufferExtent   m_framebuffer_extent;  // Line added by Claude Code. (Entry 52)
    bool                running;  // Line added by Claude Code. (Entry 52) (true until shutdown, so a late frame call can't run on a closed window)
};  // Line added by Claude Code. (Entry 52)
