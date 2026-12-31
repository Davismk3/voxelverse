#pragma once

#include "../engine/engine_utility/vector.hpp"

#include <string>
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>

inline const std::string GAME_VERSION = "v0.0.7.c";

// Developer Tools
inline const bool DEBUG_LIGHTING_ON = false;
inline const bool STRUCTURES_ON = true;
inline const bool EROSION_ON = true;
inline const bool DEBUG_WORLD_ON = true;

// User Settings
inline const float UI_BRIGHTNESS = 0.5f;
inline const bool SMOOTH_LIGHTING = true;

// PLRGA Constants
inline const int GRID_RESOLUTION = 100;

inline const float PLAYER_SPEED = 6.3f;
inline const float PLAYER_GRAVITY = 30.0f;

inline double PLAYER_HALF_WIDTH = 0.2;  // defined here for now
inline const double PLAYER_TOTAL_HEIGHT = 1.75;  // units of cubes
inline const double PLAYER_EYE_HEIGHT = 1.65;  // units of cubes
inline const double PLAYER_AIR_ACCELERATION = 50.0;
inline const double PLAYER_GROUND_ACCELERATION = 100.0;
inline const double PLAYER_FRICTION = 0.01;
inline const double PLAYER_MAX_FALL_SPEED = 60.0;
inline const std::uint8_t PLAYER_JUMP_COOLDOWN_FRAMES = 30;
inline const double PLAYER_JUMP_SPEED = 8.0;

inline const int ATLAS_RESOLUTION = 192;
inline const int TEXTURE_RESOLUTION = 12;

inline const float MOUSE_SENSITIVITY = 0.002f;
inline const float FLY_SPEED = 16.0f;
inline const float CUBE_INTERACTION_INITIAL_DELAY = 0.25f;  // Line added by Claude Code. (Entry 13) (seconds before a held place/break button starts repeating)
inline const float CUBE_INTERACTION_REPEAT_DELAY = 0.15f;  // Line added by Claude Code. (Entry 13) (seconds between repeats while held)
inline const float FLY_SPEED_ALTITUDE_RATE = 0.5f;  // Line added by Claude Code. (Entry 6) (fly speed per unit of altitude above the nearest world's sea level)

inline const int CHUNK_SIZE = 20;
inline const int CHUNK_RENDER_DISTANCE = 10;
inline const std::uint8_t CHUNK_MAX_STRUCTURE_COUNT = 20;

inline const float TIME_BUDGET = 2.0f;
inline const int COUNT_BUDGET = 4;

inline const int NOISE_EDGE_BLEND = 50;
inline const bool EDGE_BLEND = true;
inline const int NOISE_SAMPLE_STEP = 6;

inline const int PLAYER_REACH = 6;
inline const double RAYCAST_STEP = 0.05;

inline const std::uint8_t MINIMUM_LIGHT_LEVEL = 1;
inline const std::uint8_t MAX_LIGHTING_LEVEL = 10;
inline const std::string LIGHT_BLEND_TYPE = "gradient";  // "discrete" or "gradient"

inline const float GRAVITY_LERP_SPEED = 3.0f;

inline const float DAY_LENGTH_MINUTES = 20.0f;
inline const float DAY_LENGTH_SECONDS = DAY_LENGTH_MINUTES * 60.0f;
inline const double PI = 3.14159265358979323846;

inline const std::uint8_t CUBE_FALL_SPEED_EARTH = 8;

inline const std::vector<std::string> SPLASH_TEXTS = {
    "let's go!",
    "to the stars!",
    "don't call an ambulance for a sore knee 'due to the rain' at midnight, please!",
};

inline const std::vector<std::string> LOADING_SCREEN_TEXTS = { 
    "Your Galaxy to the Guide:"

    "The word 'Emerth' is actually a corruption of the phrase 'um, Earth', which was the gauche Emerther response when asked about their origins.",
    "There is some overlap with hybridization, but generally there are four spacefaring alien races active in this part of the galaxy.",
    "The Emerthers are known for their intelligence and creativity; they created the Greys in their image!",
    "The Greys are antisocial at best, and unempathetic at worst.",
    "Little is known about the Starmen and their intentions. They were here before everyone else, and they might easily outlast everyone too.",
    "The Pleiadians are the youngest spacefaring aliens, and still possess remnants of empathy and kindness from their natural evolutionary past.",
    "If you see strange lights in the sky, and your species hasn't invented the airplane yet, I wouldn't get any closer if I were you.",
};

inline const Vector3I BLACK_LIGHT_CUBES_COLOR = {255, 255, 255};
inline const Vector3F SKY_COLOR = {0.3f, 0.6f, 1.0f};
inline const Vector3F WATER_COLOR = {0.157f, 0.286f, 0.835f};
inline const float FOG_START = 100.0f;
inline const float FOG_END = 1000.0f;
inline const float FOG_INV_START = 0.0f;
inline const float FOG_INV_END = 140.0f;
inline const float DRAW_DISTANCE = 1000000.0f;
