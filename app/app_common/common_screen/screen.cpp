#include "screen.hpp"

// These Must Be Here, Not In .hpp
#include "screen_title.hpp"
#include "screen_simulation.hpp"

void ScreenManager::changeScreen(ControlsState& g_controls_state) {
    if (m_current_screen != m_previous_screen) {
        if (p_screen_ptr) p_screen_ptr->shutdown(g_controls_state);

        switch (m_current_screen) {
            case ScreenType::Title:
                p_screen_ptr = std::make_unique<TitleScreen>(p_screen_ptr->g_screen_data);
                break;
            case ScreenType::Simulation:
                p_screen_ptr = std::make_unique<SimulationScreen>(p_screen_ptr->g_screen_data);
                break;
            case ScreenType::None:
                p_screen_ptr.reset();
                break;
        }
        if (p_screen_ptr) {
            p_screen_ptr->initialize();
            p_screen_ptr->resize(m_framebuffer_width, m_framebuffer_height);
        }

        m_previous_screen = m_current_screen;
    }
}

void ScreenManager::initialize(GlobalScreenData& data) {
    m_current_screen = ScreenType::Title;
    m_previous_screen = m_current_screen;
    p_screen_ptr = std::make_unique<TitleScreen>(data);
}

void ScreenManager::resize(int width, int height) {
    m_framebuffer_width = width;
    m_framebuffer_height = height;

    if (p_screen_ptr) p_screen_ptr->resize(width, height);
}
