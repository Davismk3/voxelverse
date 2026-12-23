#include "physics_basic.hpp"

namespace {

    // Sideways Move Allowed: only partly downhill moves, or level moves that stay in the same gravity region (stops oscillation at world edges where gravity is diagonal)  // Line added by Claude Code. (Entry 9)
    bool sidewaysMoveAllowed(World& world, Vector3I from_cube_world_position, Vector3I to_cube_world_position, Vector3I gravity_direction) {  // Line added by Claude Code. (Entry 9)
        Vector3I direction = to_cube_world_position - from_cube_world_position;  // Line added by Claude Code. (Entry 9)
        int downhill = direction.x * gravity_direction.x + direction.y * gravity_direction.y + direction.z * gravity_direction.z;  // Line added by Claude Code. (Entry 9)
        if (downhill > 0) return true;  // Line added by Claude Code. (Entry 9)
        return downhill == 0 && gravityDirection_From_PositionInWorld(to_cube_world_position, world) == gravity_direction;  // Line added by Claude Code. (Entry 9)
    }  // Line added by Claude Code. (Entry 9)

    // Cube Filling: If a half liquid cube is above another half liquid cube, they will combine into a single full variant of itself.
    bool cubeFill(World& world, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, Vector3I cube_world_position, CubePhysicsData cube_physics_data, bool& r_is_moving, std::uint8_t& r_cooldown, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkId chunk) {
        //const CubeDataShared& cube_data_shared = cubeDataShared_From_CubeId(r_cube_data_unique.cube_id);
        auto it = cube_data_shared.CubeId_To_CubeFallsIn_Map.find(CubeId::Air);

        // Can't Fill Due To Doesn't Fall In Air
        if (it == cube_data_shared.CubeId_To_CubeFallsIn_Map.end()) {
            return false;
        }

        // Can't Fill Due To Index
        if (cube_physics_data.below_cube_state.cube_id != r_cube_data_unique.cube_id) {
            return false;
        }

        // Can Fill, But Is Waiting On Cooldown
        if (r_cooldown < it->second.cube_fall_cooldown) {
            ++r_cooldown;
            return true;
        }
        r_cooldown = 0;

        AxisDirection axis_direction = getDirection(r_cube_data_unique);  // Line added by Claude Code. (Entry 34)
        /* CubeState air_cube_state; air_cube_state.cube_id = CubeId::Air; */  // Line removed by Claude Code. (Entry 34)
        /* CubeState full_cube_state; air_cube_state.cube_id = cube_data_shared.full_version_id; */  // Line removed by Claude Code. (Entry 34)
        CubeState air_cube_state; air_cube_state.cube_id = CubeId::Air; setDirection(air_cube_state, axis_direction);  // Line slightly edited by Claude Code. (Entry 34) (direction set like the other physics cases)
        CubeState full_cube_state; full_cube_state.cube_id = cube_data_shared.full_version_id; setDirection(full_cube_state, axis_direction);  // Line significantly edited by Claude Code. (Entry 34) (was setting air_cube_state, so the full cube landed on top and Air below)

        // Fill
        replaceCubes(world, air_cube_state, cube_world_position, full_cube_state, cube_physics_data.below_cube_world_position);

        return true;

    }

    // Cube FLowing: If a full liquid cube is adjacent to air, it will split into two half variants of itself.
    bool cubeFlow(World& world, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, Vector3I cube_world_position, CubePhysicsData cube_physics_data, bool& r_is_moving, std::uint8_t& r_cooldown, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkId chunk) {
        const CubeParameters& below_cube_data_shared = cubeParameters_From_CubeId(cube_physics_data.below_cube_state.cube_id);
        auto falls_it = below_cube_data_shared.CubeId_To_CubeFallsIn_Map.find(cube_physics_data.below_cube_state.cube_id);

        // Can't Flow Due To Ability To Fall
        if (falls_it != below_cube_data_shared.CubeId_To_CubeFallsIn_Map.end()) {
            return false;
        }

        int start_i = randomInt(3, 0);
        for (int i = 0; i < 4; ++i) {
            int final_i = (start_i + i) % 4;

            // Pull Data
            AdjacentCubeData adjacent_cube_data = cube_physics_data.adjacent_cube_data_array[final_i];
            if (!sidewaysMoveAllowed(world, cube_world_position, adjacent_cube_data.adjacent_cube_world_position, cube_physics_data.gravity_direction)) continue;  // Line added by Claude Code. (Entry 9)
            CubeId adjacent_cube_id = adjacent_cube_data.adjacent_cube_state.cube_id;
            Vector3I adjacent_cube_world_position = adjacent_cube_data.adjacent_cube_world_position;

            auto spreads_it = cube_data_shared.CubeId_To_CubeSpreadsIn_Map.find(adjacent_cube_id);
            if (spreads_it == cube_data_shared.CubeId_To_CubeSpreadsIn_Map.end()) continue;  // current cube_id doesn't spread in adjacent cube_id, so skip
            int shared_spread_cooldown = spreads_it->second.cube_spread_cooldown;
            int shared_spread_height = spreads_it->second.cube_spread_height;

            bool can_flow = true;
            int cube_spread_cooldown = shared_spread_cooldown;

            // Can Flow, But Is Waiting On Cooldown
            if (r_cooldown < cube_spread_cooldown) {
                ++r_cooldown;
                return true;
            }
            r_cooldown = 0;

            // Flow
            r_is_moving = true;

            AxisDirection axis_direction = getDirection(r_cube_data_unique);
            /* CubeState first_cube_state; first_cube_state.cube_id = adjacent_cube_id; setDirection(first_cube_state, axis_direction); */  // Line removed by Claude Code. (Entry 34)
            CubeState first_cube_state; first_cube_state.cube_id = cube_data_shared.half_version_id; setDirection(first_cube_state, axis_direction);  // Line significantly edited by Claude Code. (Entry 34) (swapCubes writes this to the neighbor: the neighbor now gets a half too, instead of the full cube just shrinking to a half and losing the other half)
            CubeState second_cube_state; second_cube_state.cube_id = cube_data_shared.half_version_id; setDirection(second_cube_state, axis_direction);

            swapCubes(world, first_cube_state, cube_world_position, second_cube_state, adjacent_cube_world_position);
            return true;
        }
        return false;
    }

    // Cube Rolling: If a cube is moving, it may roll down hills it otherwise wouldn't.
    bool cubeRoll(World& world, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, Vector3I cube_world_position, CubePhysicsData cube_physics_data, bool& r_is_moving, std::uint8_t& r_cooldown, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkId chunk) {
        const CubeParameters& below_cube_data_shared = cubeParameters_From_CubeId(cube_physics_data.below_cube_state.cube_id);
        auto falls_it = below_cube_data_shared.CubeId_To_CubeFallsIn_Map.find(cube_physics_data.below_cube_state.cube_id);

        // Can't Roll Due To Ability To Fall
        if (falls_it != below_cube_data_shared.CubeId_To_CubeFallsIn_Map.end()) {
            return false;
        }

        // Can't Roll Due To Not Moving
        auto moving_it = world.world_state.CubePositionInWorld_To_Moving_Map.find(cube_world_position);
        if (moving_it == world.world_state.CubePositionInWorld_To_Moving_Map.end() || moving_it->second == CubeMotionState::Stationary) {
            return false;
        }

        int start_i = randomInt(3, 0);
        for (int i = 0; i < 4; ++i) {
            int final_i = (start_i + i) % 4;

            // Pull Data
            AdjacentCubeData adjacent_cube_data = cube_physics_data.adjacent_cube_data_array[final_i];
            if (!sidewaysMoveAllowed(world, cube_world_position, adjacent_cube_data.adjacent_cube_world_position, cube_physics_data.gravity_direction)) continue;  // Line added by Claude Code. (Entry 9)
            CubeId adjacent_cube_id = adjacent_cube_data.adjacent_cube_state.cube_id;
            Vector3I adjacent_cube_world_position = adjacent_cube_data.adjacent_cube_world_position;

            auto spreads_it = cube_data_shared.CubeId_To_CubeFallsIn_Map.find(adjacent_cube_id);
            if (spreads_it == cube_data_shared.CubeId_To_CubeFallsIn_Map.end()) continue;  // current cube_id doesn't spread in adjacent cube_id, so skip
            int shared_roll_cooldown = spreads_it->second.cube_fall_cooldown;

            bool can_roll = true;
            int cube_roll_cooldown = shared_roll_cooldown;

            // Depth Check
            for (int depth_i = 1; depth_i <= 1; ++depth_i) {
                Vector3I check_cube_world_position = {adjacent_cube_world_position + cube_physics_data.gravity_direction * depth_i};
                if (!worldPositionIsInWorld(check_cube_world_position, world)) break;
                ChunkId check_chunk = chunkId_From_PositionInWorld(check_cube_world_position); 
                Vector3I check_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(check_cube_world_position);
                ChunkAllCubeStates* p_check_chunk_all_cube_data_unique = &r_chunk_all_cube_data_unique;

                // Separate Chunk Handling 
                if (check_chunk != chunk) {
                    if (std::find(world.world_state.active_chunks.begin(), world.world_state.active_chunks.end(), check_chunk) == world.world_state.active_chunks.end()) continue;  // chunk outside render distance early exti
                    auto chunk_it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(check_chunk);
                    if (chunk_it == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) continue;  // chunk not generated early exit
                    p_check_chunk_all_cube_data_unique = &chunk_it->second;
                }

                // Pull Data
                CubeState& r_check_cube_data_unique = p_check_chunk_all_cube_data_unique->at(check_cube_chunk_position);
                const CubeParameters&  neighbor_cube_data_shared = cubeParameters_From_CubeId(r_check_cube_data_unique.cube_id);
                auto it = cube_data_shared.CubeId_To_CubeFallsIn_Map.find(r_check_cube_data_unique.cube_id);
        
                // Can't Spread Due To Index
                if (it == cube_data_shared.CubeId_To_CubeFallsIn_Map.end()) {
                    can_roll = false;
                    break;
                }
                cube_roll_cooldown = it->second.cube_fall_cooldown;
            }
            
            if (!can_roll) continue;
        
            // Can Roll, But Is Waiting On Cooldown
            if (r_cooldown < cube_roll_cooldown) {
                ++r_cooldown;
                return true;
            }
            r_cooldown = 0;

            // Roll
            r_is_moving = true;

            AxisDirection axis_direction = getDirection(r_cube_data_unique);
            CubeState first_cube_state; first_cube_state.cube_id = r_cube_data_unique.cube_id; setDirection(first_cube_state, axis_direction);
            CubeState second_cube_state; second_cube_state.cube_id = adjacent_cube_id; setDirection(second_cube_state, axis_direction);

            swapCubes(world, first_cube_state, cube_world_position, second_cube_state, adjacent_cube_world_position);
            return true;
        }
        return false;
    }

    // Cube Toppling: If you pillar too tall, it may topple over.
    bool cubeTopple(World& world, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, Vector3I cube_world_position, CubePhysicsData cube_physics_data, bool& r_is_moving, std::uint8_t& r_cooldown, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkId chunk) {
        const CubeParameters& below_cube_data_shared = cubeParameters_From_CubeId(cube_physics_data.below_cube_state.cube_id);
        auto falls_it = below_cube_data_shared.CubeId_To_CubeFallsIn_Map.find(cube_physics_data.below_cube_state.cube_id);

        // Can't Topple Due To Ability To Fall
        if (falls_it != below_cube_data_shared.CubeId_To_CubeFallsIn_Map.end()) {
            return false;
        }

        int start_i = randomInt(3, 0);
        for (int i = 0; i < 4; ++i) {
            int final_i = (start_i + i) % 4;

            // Pull Data
            AdjacentCubeData adjacent_cube_data = cube_physics_data.adjacent_cube_data_array[final_i];
            if (!sidewaysMoveAllowed(world, cube_world_position, adjacent_cube_data.adjacent_cube_world_position, cube_physics_data.gravity_direction)) continue;  // Line added by Claude Code. (Entry 9)
            CubeId adjacent_cube_id = adjacent_cube_data.adjacent_cube_state.cube_id;
            Vector3I adjacent_cube_world_position = adjacent_cube_data.adjacent_cube_world_position;
            //const CubeDataShared& adjacent_cube_data_shared = cubeDataShared_From_CubeId(adjacent_cube_id);

            auto spreads_it = cube_data_shared.CubeId_To_CubeSpreadsIn_Map.find(adjacent_cube_id);
            if (spreads_it == cube_data_shared.CubeId_To_CubeSpreadsIn_Map.end()) continue;  // current cube_id doesn't spread in adjacent cube_id, so skip
            int shared_spread_cooldown = spreads_it->second.cube_spread_cooldown;
            int shared_spread_height = spreads_it->second.cube_spread_height;

            bool can_spread = false;
            int cube_spread_cooldown = shared_spread_cooldown;

            // Depth Check
            for (int depth_i = 1; depth_i <= shared_spread_height; ++depth_i) {
                Vector3I check_cube_world_position = {adjacent_cube_world_position + cube_physics_data.gravity_direction * depth_i};
                if (!worldPositionIsInWorld(check_cube_world_position, world)) break;
                ChunkId check_chunk = chunkId_From_PositionInWorld(check_cube_world_position); 
                Vector3I check_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(check_cube_world_position);
                ChunkAllCubeStates* p_check_chunk_all_cube_data_unique = &r_chunk_all_cube_data_unique;

                // Separate Chunk Handling 
                if (check_chunk != chunk) {
                    if (std::find(world.world_state.active_chunks.begin(), world.world_state.active_chunks.end(), check_chunk) == world.world_state.active_chunks.end()) continue;  // chunk outside render distance early exti
                    auto chunk_it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(check_chunk);
                    if (chunk_it == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) continue;  // chunk not generated early exit
                    p_check_chunk_all_cube_data_unique = &chunk_it->second;
                }

                // Pull Data
                CubeState& r_check_cube_data_unique = p_check_chunk_all_cube_data_unique->at(check_cube_chunk_position);
                const CubeParameters&  neighbor_cube_data_shared = cubeParameters_From_CubeId(r_check_cube_data_unique.cube_id);
                auto it = cube_data_shared.CubeId_To_CubeSpreadsIn_Map.find(r_check_cube_data_unique.cube_id);
        
                // Can't Spread Due To Index
                if (it == cube_data_shared.CubeId_To_CubeSpreadsIn_Map.end()) {
                    can_spread = false;
                    break;
                } 
                else can_spread = true;
                cube_spread_cooldown = it->second.cube_spread_cooldown;
            }
            
            if (!can_spread) continue;
        
            // Can Spread, But Is Waiting On Cooldown
            if (r_cooldown < cube_spread_cooldown) {
                ++r_cooldown;
                return true;
            }
            r_cooldown = 0;

            // Spread
            r_is_moving = true;

            AxisDirection axis_direction = getDirection(r_cube_data_unique);
            CubeState first_cube_state; first_cube_state.cube_id = r_cube_data_unique.cube_id; setDirection(first_cube_state, axis_direction);
            CubeState second_cube_state; second_cube_state.cube_id = adjacent_cube_id; setDirection(second_cube_state, axis_direction);

            swapCubes(world, first_cube_state, cube_world_position, second_cube_state, adjacent_cube_world_position);
            return true;
        }
        return false;
    }

    // Cube Falling: If a cube is unstable, it may fall.
    bool cubeFall(World& world, ChunkId chunk, ChunkAllCubeStates& r_chunk_all_cube_data_unique, CubeState& r_cube_data_unique, Vector3I cube_world_position, CubePhysicsData cube_physics_data, bool& r_is_moving, std::uint8_t& r_cooldown) {
        const CubeParameters& cube_data_shared = cubeParameters_From_CubeId(r_cube_data_unique.cube_id);
        auto it = cube_data_shared.CubeId_To_CubeFallsIn_Map.find(cube_physics_data.below_cube_state.cube_id);

        // Can't Fall Due To Index
        if (it == cube_data_shared.CubeId_To_CubeFallsIn_Map.end()) {
            return false;
        }

        // Can't Fall Due To Stablity
        if (cube_physics_data.same_group_count >= cube_data_shared.minimum_neighbors_for_stability && !r_is_moving) {
            return false;
        }

        // Can Fall, But Is Waiting On Cooldown
        if (r_cooldown < it->second.cube_fall_cooldown) {
            ++r_cooldown;
            return true;
        }
        r_cooldown = 0;

        // Fall
        AxisDirection axis_direction = getDirection(r_cube_data_unique);
        CubeState first_cube_state; first_cube_state.cube_id = r_cube_data_unique.cube_id; setDirection(first_cube_state, axis_direction);
        CubeState second_cube_state; second_cube_state.cube_id = cube_physics_data.below_cube_state.cube_id; setDirection(second_cube_state, axis_direction);

        swapCubes(world, first_cube_state, cube_world_position, second_cube_state, cube_physics_data.below_cube_world_position);
        return true;
    }
}

void updateCubePhysics(World& world, CubePhysicsData& neighbor_cubes_physics_data, Vector3I cube_world_position, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, ChunkAllCubeStates r_chunk_all_cube_data_unique, ChunkId chunk, bool& r_is_moving, std::uint8_t& r_cooldown) {
    bool cube_moved_or_can_move = false;

    // Case 1: Cube Fill: checked before falling, since a half liquid also falls into its own half version, which only swapped the two halves and returned before they could combine  // Line added by Claude Code. (Entry 37)
    if (cube_data_shared.is_liquid && cube_data_shared.is_half) {  // Line added by Claude Code. (Entry 37)
        cube_moved_or_can_move = cubeFill(world, cube_data_shared, r_cube_data_unique, cube_world_position, neighbor_cubes_physics_data, r_is_moving, r_cooldown, r_chunk_all_cube_data_unique, chunk);  // Line added by Claude Code. (Entry 37)
        if (cube_moved_or_can_move) {  // Line added by Claude Code. (Entry 37)
            r_is_moving = true;  // Line added by Claude Code. (Entry 37)
            return;  // Line added by Claude Code. (Entry 37)
        }  // Line added by Claude Code. (Entry 37)
    }  // Line added by Claude Code. (Entry 37)

    // Case 2: Cube Fall
    cube_moved_or_can_move = cubeFall(world, chunk, r_chunk_all_cube_data_unique, r_cube_data_unique, cube_world_position, neighbor_cubes_physics_data, r_is_moving, r_cooldown);
    if (cube_moved_or_can_move) {
        r_is_moving = true;
        return;
    }

    // Is Liquid
    if (cube_data_shared.is_liquid) {

        // Is Half Liquid
        if (cube_data_shared.is_half) {

            /* // Case 3A: Cube Fill */  // Line removed by Claude Code. (Entry 37) (moved to Case 1)
            /* cube_moved_or_can_move = cubeFill(world, cube_data_shared, r_cube_data_unique, cube_world_position, neighbor_cubes_physics_data, r_is_moving, r_cooldown, r_chunk_all_cube_data_unique, chunk); */  // Line removed by Claude Code. (Entry 37)
            /* if (cube_moved_or_can_move) { */  // Line removed by Claude Code. (Entry 37)
                /* r_is_moving = true; */  // Line removed by Claude Code. (Entry 37)
                /* return; */  // Line removed by Claude Code. (Entry 37)
            /* } */  // Line removed by Claude Code. (Entry 37)

            // Case 3B: Cube Wave
            /*cube_moved_or_can_move = cubeFall(world, chunk, r_chunk_all_cube_data_unique, r_cube_data_unique, cube_world_position, neighbor_cubes_physics_data, r_is_moving, r_cooldown);
            if (cube_moved_or_can_move) {
                r_is_moving = true;
                continue;
            }*/
        } 

        // Is Full Liquid
        else {

            // Case 3C: Cube  Flow
            cube_moved_or_can_move = cubeFlow(world, cube_data_shared, r_cube_data_unique, cube_world_position, neighbor_cubes_physics_data, r_is_moving, r_cooldown, r_chunk_all_cube_data_unique, chunk);
            if (cube_moved_or_can_move) {
                r_is_moving = true;
                return;
            }

        }
    }

    // Case 4: Cube Topple
    cube_moved_or_can_move = cubeTopple(world, cube_data_shared, r_cube_data_unique, cube_world_position, neighbor_cubes_physics_data, r_is_moving, r_cooldown, r_chunk_all_cube_data_unique, chunk);
    if (cube_moved_or_can_move) {
        r_is_moving = true;
        return;
    }

    // Case 5: Cube Roll
    cube_moved_or_can_move = cubeRoll(world, cube_data_shared, r_cube_data_unique, cube_world_position, neighbor_cubes_physics_data, r_is_moving, r_cooldown, r_chunk_all_cube_data_unique, chunk);
    if (cube_moved_or_can_move) {
        r_is_moving = true;
        return;
    }

    // Remove If Nothing Happened
    removeActiveCube(world, cube_world_position);
}
