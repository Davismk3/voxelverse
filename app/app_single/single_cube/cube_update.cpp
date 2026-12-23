#include "cube_update.hpp"

// Swap Cubes: takes current cube data at two world positions and swaps them.
void swapCubes(World& world, CubeState& r_source_cube_state,  Vector3I source_cube_world_position, CubeState& r_destination_cube_state, Vector3I destination_cube_world_position) {
    CubeMotionState destination_motion_state = CubeMotionState::Moving;
    auto source_motion_it = world.world_state.CubePositionInWorld_To_Moving_Map.find(source_cube_world_position);
    if (source_motion_it != world.world_state.CubePositionInWorld_To_Moving_Map.end() &&
        source_motion_it->second == CubeMotionState::StructurallyDetached) {
        destination_motion_state = CubeMotionState::StructurallyDetached;
    }

    updateCubeInChunk(world, destination_cube_world_position, r_source_cube_state);
    updateCubeInChunk(world, source_cube_world_position, r_destination_cube_state);

    // Preserve structural detachment as the cube changes world positions.
    auto [moving_it, moving_emplace_true] = world.world_state.CubePositionInWorld_To_Moving_Map.try_emplace(destination_cube_world_position);
    moving_it->second = destination_motion_state;

    auto [cooldown_it, cooldown_emplace_true] = world.world_state.CubePositionInWorld_To_Cooldown_Map.try_emplace(destination_cube_world_position);
    std::uint8_t& r_destination_cooldown = cooldown_it->second;
    r_destination_cooldown = 0;
}

// Replace Cubes: takes new cube data and implemenets them into the given world position
void replaceCubes(World& world, CubeState& r_source_cube_state,  Vector3I source_cube_world_position, CubeState& r_destination_cube_state, Vector3I destination_cube_world_position) {
    updateCubeInChunk(world, source_cube_world_position, r_source_cube_state);
    updateCubeInChunk(world, destination_cube_world_position, r_destination_cube_state);

    // Initialize As Moving
    auto [moving_it, moving_emplace_true] = world.world_state.CubePositionInWorld_To_Moving_Map.try_emplace(destination_cube_world_position);
    moving_it->second = CubeMotionState::Moving;

    auto [cooldown_it, cooldown_emplace_true] = world.world_state.CubePositionInWorld_To_Cooldown_Map.try_emplace(destination_cube_world_position);
    std::uint8_t& r_destination_cooldown = cooldown_it->second;
    r_destination_cooldown = 0;
}
