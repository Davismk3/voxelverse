#include "web.hpp"  // Line added by Claude Code. (Entry 52)

#include <exception>  // Line added by Claude Code. (Entry 52)
#include <iostream>  // Line added by Claude Code. (Entry 52)
#include <set>  // Line added by Claude Code. (Entry 52)

#ifdef __EMSCRIPTEN__  // Line added by Claude Code. (Entry 52)
    #include <emscripten/emscripten.h>  // Line added by Claude Code. (Entry 52)
#endif  // Line added by Claude Code. (Entry 52)

namespace {  // Line added by Claude Code. (Entry 52)

    void logNewGLErrors() {  // Line added by Claude Code. (Entry 52) (same as single.cpp)
        static std::set<GLenum> seen_errors;  // Line added by Claude Code. (Entry 52)
        GLenum error;  // Line added by Claude Code. (Entry 52)
        while ((error = glGetError()) != GL_NO_ERROR) {  // Line added by Claude Code. (Entry 52)
            if (seen_errors.insert(error).second) {  // Line added by Claude Code. (Entry 52)
                std::cerr << "OpenGL error: 0x" << std::hex << error << std::dec << std::endl;  // Line added by Claude Code. (Entry 52)
            }  // Line added by Claude Code. (Entry 52)
        }  // Line added by Claude Code. (Entry 52)
    }  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)

void ApplicationWeb::initialize() {  // Line added by Claude Code. (Entry 52) (initialize, processInput, update, render and shutdown match ApplicationSingle)
    m_window.windowInitialize();  // Line added by Claude Code. (Entry 52)
    m_timer.timerInitialize();  // Line added by Claude Code. (Entry 52)
    graphicsContextInitialize();  // Line added by Claude Code. (Entry 52)
    m_input.inputAttachWindow(m_window);  // Line added by Claude Code. (Entry 52)

    // Place Initialization Logic Here:  // Line added by Claude Code. (Entry 52)

    m_screen_manager.initialize(m_screen_global_data);  // initialize screen manager  // Line added by Claude Code. (Entry 52)
    m_screen_manager.p_screen_ptr->initialize();  // initialize screen  // Line added by Claude Code. (Entry 52)

    // -  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)

void ApplicationWeb::processInput() {  // Line added by Claude Code. (Entry 52)
    m_window.windowPollEvents();  // Line added by Claude Code. (Entry 52)
    m_input.inputUpdate();  // Line added by Claude Code. (Entry 52)

    // Place Input Logic Here:  // Line added by Claude Code. (Entry 52)

    developerControls(m_input, m_screen_manager);  // Line added by Claude Code. (Entry 52)
    userControls(m_input, m_screen_manager, m_controls_state, m_window);  // Line added by Claude Code. (Entry 52)

    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->processInput(m_input, m_controls_state);  // Line added by Claude Code. (Entry 52)

    // -  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)

void ApplicationWeb::update(float& delta_time) {  // Line added by Claude Code. (Entry 52)

    // Place Update Logic Here:  // Line added by Claude Code. (Entry 52)

    if (m_window.windowConsumeFramebufferResize(m_framebuffer_extent)) {  // Line added by Claude Code. (Entry 52)
        graphicsContextResize(m_framebuffer_extent.width, m_framebuffer_extent.height);  // Line added by Claude Code. (Entry 52)
        if (m_screen_manager.p_screen_ptr) m_screen_manager.resize(m_framebuffer_extent.width, m_framebuffer_extent.height);  // Line added by Claude Code. (Entry 52)
    }  // Line added by Claude Code. (Entry 52)

    m_screen_manager.changeScreen(m_controls_state);  // Line added by Claude Code. (Entry 52)
    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->update(delta_time);  // Line added by Claude Code. (Entry 52)

    // -  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)

void ApplicationWeb::render() {  // Line added by Claude Code. (Entry 52)
    graphicsContextBeginFrame();  // Line added by Claude Code. (Entry 52)

    // Place Render Logic Here:  // Line added by Claude Code. (Entry 52)

    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->render();  // Line added by Claude Code. (Entry 52)

    // -  // Line added by Claude Code. (Entry 52)

    graphicsContextEndFrame();  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)

void ApplicationWeb::shutdown() {  // Line added by Claude Code. (Entry 52)

    // Place Shutdown Logic Here:  // Line added by Claude Code. (Entry 52)

    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->shutdown(m_controls_state);  // Line added by Claude Code. (Entry 52)

    // -  // Line added by Claude Code. (Entry 52)

    m_window.windowShutdown();  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)

void ApplicationWeb::frame(void* p_application) {  // Line added by Claude Code. (Entry 52) (the body of ApplicationSingle::run's while loop, run once per call)
    ApplicationWeb& application = *static_cast<ApplicationWeb*>(p_application);  // Line added by Claude Code. (Entry 52)
    if (!application.running) return;  // Line added by Claude Code. (Entry 52)

    try {  // Line added by Claude Code. (Entry 52) (main's try/catch has already returned by now, so errors are caught here)
        if (application.m_window.windowShouldClose()) {  // Line added by Claude Code. (Entry 52) (the browser rarely closes the window itself, but the game's own quit can)
            application.running = false;  // Line added by Claude Code. (Entry 52)
            application.shutdown();  // Line added by Claude Code. (Entry 52)
            #ifdef __EMSCRIPTEN__  // Line added by Claude Code. (Entry 52)
            emscripten_cancel_main_loop();  // Line added by Claude Code. (Entry 52)
            #endif  // Line added by Claude Code. (Entry 52)
            return;  // Line added by Claude Code. (Entry 52)
        }  // Line added by Claude Code. (Entry 52)

        application.m_timer.timerUpdate();  // Line added by Claude Code. (Entry 52)
        float delta_time = application.m_timer.timerDeltaTime();  // Line added by Claude Code. (Entry 52)

        application.processInput();  // Line added by Claude Code. (Entry 52)
        application.update(delta_time);  // Line added by Claude Code. (Entry 52)
        application.render();  // Line added by Claude Code. (Entry 52)
        logNewGLErrors();  // Line added by Claude Code. (Entry 52)

        application.m_window.windowSwapBuffers();  // Line added by Claude Code. (Entry 52) (a no-op in the browser, which presents the canvas after each frame)
    } catch (const std::exception& e) {  // Line added by Claude Code. (Entry 52)
        std::cerr << "Fatal error: " << e.what() << std::endl;  // Line added by Claude Code. (Entry 52) (shows in the browser's developer console)
        application.running = false;  // Line added by Claude Code. (Entry 52)
        #ifdef __EMSCRIPTEN__  // Line added by Claude Code. (Entry 52)
        emscripten_cancel_main_loop();  // Line added by Claude Code. (Entry 52)
        #endif  // Line added by Claude Code. (Entry 52)
    }  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)

void ApplicationWeb::run() {  // Line added by Claude Code. (Entry 52)
    initialize();  // Line added by Claude Code. (Entry 52)
    logNewGLErrors();  // Line added by Claude Code. (Entry 52)

    running = true;  // Line added by Claude Code. (Entry 52)
    #ifdef __EMSCRIPTEN__  // Line added by Claude Code. (Entry 52)
    // The browser can't run a while loop without freezing the tab, so it calls frame once per display refresh instead  // Line added by Claude Code. (Entry 52)
    emscripten_set_main_loop_arg(frame, this, 0, false);  // Line added by Claude Code. (Entry 52) (0 = follow the display's refresh rate; false = return to main instead of stopping there)
    #else  // Line added by Claude Code. (Entry 52)
    // Desktop Test Build: the same frame function in an ordinary loop, so app_web can be checked without a browser  // Line added by Claude Code. (Entry 52)
    while (running) frame(this);  // Line added by Claude Code. (Entry 52)
    #endif  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)
