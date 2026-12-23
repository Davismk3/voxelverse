#pragma once

#include "../../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)

struct AdjacentCubeData {
    Vector3I adjacent_cube_world_position;
    CubeState adjacent_cube_state;
};

struct CubePhysicsData {
    std::uint8_t same_group_count = 0;
    std::uint8_t same_cube_id_count = 0;

    Vector3I below_cube_world_position;
    CubeState below_cube_state;

    Vector3I above_cube_world_position;
    CubeState above_cube_state;

    std::vector<AdjacentCubeData> adjacent_cube_data_array;
    
    Vector3I gravity_direction;
    std::array<CubeId, 6> face_neighbor_cube_ids;

    std::array<AdjacentCubeData, 26> all_neighbor_cube_data_array;
};