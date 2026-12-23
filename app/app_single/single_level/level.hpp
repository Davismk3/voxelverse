#pragma once

#include "../single_world/world.hpp"

#include "level_parameters.hpp"
#include "level_state.hpp"

// Level
struct Level {
    std::vector<World> level_worlds = {};
    LevelParameters level_parameters;
    LevelState level_state;
};
