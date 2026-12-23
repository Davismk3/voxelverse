#pragma once

// Custom Level: reads the player-editable app/app_assets/custom/custom_level.json into WorldParameters.
// File written by Claude Code (Entry 48).

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <string>
#include <vector>

inline const std::string CUSTOM_LEVEL_PATH = "app/app_assets/custom/custom_level.json";

// Load Custom Level: returns the parameters of the worlds listed in "level_worlds", in that order (first is the sun, second is the spawn world).
// Throws std::runtime_error with a readable message (which world, which field, what was wrong) if the file is missing or invalid.
std::vector<WorldParameters> loadCustomLevel(const std::string& path = CUSTOM_LEVEL_PATH);

// Custom Level Json: the JSON text of the given worlds, every field included, in the custom level format (used to regenerate the default file).
std::string customLevelJson(const std::vector<std::string>& level_world_names, const std::vector<WorldParameters>& worlds);
