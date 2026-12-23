#include "world_motion.hpp"

void updateWorldOrbit(Level& r_level, World& r_world, Player& r_player, float& g_delta_time) {
    bool player_on_world = r_player.player_state.p_current_world == &r_world;  // if player on world, shift level position according to new world position
    Vector3D player_world_position;
    
    if (player_on_world) player_world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);

    if (r_world.world_parameters.orbit_period_seconds > 1.0) r_world.world_state.world_orbit_radians += double(g_delta_time) * 2.0 * PI / r_world.world_parameters.orbit_period_seconds;
    int j = r_world.world_parameters.orbit_world_index;
    
    // Orbit Planet
    if (r_world.world_parameters.orbit_world_index != 0) {
        World& r_parent_world = r_level.level_worlds[r_world.world_parameters.orbit_world_index];
        Vector3D axis = r_parent_world.world_state.world_level_position;
        
        r_world.world_state.world_level_position = {
            r_parent_world.world_parameters.orbit_radius_cubes * std::cos(r_parent_world.world_state.world_orbit_radians) + 
            r_world.world_parameters.orbit_radius_cubes * std::cos(r_world.world_state.world_orbit_radians), 
            0.0,
            r_parent_world.world_parameters.orbit_radius_cubes * std::sin(r_parent_world.world_state.world_orbit_radians) + 
            r_world.world_parameters.orbit_radius_cubes * std::sin(r_world.world_state.world_orbit_radians)
        };
    }
    
    // Orbit Sun
    else {
        r_world.world_state.world_level_position = {
            r_world.world_parameters.orbit_radius_cubes * std::cos(r_world.world_state.world_orbit_radians), 
            0.0, 
            r_world.world_parameters.orbit_radius_cubes * std::sin(r_world.world_state.world_orbit_radians)
        };
    }

    if (player_on_world) r_player.player_state.player_level_position = levelPosition_From_WorldPosition(player_world_position, r_world);
}

void updateWorldRotation(Level& r_level, World& r_world, Player& r_player, float& g_delta_time) {
    bool player_on_world = r_player.player_state.p_current_world == &r_world;
    Vector3D player_world_position;
    
    if (player_on_world) player_world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);

    const double old_rotation_radians = r_world.world_state.world_rotation_radians;

    if (r_world.world_parameters.rotation_period_seconds > 0.0) r_world.world_state.world_rotation_radians -= double(g_delta_time) * 2.0 * PI / r_world.world_parameters.rotation_period_seconds;
    const double rotation_delta = r_world.world_state.world_rotation_radians - old_rotation_radians;

    if (r_player.player_state.player_in_a_world && r_player.player_state.p_current_world == &r_world) {
        r_player.player_state.player_level_position = levelPosition_From_WorldPosition(player_world_position, r_world);
        const QuaternionD delta_rotation = QuaternionD::axisAngleQuaternion({0.0, 1.0, 0.0}, rotation_delta);
        
        r_player.player_state.player_look = delta_rotation.quaternionRotateVector(r_player.player_state.player_look).vectorNormalized();
        r_player.player_state.player_up = delta_rotation.quaternionRotateVector(r_player.player_state.player_up).vectorNormalized();
        r_player.player_state.player_forward = delta_rotation.quaternionRotateVector(r_player.player_state.player_forward).vectorNormalized();
        r_player.player_state.player_right = delta_rotation.quaternionRotateVector(r_player.player_state.player_right).vectorNormalized();
        r_player.player_state.player_x_ref = delta_rotation.quaternionRotateVector(r_player.player_state.player_x_ref).vectorNormalized();
    }
}
