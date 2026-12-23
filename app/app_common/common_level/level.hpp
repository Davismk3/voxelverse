#pragma once

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "level_parameters.hpp"
#include "level_state.hpp"

// Level
struct Level {
    std::vector<World> level_worlds = {};
    LevelParameters level_parameters;
    LevelState level_state;
};
