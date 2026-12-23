#include "single.hpp"

#include <iostream>
#include <set>

namespace {

    void logNewGLErrors() {
        static std::set<GLenum> seen_errors;
        GLenum error;
        while ((error = glGetError()) != GL_NO_ERROR) {
            if (seen_errors.insert(error).second) {
                std::cerr << "OpenGL error: 0x" << std::hex << error << std::dec << std::endl;
            }
        }
    }
}

void ApplicationSingle::initialize() {
    m_window.windowInitialize();
    m_timer.timerInitialize();
    graphicsContextInitialize();
    m_input.inputAttachWindow(m_window);

    // Place Initialization Logic Here:

    m_screen_manager.initialize(m_screen_global_data);  // initialize screen manager
    m_screen_manager.p_screen_ptr->initialize();  // initialize screen

    // -
}

void ApplicationSingle::processInput() {
    m_window.windowPollEvents();
    m_input.inputUpdate();

    // Place Input Logic Here:

    developerControls(m_input, m_screen_manager);
    userControls(m_input, m_screen_manager, m_controls_state, m_window);

    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->processInput(m_input, m_controls_state);

    // -
}

void ApplicationSingle::update(float& delta_time) {

    // Place Update Logic Here:

    if (m_window.windowConsumeFramebufferResize(m_framebuffer_extent)) {
        graphicsContextResize(m_framebuffer_extent.width, m_framebuffer_extent.height);
        if (m_screen_manager.p_screen_ptr) m_screen_manager.resize(m_framebuffer_extent.width, m_framebuffer_extent.height);
    }

    m_screen_manager.changeScreen(m_controls_state);
    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->update(delta_time);

    // -
}

void ApplicationSingle::render() {
    graphicsContextBeginFrame();

    // Place Render Logic Here:

    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->render();

    // -

    graphicsContextEndFrame();
}

void ApplicationSingle::shutdown() {

    // Place Shutdown Logic Here:

    if (m_screen_manager.p_screen_ptr) m_screen_manager.p_screen_ptr->shutdown(m_controls_state);
    
    // -

    m_window.windowShutdown();
}

void ApplicationSingle::run() {
    initialize();
    logNewGLErrors();

    running = true;
    while (!m_window.windowShouldClose()) {
        m_timer.timerUpdate();
        float delta_time = m_timer.timerDeltaTime();

        processInput();
        update(delta_time);
        render();
        logNewGLErrors();

        m_window.windowSwapBuffers();
    }
    shutdown();
}
