#include "screen_simulation.hpp"

void SimulationScreen::initialize() {

    // Place Additional Simulation Initialization Logic Here:
    
    startLevel(m_level, m_player, g_screen_data);
    initializeLevelRendering(m_shaders, m_textures, m_skybox_mesh);
    initializeLevelUI(m_level, m_player, m_menu_manager, m_data, m_menus, m_shaders, m_textures, g_screen_data);
    
    // -
}

void SimulationScreen::shutdown(ControlsState& controls_state) {

    // Place Additional Simulation Shutdown Logic Here:

    // here is where the world should be saved each time the player leaves
    // perhaps here is also where a loading screen should be triggered before the saving is called?

    // -
}

void SimulationScreen::processInput(Input& input, ControlsState& controls_state) {
    
    // Place Additional Simulation Input Logic Here:

    playerProcessInput(m_player, input, controls_state);
    inputProcessLevelUI(input, controls_state, m_level, m_player, m_menu_manager, m_data, m_menus, m_shaders, m_textures, g_screen_data);

    if (input.inputKeyPressed(Key::Q)) m_data.show_debug = !m_data.show_debug;
    if (input.inputKeyPressed(Key::I)) m_data.show_hotbar = !m_data.show_hotbar;

    m_controls_state = controls_state;  // update needs to know the upstream controls state

    // -
}

void SimulationScreen::update(float& g_delta_time) {

    // Place Additional Simulation Update Logic Here:

    // No Updates While Paused Or Just Paused
    if (m_menu_manager.current_menu == MenuFlag::pause || m_menu_manager.was_just_paused) return;

    // Timers Update
    m_data.time_elapsed += g_delta_time;
    m_data.time_menu_update_elapsed += g_delta_time;

    // Place Additional Simulation Update Logic Here:

    levelUpdate(m_level, m_player, m_data, m_menu_manager, g_screen_data, g_delta_time);
    updateLevelUI(m_level, m_player, m_data, m_shaders, m_menus, g_screen_data, g_delta_time);

    // -
}

void SimulationScreen::render() {

    // Place Additional Simulation Render Logic Here:

    renderLevel(m_level, m_player, m_data, m_shaders, m_textures, m_menu_manager, m_menus, m_skybox_mesh);

    // -
}

void SimulationScreen::resize(int framebuffer_width, int framebuffer_height) {
    if (framebuffer_width <= 0 || framebuffer_height <= 0) return;
    m_data.aspect = static_cast<float>(framebuffer_width) / static_cast<float>(framebuffer_height);

    m_data.horizontal_fov = 2.0f * std::atan(std::tan(m_data.vertical_fov / 2.0) * m_data.aspect);
    m_data.tan_horizontal_fov = std::tan(m_data.horizontal_fov / 2.0f);

    Matrix4F projection =  Matrix4F::orthographicMatrix(-m_data.aspect, m_data.aspect, -1.0f, 1.0f, -20.0f, 20.0f);

    m_shaders.basic_shader.shaderSetMat4("u_projection", projection);
    m_shaders.voxelverse_shader.shaderSetMat4("u_projection", projection);

    m_menus.pause_menu.resize(projection, m_data.aspect);
    m_menus.debug_menu.resize(projection, m_data.aspect);
    m_menus.hud_menu.resize(projection, m_data.aspect);
    m_menus.inventory_menu.resize(projection, m_data.aspect);

    m_menus.survival_hud_menu.resize(projection, m_data.aspect);

    for (int i = 0; i < m_menus.debug_menu.m_texts.size(); ++i) m_menus.debug_menu.m_texts[i].m_start_position.u = -m_data.aspect + 0.025;
    
    // Survival Hud
    m_menus.survival_hud_menu.m_texts[0].m_start_position.u = -m_data.aspect + 0.025;
    m_menus.survival_hud_menu.m_texts[1].m_start_position.u = m_data.aspect - 0.025;
    for (int i = 0; i < m_menus.survival_hud_menu.m_panels.size(); ++i) {
        float border = m_menus.survival_hud_menu.m_panels[i].m_panel_config.width * m_menus.survival_hud_menu.m_panels[i].m_panel_config.pixel_size * m_menus.survival_hud_menu.m_panels[i].m_panel_config.height / 12.0f;
        float step = 2.0f * (m_menus.survival_hud_menu.m_panels[i].m_panel_config.width + border) + 0.0f;
       
        // Item slots
        if (i < 5) m_menus.survival_hud_menu.m_panels[i].m_panel_config.center_position.u = -m_data.aspect + 2.0f * m_menus.survival_hud_menu.m_panels[i].m_panel_config.width+ i * step;
        else m_menus.survival_hud_menu.m_panels[i].m_panel_config.center_position.u = m_data.aspect - 2.0f * m_menus.survival_hud_menu.m_panels[i].m_panel_config.width - (i - 5) * step;
    }

}
