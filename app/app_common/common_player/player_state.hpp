#pragma once

#include "../../../engine/engine_utility/vector.hpp"
#include "../../../engine/engine_render/camera.hpp"

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_cube/cube.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_screen/screen.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <array>

enum class SlopePlacementMode {
    Up,
    Down,
    Side,
};

// Player's hotbar selection. Is stored per player since it may differ per player.
inline std::array<CubeId, 10> PlayerHotbarCreative = {
    CubeId::SiltyDirt,
    CubeId::Slate,
    CubeId::StoneyAsteroid,
    CubeId::LightBulb_Red,
    CubeId::LightBulb_Green,
    CubeId::LightBulb_Blue,
    CubeId::LightBulb_Yellow,
    CubeId::LightBulb_Cyan,
    CubeId::LightBulb_Magenta,
    CubeId::LightBulb_Orange,
};

inline std::array<CubeId, 2> PlayerHotbarSurvival_Blocks = {
    CubeId::Air,
    CubeId::Air,
};

inline std::array<int, 5> PlayerHotbarSurvival_Items = {
    0, 
    0, 
    0, 
    0, 
    0,
};

struct PlayerState {
    GameMode game_mode = GameMode::Creative;

    Vector3D player_level_position = {0.0, 50.0, 0.0};  // Player's eye/camera level position in the level.
    Vector3D player_velocity = {0.0, 0.0, 0.0};

    Vector3D player_up = {0.0, 1.0, 0.0};
    Vector3D player_right = {1.0, 0.0, 0.0};
    Vector3D player_forward = {0.0, 0.0, -1.0};
    Vector3D player_look = {0.0, 0.0, -1.0};
    Vector3D player_x_ref = {1.0, 0.0, 0.0};
    
    float player_yaw = 0.0f;
    float player_pitch = 0.0f;

    bool player_in_a_world = false;
    double player_altitude = 0.0;  // Line added by Claude Code. (Entry 6) (altitude above the nearest world's sea level)
    bool player_is_flying = true;
    int player_fly_speed = 1;
    bool player_is_grounded = false;
    bool player_was_grounded = false;

    uint8_t player_jump_cooldown = 0;
    bool player_interaction_held = false;  // Line added by Claude Code. (Entry 13) (place/break button held since the last action)
    float player_next_interaction_time = 0.0f;  // Line added by Claude Code. (Entry 13) (m_time_elapsed when a held button may act again)
    bool player_place_half = false;  // Line added by Claude Code. (Entry 33) (inventory Geometry button: place slopes/slabs instead of full cubes)
    SlopePlacementMode player_slope_placement_mode = SlopePlacementMode::Up;

    std::array<CubeId, 10> m_player_hotbar_creative = PlayerHotbarCreative;
    std::array<CubeId, 2> m_player_hotbar_survival_blocks = PlayerHotbarSurvival_Blocks;
    std::array<int, 5> m_player_hotbar_survival_items = PlayerHotbarSurvival_Items;

    World* p_current_world = nullptr;  // a pointer to the world the player is currently on 
};
