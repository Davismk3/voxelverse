#pragma once

#include "../common_level/level.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_object/menu.hpp"

#include <memory>
#include <stdexcept>

enum class SpawnType {
    Polar,
    Equatorial,
};

enum class GameMode {
    Survival,
    Creative,
};

// Screen Types
enum class ScreenType {
    Title,
    Simulation,
    None
};


enum class MenuFlag {
    pause,
    playing,
    inventory
};

enum class LODQuality {
    VeryHigh,
    High,
    Default,
};

struct SimulationMenuManager {
    MenuFlag current_menu = MenuFlag::playing;
    MenuFlag previous_menu = MenuFlag::playing;
    bool was_just_paused = false;
};

struct SimulationMenus {
    Menu pause_menu;
    Menu inventory_menu;
    Menu hud_menu;
    Menu debug_menu;

    Menu survival_hud_menu;
};

struct SimulationShaders {
    Shader basic_shader;
    Shader voxelverse_shader;
};

struct SimulationTextures {
    Texture block_atlas;
    Texture item_atlas;
    Texture overlay_atlas;
    Texture world_atlas;
};

struct SimulationData {
    float time_elapsed = 0.0f;
    float time_menu_update_elapsed = 0.0f;
    float aspect = 0.0f;
    int fps = 0;
    std::uint8_t hotbar_selection = 0;
    std::uint8_t previous_hotbar_selection = 0; 
    CubeId inventory_hover = CubeId::Air;
    CubeId previous_inventory_hover = CubeId::Air; 
    Vector3F sky_color = {0.0f, 0.0f, 0.0f};
    bool is_night = false;
    float night_amount = 0.0f;  // Line added by Claude Code. (Entry 41) (0 = day, 1 = night, blends through twilight; fades the stars)
    bool show_debug = false;
    bool show_hotbar = true;
    int inventory_tab = 0;
    int debug_menu_lines = 18;

    // Frustrum
    float vertical_fov = 70.0f * PI / 180.0f;
    float tan_vertical_fov = std::tan(vertical_fov / 2.0f);
    float horizontal_fov;
    float tan_horizontal_fov;
};

// Stores Data For Transfer Between Screens
struct GlobalScreenData {
    bool request_load_level = false;
    int simulation_seed = 0;
    std::string simulation_seed_string = "0";
    std::string level_name = "New World";
    LevelPreset level_preset = LevelPreset::SelSystem;
    LODQuality lod_quality = LODQuality::Default;

    SpawnType spawn_type = SpawnType::Equatorial;
    GameMode game_mode = GameMode::Creative;
    
    bool generate_slopes = false;
    bool orbits_aligned = true;

    // unused
    int homeworld_radius = 100;
    std::string world_preset = "Aerth";

    // For Title Screen
    bool to_guide = false;
    bool to_settings = false;

    // Settings
    int fog_start = 0;  // make strings so easier to understand
    int render_distance = 10;
    int chunks_in_render_distance_approx = 4188;
};

// Class To Be Overwritten By Respective Screen-Types
class Screen {
public:
    Screen(GlobalScreenData& data) : g_screen_data(data) {};
    virtual ~Screen() = default;
    virtual void initialize() = 0;    
    virtual void processInput(Input& input, ControlsState& controls_state) = 0;
    virtual void update(float& delta_time) = 0;
    virtual void render() = 0;
    virtual void shutdown(ControlsState& controls_state) = 0;
    virtual void resize(int framebuffer_width, int framebuffer_height) = 0;

    // Global Data Inherited By Each Screen
    GlobalScreenData& g_screen_data;
};

// Manages Screen Changes & Screen Inheritance
class ScreenManager {
public:

    // Initialize Screen Manager
    void initialize(GlobalScreenData& data);

    // Redirects Screen Pointer
    void changeScreen(ControlsState& controls_state);

    // Resize Screen
    void resize(int width, int height);
    
    // Screen Pointer
    std::unique_ptr<Screen> p_screen_ptr;

    // Data
    ScreenType m_current_screen;
    ScreenType m_previous_screen;

private:
    int m_framebuffer_width = 0;
    int m_framebuffer_height = 0;
};
