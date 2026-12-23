#pragma once

#include "screen.hpp"
#include "../../app_config.hpp"
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_object/button.hpp"
#include "../../../engine/engine_utility/vector.hpp"
#include "../../../engine/engine_utility/random.hpp"
#include "../../../engine/engine_render/draw.hpp"
#include "../../../engine/engine_object/menu.hpp"
#include "../../../engine/engine_render/texture.hpp"
#include "../../../engine/engine_render/context.hpp"
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_paths.hpp"  // Line slightly edited by Claude Code. (Entry 52)

struct Galaxy {
    float rotation_speed = 1.0f;
    float rotation_angle = 0.0f;
    float size;
    Vector3F position;
    Vector3F normal;
};

struct Star {
    float twinkle_offset = 1.0f;
    float size;
    Vector3F position;
};

enum class TitleMenus {
    selection,
    create_new,
    load,
    guide,
    settings,
    title,
};

struct CreateMenuManager {
    TitleMenus current_menu = TitleMenus::title;
    TitleMenus previous_menu = TitleMenus::title;
};

class TitleScreen : public Screen {
public: 
    TitleScreen(GlobalScreenData& data) : Screen(data) {};
    ~TitleScreen() = default;
    void initialize() override;
    void processInput(Input& input, ControlsState& controls_state) override;
    void update(float& delta_time) override;
    void render() override;
    void shutdown(ControlsState& controls_state) override;
    void resize(int framebuffer_width, int framebuffer_height) override;

private:
    Menu m_title_menu;
    Menu m_selection_menu;
    Menu m_create_menu;
    Menu m_guide_menu;
    Menu m_settings_menu;

    float m_delta_time;
    Shader m_shader; 

    int m_galaxy_count = 20;
    std::vector<Galaxy> m_galaxy_data;
    std::vector<Mesh> m_galaxy_meshes;
    Texture m_galaxy_texture;
    Texture m_special_galaxy_texture;

    int m_star_count = 50;
    std::vector<Star> m_star_data;
    std::vector<Mesh> m_star_meshes;
    Texture m_red_star_texture;
    Texture m_white_star_texture;
    Texture m_blue_star_texture;

    CreateMenuManager m_menu_manager;

    std::vector<std::string> m_saves_file_names;
    int m_saves_file_count = 0;

    int m_preset_index = 0;
    int m_lod_index = 0;

    float m_aspect = 1.0f;

    bool m_switching_menus = false;  // fixes buttons being pressed between menus
};
