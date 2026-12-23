#include "level_start.hpp"

namespace Spawn {

    Vector3I iterateSpawn(AxisDirection world_face) {
        
    }

    void findLevelSpawn(Level& r_level, GlobalScreenData& g_screen_data) {
        World& r_world = r_level.level_worlds[r_level.level_parameters.world_index_to_spawn_player];
        int world_radius = r_world.world_parameters.mantle_radius_cubes;

        Vector3I test_position = {0, world_radius, 0};
        if (g_screen_data.spawn_type == SpawnType::Equatorial) {
            test_position = {world_radius, 0, 0};
        }
        else if (g_screen_data.spawn_type == SpawnType::Polar) {
            test_position = {0, world_radius, 0};
        }

        SurfaceFields test_generation;
        int spawn_attempts = 200;

        // Iterate Spawn Attempts 
        for (int i = 0; i < spawn_attempts; i++) {
            generateSurface(test_position, test_generation, r_world);  // will utilize climates and other stuff later for spawn types

            // Spawn Is Valid
            if (test_generation.height_field > r_world.world_parameters.ocean_height_cubes) {
                r_world.world_state.default_spawn = test_position;
                if (g_screen_data.spawn_type == SpawnType::Polar) r_world.world_state.default_spawn.y += test_generation.height_field + 2.0f; 
                else r_world.world_state.default_spawn.x += test_generation.height_field + 2.0f; 
                return;
            }

            // Spawn Is Not Valid
            else {
                if (g_screen_data.spawn_type == SpawnType::Polar) test_position.x = randomInt(world_radius, -world_radius);
                else test_position.y = randomInt(world_radius, -world_radius);
                test_position.z = randomInt(world_radius, -world_radius);
            }
        }

        // Fallback To Last Test Position
        r_world.world_state.default_spawn = test_position;
        return;
    }

    void spawnPlayer(Level& r_level, Player& r_player) {
        World& r_world = r_level.level_worlds[r_level.level_parameters.world_index_to_spawn_player];
        Vector3D world_spawn_position = {double(r_world.world_state.default_spawn.x), double(r_world.world_state.default_spawn.y), double(r_world.world_state.default_spawn.z)};
        r_player.player_state.player_level_position = levelPosition_From_WorldPosition(world_spawn_position, r_world);
    
        // will also need to set player orientation if spawning on another owrld face
    }
}

void startLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data) {
    // Saved Level Header: the preset and world seeds must be known before any world is built  // Line added by Claude Code. (Entry 32)
    /* std::vector<int> saved_world_seeds; */  // Line removed by Claude Code. (Entry 47)
    /* if (g_screen_data.request_load_level) loadLevelHeader(g_screen_data.level_name, g_screen_data.level_preset, saved_world_seeds); */  // Line removed by Claude Code. (Entry 47)
    bool loading_level = g_screen_data.request_load_level;  // Line added by Claude Code. (Entry 47)
    std::vector<WorldParameters> saved_world_parameters;  // Line added by Claude Code. (Entry 47)
    if (loading_level) loadLevelHeader(g_screen_data.level_name, g_screen_data.level_preset, saved_world_parameters);  // Line significantly edited by Claude Code. (Entry 47) (each world's full saved parameters, including its seed)

    //std::vector<WorldPreset> world_presets = LevelPreset_To_LevelWorldsPresets.at(r_level.level_parameters.level_preset);
    /* std::vector<WorldPreset> world_presets = mapAt(LevelPreset_To_LevelWorldsPresets, g_screen_data.level_preset, "world not in world presets"); */  // Line removed by Claude Code. (Entry 48)
    bool custom_level = !loading_level && g_screen_data.level_preset == LevelPreset::Custom;  // Line added by Claude Code. (Entry 48) (a new Custom Level reads its worlds from custom_level.json; a saved one uses its saved parameters)
    std::vector<WorldParameters> custom_world_parameters;  // Line added by Claude Code. (Entry 48)
    if (custom_level) custom_world_parameters = loadCustomLevel();  // Line added by Claude Code. (Entry 48) (throws a readable error if the file is invalid)
    std::vector<WorldPreset> world_presets;  // Line added by Claude Code. (Entry 48)
    if (!loading_level && !custom_level) world_presets = mapAt(LevelPreset_To_LevelWorldsPresets, g_screen_data.level_preset, "world not in world presets");  // Line significantly edited by Claude Code. (Entry 48) (only new preset levels use the preset map; Custom has no entry in it)

    r_level.level_parameters.level_name = g_screen_data.level_name;
    r_level.level_parameters.level_preset = g_screen_data.level_preset;  // Line added by Claude Code. (Entry 32) (otherwise every save writes the default preset)

    // --- Level Parameters: ---

    // Initialize Parameters
    /* int worlds_count = int(world_presets.size()); */  // Line removed by Claude Code. (Entry 47)
    /* int worlds_count = loading_level ? int(saved_world_parameters.size()) : int(world_presets.size()); */  // Line removed by Claude Code. (Entry 48)
    int worlds_count = loading_level ? int(saved_world_parameters.size()) : custom_level ? int(custom_world_parameters.size()) : int(world_presets.size());  // Line significantly edited by Claude Code. (Entry 48)
    int worlds_initialized = 0;
    for (int i = 0; i < worlds_count; i++) {
        World world;
        if (i != 1) world.world_state.world_orbit_radians = 2 * PI * (hash11(i, 0, 0, g_screen_data.simulation_seed) + 1.0f) / 2.0f;
        else world.world_state.world_orbit_radians = PI * 0.45 + PI;
        //world.world_parameters = WorldPreset_To_WorldParameters_Map.at(world_presets[i]);
        /* world.world_parameters = mapAt(WorldPreset_To_WorldParameters_Map, world_presets[i], "world not in map"); */  // Line removed by Claude Code. (Entry 47)
        /* world.world_parameters = loading_level ? saved_world_parameters[i] : mapAt(WorldPreset_To_WorldParameters_Map, world_presets[i], "world not in map"); */  // Line removed by Claude Code. (Entry 48)
        world.world_parameters = loading_level ? saved_world_parameters[i] : custom_level ? custom_world_parameters[i] : mapAt(WorldPreset_To_WorldParameters_Map, world_presets[i], "world not in map");  // Line significantly edited by Claude Code. (Entry 48) (Custom Level worlds from the JSON file)
        /* world.world_parameters.seed = g_screen_data.simulation_seed + i; */  // Line removed by Claude Code. (Entry 32)
        /* world.world_parameters.seed = (i < int(saved_world_seeds.size())) ? saved_world_seeds[i] : g_screen_data.simulation_seed + i; */  // Line removed by Claude Code. (Entry 47)
    if (!loading_level) world.world_parameters.seed = g_screen_data.simulation_seed + i;  // Line significantly edited by Claude Code. (Entry 47) (a loaded world's seed is already in its saved parameters)
        startWorld(world, g_screen_data);
        ++worlds_initialized;
        std::cout << std::to_string(worlds_initialized) + " worlds initialized \n";
        r_level.level_worlds.push_back(std::move(world));
    }       

    // Set Orbital/Rotation Parameters
    for (int i = 0; i < worlds_count; i++) {
        World& r_world = r_level.level_worlds[i];

        // Orbital
        std::string orbits_this_world = r_level.level_worlds[i].world_parameters.orbits_this_world;
        if (orbits_this_world != "None") {
            for (int j = 0; j < worlds_count; j++) {
                std::string contender_world = r_level.level_worlds[j].world_parameters.name;
                if (orbits_this_world == contender_world) {
                    r_world.world_parameters.orbit_world_index = j;
                }
            }
        }

        // Rotation
        double orbit_radius = r_world.world_parameters.orbit_radius_cubes;
        r_world.world_parameters.orbit_period_seconds = 2.0 * PI * std::sqrt(orbit_radius * orbit_radius * orbit_radius / 10000000000.0);
        if (r_world.world_parameters.tidally_locked) r_world.world_parameters.rotation_period_seconds = 2.0 * PI * std::sqrt(orbit_radius * orbit_radius * orbit_radius / 10000000000.0);
        
    }

    for (World& r_world : r_level.level_worlds) {
        float zero_delta_time = 0.0f;
        updateWorldOrbit(r_level, r_world, r_player, zero_delta_time);
    }

    // --- Level State: ---

    // Load Level
    if (g_screen_data.request_load_level) {
        loadLevel(r_level, r_player, g_screen_data);  // loads level player and worlds states
    }

    // New Level
    else {
        Spawn::findLevelSpawn(r_level, g_screen_data);
        Spawn::spawnPlayer(r_level, r_player);
    }

    // --- Player State: ---
    
    r_player.player_state.game_mode = g_screen_data.game_mode;
}
