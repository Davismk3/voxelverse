#include "physics_chemistry.hpp"

namespace {

    void waterMeetsLava(World& world, CubeId current_cube_id, Vector3I current_cube_world_position, AxisDirection current_cube_direction, CubeId neighbor_cube_id, Vector3I neighbor_cube_world_position) {
        if (
            neighbor_cube_id == CubeId::FreshWater_Full || neighbor_cube_id == CubeId::FreshWater_Half ||
            neighbor_cube_id == CubeId::SaltWater_Full || neighbor_cube_id == CubeId::SaltWater_Half
        ) {
            if (current_cube_id == CubeId::Lava_Full) {
                CubeState first_cube_state; first_cube_state.cube_id = CubeId::Basalt; setDirection(first_cube_state, current_cube_direction);
                CubeState second_cube_state; second_cube_state.cube_id = CubeId::Air; setDirection(second_cube_state, current_cube_direction);

                replaceCubes(world, first_cube_state, current_cube_world_position, second_cube_state, neighbor_cube_world_position);
            }

            else if (current_cube_id == CubeId::Lava_Half) {
                CubeState first_cube_state; first_cube_state.cube_id = CubeId::Obsidian; setDirection(first_cube_state, current_cube_direction);
                CubeState second_cube_state; second_cube_state.cube_id = CubeId::Air; setDirection(second_cube_state, current_cube_direction);

                replaceCubes(world, first_cube_state, current_cube_world_position, second_cube_state, neighbor_cube_world_position);
            }
        }
    }
}

void updateCubeChemistry(World& world, CubePhysicsData& neighbor_cubes_physics_data, Vector3I cube_world_position, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, ChunkAllCubeStates r_chunk_all_cube_data_unique, ChunkId chunk) {
    for (int i = 0; i < 6; ++i) {

        // Adjacent?
        if (i < 4) {
            waterMeetsLava(world, cube_data_shared.cube_id, cube_world_position, getDirection(r_cube_data_unique), neighbor_cubes_physics_data.adjacent_cube_data_array[i].adjacent_cube_state.cube_id, neighbor_cubes_physics_data.adjacent_cube_data_array[i].adjacent_cube_world_position);
        }

        // Above?
        else if (i == 4) {
            waterMeetsLava(world, cube_data_shared.cube_id, cube_world_position, getDirection(r_cube_data_unique), neighbor_cubes_physics_data.above_cube_state.cube_id, neighbor_cubes_physics_data.above_cube_world_position);
        }

        // Below?
        else {
            waterMeetsLava(world, cube_data_shared.cube_id, cube_world_position, getDirection(r_cube_data_unique), neighbor_cubes_physics_data.below_cube_state.cube_id, neighbor_cubes_physics_data.below_cube_world_position);
        }
    }
}