#include "cube_physics.hpp"

namespace {

    // Pull Surrounding Data
    CubePhysicsData getNeighborCubesPhysicsData(World& world, ChunkId chunk, ChunkAllCubeStates& r_chunk_all_cube_data_unique, Vector3I cube_chunk_position, Vector3I cube_world_position, const CubeParameters& cube_data_shared) {
        
        // Pull Data
        CubePhysicsData    cube_physics_data;
        Vector3I           gravity_direction = gravityDirection_From_PositionInWorld(cube_world_position,world);

        // Iterate Neighbors 
        int face_neighbors_found = 0;
        for (int i = 0; i < 26; ++i) {
            Vector3I neighbor_offset = NEIGHBORS_ALL[i];

            // Pull Data
            Vector3I                neighbor_cube_world_position = {cube_world_position + neighbor_offset};
            ChunkId                 neighbor_chunk = chunkId_From_PositionInWorld(neighbor_cube_world_position); 
            Vector3I                neighbor_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(neighbor_cube_world_position);
            ChunkAllCubeStates* p_neighbor_chunk_all_cube_data_unique = &r_chunk_all_cube_data_unique;

            // Separate Chunk Handling 
            if (neighbor_chunk != chunk) {
                if (std::find(world.world_state.active_chunks.begin(), world.world_state.active_chunks.end(), neighbor_chunk) == world.world_state.active_chunks.end()) continue;  // chunk outside render distance early exti
                auto chunk_it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(neighbor_chunk);
                if (chunk_it == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) continue;  // chunk not generated early exit
                p_neighbor_chunk_all_cube_data_unique = &chunk_it->second;
            }

            // Pull Data
            CubeState& r_neighbor_cube_data_unique = p_neighbor_chunk_all_cube_data_unique->at(neighbor_cube_chunk_position);
            const CubeParameters&  neighbor_cube_data_shared = cubeParameters_From_CubeId(r_neighbor_cube_data_unique.cube_id);

            // Face Neighbor IDs
            auto face_neighbor_it = std::find(std::begin(NEIGHBORS_FACE), std::end(NEIGHBORS_FACE), neighbor_offset);
            if (face_neighbor_it != std::end(NEIGHBORS_FACE)) {
                cube_physics_data.face_neighbor_cube_ids[face_neighbors_found] = r_neighbor_cube_data_unique.cube_id;
                ++face_neighbors_found;
            }

            // Update CubePhysicsData
            if (cube_data_shared.cube_group == neighbor_cube_data_shared.cube_group) ++cube_physics_data.same_group_count;
            else if (cube_data_shared.cube_group == CubeGroup::Solid && neighbor_cube_data_shared.cube_group != CubeGroup::Gas && neighbor_cube_data_shared.cube_group != CubeGroup::Fluid) ++cube_physics_data.same_group_count;
            if (cube_data_shared.cube_id == neighbor_cube_data_shared.cube_id) ++cube_physics_data.same_cube_id_count;
            if (gravity_direction == neighbor_offset) {
                cube_physics_data.below_cube_state.cube_id = neighbor_cube_data_shared.cube_id; // this should always be true for one neighbor_offset
                cube_physics_data.below_cube_world_position = neighbor_cube_world_position;
                cube_physics_data.below_cube_state = r_neighbor_cube_data_unique;
            }
            else if (neighbor_offset == gravity_direction * -1) {
                cube_physics_data.above_cube_state.cube_id = neighbor_cube_data_shared.cube_id; // this should always be true for one neighbor_offset
                cube_physics_data.above_cube_world_position = neighbor_cube_world_position;
                cube_physics_data.above_cube_state = r_neighbor_cube_data_unique;
            }
            auto it = std::find(std::begin(NEIGHBORS_FACE), std::end(NEIGHBORS_FACE), neighbor_offset);
            if (it != std::end(NEIGHBORS_FACE) && !(neighbor_offset == gravity_direction) && !(neighbor_offset == gravity_direction * -1)) {
                AxisDirection direction = getDirection(r_neighbor_cube_data_unique);
                /* cube_physics_data.adjacent_cube_data_array.push_back(AdjacentCubeData{ .adjacent_cube_world_position = {cube_world_position + neighbor_offset}, .adjacent_cube_state.cube_id = r_neighbor_cube_data_unique.cube_id, .adjacent_cube_state = r_neighbor_cube_data_unique}); */  // Line removed by Claude Code. (Entry 46)
                cube_physics_data.adjacent_cube_data_array.push_back(AdjacentCubeData{ .adjacent_cube_world_position = {cube_world_position + neighbor_offset}, .adjacent_cube_state = r_neighbor_cube_data_unique});  // Line significantly edited by Claude Code. (Entry 46) (removed the nested .adjacent_cube_state.cube_id designator: a clang-only extension that GCC rejects, and the next designator overwrote it anyway)
            }
            cube_physics_data.gravity_direction = gravity_direction;

            // All Neighbors Data
            cube_physics_data.all_neighbor_cube_data_array[i].adjacent_cube_state.cube_id = r_neighbor_cube_data_unique.cube_id;
            cube_physics_data.all_neighbor_cube_data_array[i].adjacent_cube_world_position = {cube_world_position + neighbor_offset};
            cube_physics_data.all_neighbor_cube_data_array[i].adjacent_cube_state = r_neighbor_cube_data_unique;

        }
        return cube_physics_data;
    }

}

// Update Active Cubes
void updateActiveCubes(World& world) {
    std::set<Vector3I> active_cubes = world.world_state.active_cube_world_positions;
    for (Vector3I cube_world_position : active_cubes) {  // make this have a timer and build limit

        // Pull Data
        ChunkId                     chunk = chunkId_From_PositionInWorld(cube_world_position);
        if                          (std::find(world.world_state.active_chunks.begin(), world.world_state.active_chunks.end(), chunk) == world.world_state.active_chunks.end()) continue;  // chunk outside render distance early exti
        if                          (world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk) == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) continue; // chunk not generated early exit
        // -
        ChunkAllCubeStates&     r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);
        Vector3I                cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
        //std::cout << "issue is in physics 1 \n";
        CubeState&             r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
        const CubeParameters&       cube_data_shared = cubeParameters_From_CubeId(r_cube_data_unique.cube_id);
        // -
        CubePhysicsData             neighbor_cubes_physics_data = getNeighborCubesPhysicsData(world, chunk, r_chunk_all_cube_data_unique, cube_chunk_position, cube_world_position, cube_data_shared);
        // - 
        auto                        [moving_it, moving_emplace_true] = world.world_state.CubePositionInWorld_To_Moving_Map.try_emplace(cube_world_position);
        if (moving_emplace_true)    moving_it->second = CubeMotionState::Stationary;
        CubeMotionState             motion_state = moving_it->second;
        bool                        is_moving = motion_state != CubeMotionState::Stationary;
        // - 
        auto                        [cooldown_it, cooldown_emplace_true] = world.world_state.CubePositionInWorld_To_Cooldown_Map.try_emplace(cube_world_position);
        std::uint8_t&               r_cooldown = cooldown_it->second;
        if (cooldown_emplace_true)  r_cooldown = 0;  // new entry, so initialize as false
        // -
        bool                        is_unstable = neighbor_cubes_physics_data.same_group_count < cube_data_shared.minimum_neighbors_for_stability;

        // Cube Stable And Not Moving, Deactivate
        if (!is_moving && !is_unstable) {
            removeActiveCube(world, cube_world_position);
            continue;
        }

        // Updates
        updateCubePhysics(world, neighbor_cubes_physics_data, cube_world_position, cube_data_shared, r_cube_data_unique, r_chunk_all_cube_data_unique, chunk, is_moving, r_cooldown);
        auto current_motion_it = world.world_state.CubePositionInWorld_To_Moving_Map.find(cube_world_position);
        if (current_motion_it != world.world_state.CubePositionInWorld_To_Moving_Map.end() &&
            is_moving && current_motion_it->second == CubeMotionState::Stationary) {
            current_motion_it->second = CubeMotionState::Moving;
        }
        updateCubeChemistry(world, neighbor_cubes_physics_data, cube_world_position, cube_data_shared, r_cube_data_unique, r_chunk_all_cube_data_unique, chunk);
        //CubeUnfolding::updateCubeUnfolding(world, neighbor_cubes_physics_data, cube_world_position, cube_data_shared, r_cube_data_unique, r_chunk_all_cube_data_unique, chunk);
        // weather
        // burning
    }
}

// Add Active Cube
void addActiveCube(World& world, Vector3I cube_world_position) {
    auto [cooldown_it, cooldown_emplace_true] = world.world_state.CubePositionInWorld_To_Cooldown_Map.try_emplace(cube_world_position);
    auto [moving_it, moving_emplace_true] = world.world_state.CubePositionInWorld_To_Moving_Map.try_emplace(cube_world_position);
    world.world_state.active_cube_world_positions.insert(cube_world_position);
    if (cooldown_emplace_true) cooldown_it->second = 0;  // new entry, so initialize as 0
    if (moving_emplace_true) moving_it->second = CubeMotionState::Stationary;  // new entry, so initialize as false
}

// Remove Active Cube
void removeActiveCube(World& world, Vector3I cube_world_position) {
    world.world_state.CubePositionInWorld_To_Cooldown_Map.erase(cube_world_position);
    world.world_state.CubePositionInWorld_To_Moving_Map.erase(cube_world_position);
    world.world_state.active_cube_world_positions.erase(cube_world_position);
}

// Update Flood Fill Cubes 
void updateFloodFillCubes(World& world) {
    using Clock = std::chrono::steady_clock;
    auto deadline = Clock::now() + std::chrono::duration<double, std::milli>(TIME_BUDGET);

    std::set<Vector3I> flood_fill_sources_to_remove = {};

    // One iteration for each source cube
    for (auto& [source_world_position, r_flood_fill_element] : world.world_state.CubePositionInWorld_To_FloodFillElement_Map) {

        // time limit; stops iteration for each source cube, so the entire updateFloodFillCubes function, when limit is reached
        while (!r_flood_fill_element.element_frontier_queue.empty() && Clock::now() < deadline) {
            // Pull Frontier Data
            FloodFillElementFrontier frontier_element = r_flood_fill_element.element_frontier_queue.front();
            // -
            Vector3I                frontier_cube_world_position = frontier_element.element_world_position;
            int                     frontier_level = frontier_element.element_level;
            // -
            r_flood_fill_element.element_frontier_queue.pop();

            // Pull Cube Data
            ChunkId                 chunk = chunkId_From_PositionInWorld(frontier_cube_world_position);
            if                      (world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk) == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {  // Line significantly edited by Claude Code. (Entry 1)
                r_flood_fill_element.element_is_grounded = true;  // Line added by Claude Code. (Entry 1) (chunk unloaded mid-flood; can't prove floating, so assume grounded)
                flood_fill_sources_to_remove.insert(source_world_position);  // Line added by Claude Code. (Entry 1)
                break;  // Line added by Claude Code. (Entry 1)
            }  // Line added by Claude Code. (Entry 1)
            Vector3I                cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(frontier_cube_world_position);
            // -
            //std::cout << "issue is in physics 4 \n";
            ChunkAllCubeStates&     r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);
            //std::cout << "issue is in physics 1 \n";
            CubeState&              r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
            const CubeParameters&   cube_data_shared = cubeParameters_From_CubeId(r_cube_data_unique.cube_id);
            
            // Check Each Neighbor
            for (const Vector3I& direction : NEIGHBORS_FACE) {
                Vector3I neighbor_cube_world_position = {frontier_cube_world_position + direction};
                // Neighbor Not In World Or Was Visited Early Exit (ungenerated neighbors are handled below as grounded)  // Line slightly edited by Claude Code. (Entry 1)
                if (
                    !worldPositionIsInWorld(neighbor_cube_world_position, world) ||
                    /* world.world_state.ChunkId_To_ChunkAllCubeDataUnique_Map.find(chunkId_From_CubePositionInWorld(frontier_cube_world_position)) == world.world_state.ChunkId_To_ChunkAllCubeDataUnique_Map.end() || */  // Line removed by Claude Code. (Entry 1)
                    r_flood_fill_element.element_visited_world_position_setset.find(neighbor_cube_world_position) != r_flood_fill_element.element_visited_world_position_setset.end()
                ) {
                    continue;
                }

                // neighbor is valid, now check if it is solid or not

                // Pull Data
                ChunkId                 neighbor_chunk = chunkId_From_PositionInWorld(neighbor_cube_world_position);  // note neighbor_chunk = chunk in most cases
                Vector3I                neighbor_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(neighbor_cube_world_position);
                ChunkAllCubeStates*     p_neighbor_chunk_all_cube_data_unique = &r_chunk_all_cube_data_unique;

                // Neighbor Cube In Different Chunk
                if (neighbor_chunk != chunk) {
                    auto chunk_it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(neighbor_chunk);

                    // Neighbor Chunk Not Generated; can't prove floating, so assume grounded  // Line added by Claude Code. (Entry 1)
                    if (chunk_it == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {  // Line added by Claude Code. (Entry 1)
                        r_flood_fill_element.element_is_grounded = true;  // Line added by Claude Code. (Entry 1)
                        break;  // Line added by Claude Code. (Entry 1)
                    }  // Line added by Claude Code. (Entry 1)

                    // Redirect Pointer
                    /* if (chunk_it != world.world_state.ChunkId_To_ChunkAllCubeDataUnique_Map.end()) { */  // Line removed by Claude Code. (Entry 1)
                    p_neighbor_chunk_all_cube_data_unique = &chunk_it->second;  // Line slightly edited by Claude Code. (Entry 1)
                    /* } */  // Line removed by Claude Code. (Entry 1)
                }

                // Pull Data
                CubeState& r_neighbor_cube_data_unique = p_neighbor_chunk_all_cube_data_unique->at(neighbor_cube_chunk_position);
                const CubeParameters&  neighbor_cube_data_shared = cubeParameters_From_CubeId(r_neighbor_cube_data_unique.cube_id);

                // Neighbor Is Valid 
                if (
                    neighbor_cube_data_shared.cube_group == CubeGroup::Solid ||
                    neighbor_cube_data_shared.cube_group == CubeGroup::Loose
                ) {
                    int next_frontier_level = frontier_level - 1;
                    r_flood_fill_element.element_visited_world_position_setset.insert(neighbor_cube_world_position);  // Line significantly edited by Claude Code. (Entry 1) (only solid cubes are visited, so the set is exactly the segment that falls)
                    r_flood_fill_element.element_steps--;  // Line significantly edited by Claude Code. (Entry 1)

                    // Grounded (segment is larger than the cube budget)  // Line slightly edited by Claude Code. (Entry 1)
                    if (r_flood_fill_element.element_steps <= 0) {  // Line significantly edited by Claude Code. (Entry 1)
                        r_flood_fill_element.element_is_grounded = true;

                    // Append Next Element
                    } else {
                        FloodFillElementFrontier next_frontier_element = {
                            .element_world_position = neighbor_cube_world_position,
                            .element_level = next_frontier_level,
                        };
                        r_flood_fill_element.element_frontier_queue.push(next_frontier_element);
                    }
                }
            }

            // Grounded
            if (r_flood_fill_element.element_is_grounded) {
                flood_fill_sources_to_remove.insert(source_world_position);
                /* std::cout << "grounded" << "\n"; */  // Line removed by Claude Code. (Entry 1)
                break;
            }
            
            // Floating
            else if (r_flood_fill_element.element_frontier_queue.empty()) {
                // remove from map and also clal function to make this whole floating object fall
                // call floating blocks handling function to make all blocks have moving value of >1 (perhaps 10 to ensure they all fall?) iterate decrease during active cubes update
                
                for (Vector3I cube_world_position : r_flood_fill_element.element_visited_world_position_setset) {
                    addActiveCube(world, cube_world_position);
                    //std::cout << "issue is in physics 2 \n";
                    world.world_state.CubePositionInWorld_To_Moving_Map.at(cube_world_position) = CubeMotionState::Moving;
                    /* std::cout << "floating" << "\n"; */  // Line removed by Claude Code. (Entry 1)
                    // world.world_state.CubePositionInWorld_To_Moving_Map
                    // ^ make it int, set to 10 or so. will need to redo some of the code in the main update active cube function
                }
                
                flood_fill_sources_to_remove.insert(source_world_position);
            }
        }
    }

    // Safely Remove Source To Remove
    for (Vector3I source_world_position : flood_fill_sources_to_remove) {
        if (world.world_state.CubePositionInWorld_To_FloodFillElement_Map.find(source_world_position) != world.world_state.CubePositionInWorld_To_FloodFillElement_Map.end()) {
            world.world_state.CubePositionInWorld_To_FloodFillElement_Map.erase(source_world_position);
        }
    }
}

// Add Flood Fill Cube 
void addFloodFillCube(World& world, Vector3I cube_world_position, int level) {
    // Source Must Be A Loaded Solid/Loose Cube, Otherwise There Is No Segment To Check  // Line added by Claude Code. (Entry 1)
    CubeState* p_source_cube_data_unique = p_cubeDataUnique_From_PositionInWorld(cube_world_position, world);  // Line added by Claude Code. (Entry 1)
    if (p_source_cube_data_unique == nullptr) return;  // Line added by Claude Code. (Entry 1)
    CubeGroup source_cube_group = cubeParameters_From_CubeId(p_source_cube_data_unique->cube_id).cube_group;  // Line added by Claude Code. (Entry 1)
    if (source_cube_group != CubeGroup::Solid && source_cube_group != CubeGroup::Loose) return;  // Line added by Claude Code. (Entry 1)

    FloodFillElementFrontier initial_frontier = { .element_world_position = cube_world_position, .element_level = level };
    std::queue<FloodFillElementFrontier> initial_queue = {};
    initial_queue.push(initial_frontier);
    FloodFillElement flood_fill_element = {
        .element_source_world_position = cube_world_position,
        .element_visited_world_position_setset = {cube_world_position},  // Line slightly edited by Claude Code. (Entry 1) (source is part of the segment)
        .element_frontier_queue = initial_queue,
        .element_level_start = level,
        /* .element_is_grounded = false, */  // Line removed by Claude Code. (Entry 46) (moved below .element_steps, its declaration order)
        .element_steps = level,
        .element_is_grounded = false,  // Line significantly edited by Claude Code. (Entry 46) (moved: GCC requires designators in declaration order)
    };

    auto [it, emplace_true] = world.world_state.CubePositionInWorld_To_FloodFillElement_Map.try_emplace(cube_world_position);
    if (emplace_true) it->second = flood_fill_element;
}

// Remove Flood Fill Cube
void removeFloodFillCube(World& world, Vector3I cube_world_position) {
    bool flag = true;
    if (world.world_state.CubePositionInWorld_To_FloodFillElement_Map.find(cube_world_position) == world.world_state.CubePositionInWorld_To_FloodFillElement_Map.end()) {
        flag = false; // not in the map
    }
    if (flag) world.world_state.CubePositionInWorld_To_FloodFillElement_Map.erase(cube_world_position);
}