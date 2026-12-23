#include "level_update.hpp"

// World-Only Updates
void worldUpdates(Level& r_level, Player& r_player, SimulationData& r_simulation_data, SimulationMenuManager& r_menu_manager, GlobalScreenData& g_screen_data, float& g_delta_time) {
    bool player_is_on_a_world = false;

    // Iterate Over Each World 
    for (std::size_t world_index = 0; world_index < r_level.level_worlds.size(); ++world_index) {
        World& r_world = r_level.level_worlds[world_index];

        // Player On World
        if (worldPositionIsInWorld(worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world), r_world)) {
            player_is_on_a_world = true;
            r_player.player_state.player_in_a_world = true;
            r_player.player_state.p_current_world = &r_world;

            // Player
            updatePositionInWorld(r_player, r_world, g_delta_time);
            updateGravity_World(r_player, r_world, g_delta_time);
            if (r_menu_manager.current_menu == MenuFlag::playing) PlayerUpdateInteraction(r_player, r_world, r_simulation_data.time_elapsed);
            
            // Cube Physics
            updateActiveCubes(r_world);
            updateFloodFillCubes(r_world);

            // Chunks
            updateActiveChunks(r_player, r_world, g_screen_data);
            
            // Lighting 
            updateArtificialLighting(r_world);  
            updateNaturalLighting_Local(r_world);
            /* updateSkyLighting(r_player, r_world, r_simulation_data.sky_color, r_simulation_data.is_night); */  // Line removed by Claude Code. (Entry 41)
            updateSkyLighting(r_player, r_world, r_simulation_data.sky_color, r_simulation_data.is_night, r_simulation_data.night_amount);  // Line significantly edited by Claude Code. (Entry 41)
        } 
        
        // Player Just Left World
        else {
            if (r_player.player_state.p_current_world == &r_world) r_player.player_state.p_current_world = nullptr;

            // Unload Chunks
            unloadInactiveChunks(r_world);

            // Clear World State Sets & Queues 
            r_world.world_state.active_chunks_pending_generation_set.clear();
            r_world.world_state.active_chunks_pending_generation_deque.clear();
            r_world.world_state.active_chunks_pending_lighting_set.clear();
            r_world.world_state.active_chunks_pending_lighting_deque.clear();
            r_world.world_state.active_chunks_pending_meshing_set.clear();
            r_world.world_state.active_chunks_pending_meshing_deque.clear();
        }

        // no idea why, but this must be here and cannot be stored in the above 'else' condition. otherwise the player can't be captured by worlds
        if (!player_is_on_a_world) {
            r_player.player_state.player_in_a_world = false; 
            r_simulation_data.sky_color = {0.0f, 0.0f, 0.0f};
        }
    }
}

// Space-Only Updates
void spaceUpdates(Level& r_level, Player& r_player, float& g_delta_time) {
    if (!r_player.player_state.player_in_a_world) {

        updatePositionInSpace(r_player, g_delta_time);
        updateGravity_Space(r_player, {0.0, -1.0, 0.0}, g_delta_time);  // Snap To Universal Y+ Direction
    }
}

// Universal Updates (Happen Always, Regardless Of Player Location)
void universeUpdates(Player& r_player, Level& r_level, SimulationMenuManager& r_menu_manager, float& g_delta_time) {
    r_player.player_state.player_altitude = 1e30;  // Line added by Claude Code. (Entry 6) (lowered to the nearest world's altitude below)
    
    if (r_menu_manager.current_menu == MenuFlag::playing) updateOrientation(r_player, g_delta_time);

    for (std::size_t i = 0; i < r_level.level_worlds.size(); ++i) {
        World& r_world = r_level.level_worlds[i];

        // Dynamic Lighting Update
        updateNaturalLighting_Global(r_world);

        // update world's stored distance to player
        r_world.world_state.world_distance_to_player = float(Point{r_player.player_state.player_level_position}.pointDistanceToPoint(Point{r_world.world_state.world_level_position}));

        // Player Altitude Above This World's Sea Level (worlds are cubes, so use the largest local axis distance)  // Line added by Claude Code. (Entry 6)
        Vector3D player_local_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);  // Line added by Claude Code. (Entry 6)
        double cube_distance = std::max({std::abs(player_local_position.x), std::abs(player_local_position.y), std::abs(player_local_position.z)});  // Line added by Claude Code. (Entry 6)
        r_player.player_state.player_altitude = std::min(r_player.player_state.player_altitude, cube_distance - double(r_world.world_parameters.mantle_radius_cubes + r_world.world_parameters.ocean_height_cubes));  // Line added by Claude Code. (Entry 6)

        // World Motion (also updates player level position if on world)
        updateWorldOrbit(r_level, r_world, r_player, g_delta_time);
        updateWorldRotation(r_level, r_world, r_player, g_delta_time);
    }        
}

void levelUpdate(Level& r_level, Player& r_player, SimulationData& r_simulation_data, SimulationMenuManager& r_menu_manager, GlobalScreenData& g_global_screen_data, float& g_delta_time) {
    worldUpdates(r_level, r_player, r_simulation_data, r_menu_manager, g_global_screen_data, g_delta_time);
    spaceUpdates(r_level, r_player, g_delta_time);
    universeUpdates(r_player, r_level, r_menu_manager, g_delta_time);
}
