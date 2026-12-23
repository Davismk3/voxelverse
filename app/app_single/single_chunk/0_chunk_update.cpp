#include "chunk_update.hpp"

#include <chrono>

namespace {

    std::array<ChunkId, 3000> determineActiveChunks(Player& player, World& world, ChunkId& anchor_chunk, GlobalScreenData& g_screen_data) {

        std::array<ChunkId, 3000> active_chunks;  // unfortunately 4188 must be fixed, and can't be a variable
        // use reserve() or array? might be easy to fix active chunks size

        int world_radius = world.world_parameters.mantle_radius_cubes + world.world_parameters.atmosphere_height_cubes;
        int min_chunk = floorDivision(-world_radius, CHUNK_SIZE);
        int max_chunk = floorDivision(world_radius - 1, CHUNK_SIZE);
        
        Vector3D player_position = worldPosition_From_LevelPosition(player.player_state.player_level_position, world);
        AxisDirection world_face = worldFace_From_PositionInWorld(Vector3I{int(player_position.x), int(player_position.y), int(player_position.z)});
        
        int x_truncation = 1;
        int y_truncation = 1;
        int z_truncation = 1;
        
        if (world_face == AxisDirection::xPos || world_face == AxisDirection::xNeg) x_truncation = 2;
        else if (world_face == AxisDirection::yPos || world_face == AxisDirection::yNeg) y_truncation = 2;
        else z_truncation = 2;

        int min_cx = std::max(min_chunk, anchor_chunk.value.x - g_screen_data.render_distance / x_truncation);
        int max_cx = std::min(max_chunk, anchor_chunk.value.x + g_screen_data.render_distance / x_truncation);
        int min_cy = std::max(min_chunk, anchor_chunk.value.y - g_screen_data.render_distance / y_truncation);
        int max_cy = std::min(max_chunk, anchor_chunk.value.y + g_screen_data.render_distance / y_truncation);
        int min_cz = std::max(min_chunk, anchor_chunk.value.z - g_screen_data.render_distance / z_truncation);
        int max_cz = std::min(max_chunk, anchor_chunk.value.z + g_screen_data.render_distance / z_truncation);

        int chunks_added = 0;
        for (int cx = min_cx; cx <= max_cx; ++cx) {
            for (int cy = min_cy; cy <= max_cy; ++cy) {
                for (int cz = min_cz; cz <= max_cz; ++cz) {
                    int dx = cx - anchor_chunk.value.x;
                    int dy = cy - anchor_chunk.value.y;
                    int dz = cz - anchor_chunk.value.z;

                    if (chunks_added > active_chunks.size() || dx * dx + dy * dy + dz * dz > g_screen_data.render_distance * g_screen_data.render_distance) continue;
                    
                    active_chunks[chunks_added] = ChunkId{cx, cy, cz};
                    chunks_added++;
                }
            }
        }

        // Sort Active Chunks By Distance (Approximately)
        std::sort(active_chunks.begin(), active_chunks.end(), [anchor_chunk](ChunkId a, ChunkId b) {
            int dist_a = abs(anchor_chunk.value.x - a.value.x) + abs(anchor_chunk.value.y - a.value.y) + abs(anchor_chunk.value.z - a.value.z);
            int dist_b = abs(anchor_chunk.value.x - b.value.x) + abs(anchor_chunk.value.y - b.value.y) + abs(anchor_chunk.value.z - b.value.z);
            return dist_a < dist_b;
        });

        return active_chunks;
    }

    void queueGeneration(ChunkId& chunk, World& world) {
        if (world.world_state.active_chunks_pending_generation_set.insert(chunk).second) {
            world.world_state.active_chunks_pending_generation_deque.push_back(chunk);
        }
    }

    void queueDecoration(ChunkId& chunk, World& world) {
        if (world.world_state.active_chunks_pending_decoration_set.insert(chunk).second) {
            world.world_state.active_chunks_pending_decoration_deque.push_back(chunk);
        }
    }

    void queueLighting(ChunkId& chunk, World& world) {
        if (world.world_state.active_chunks_pending_lighting_set.insert(chunk).second) {
            world.world_state.active_chunks_pending_lighting_deque.push_back(chunk);
        }
    }

    void queueMeshing(ChunkId& chunk, World& world) {
        if (world.world_state.active_chunks_pending_meshing_set.insert(chunk).second) {
            world.world_state.active_chunks_pending_meshing_deque.push_back(chunk);
        }
    }

    void generationCall(World& world, GlobalScreenData& g_screen_data) {
        int generation_builds = 0;
        using Clock = std::chrono::steady_clock;
        auto generation_deadline = Clock::now() + std::chrono::duration<double, std::milli>(TIME_BUDGET);
        auto& queue = world.world_state.active_chunks_pending_generation_deque;
        auto& set = world.world_state.active_chunks_pending_generation_set;
        auto& active = world.world_state.active_chunks;

        auto& chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map;

        while (!queue.empty() && generation_builds < COUNT_BUDGET && Clock::now() < generation_deadline) {
            ChunkId chunk = queue.front();
            queue.pop_front();
            set.erase(chunk);

            // Skip Generated or Non-Active Chunks
            if (std::find(active.begin(), active.end(), chunk) == active.end() ||
                chunk_all_cube_data_unique.find(chunk) != chunk_all_cube_data_unique.end()) {
                continue;
            }

            // Generate Chunk
            ChunkCoordinateAxes chunk_coord_axes = chunkWorldCoordsArray(chunk, world);  // Note These Are In The Center Coordinate System!
            GeneratedChunk generated = generateChunk(chunk, world, chunk_coord_axes, g_screen_data);
            world.world_state.ChunkId_To_ChunkAllCubeStates_Map.emplace(chunk, std::move(generated.cubes));
            if (generated.structures.structure_count > 0) {
                world.world_state.ChunkId_To_ChunkStructurePositionData_Map.emplace(chunk, std::move(generated.structures));
            }

            ++generation_builds;

            // Immediately Re-Mesh The Newly Generated Chunk's FACE Neighbors 
            for (Vector3I neighbor_face : NEIGHBORS_FACE) {
                ChunkId neighbor_chunk = {Vector3I{chunk.value.x + neighbor_face.x, chunk.value.y + neighbor_face.y, chunk.value.z + neighbor_face.z}};
                /*if (world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(neighbor_chunk) != world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {
                    queueMeshing(neighbor_chunk, world);
                }*/
                queueMeshing(neighbor_chunk, world);
            }
            // Immediately Decorate Newly Generated Chunks Here, will need to relight here (again?)
        }
    }

    void decorationCall(World& world) {
        int decoration_builds = 0;
        using Clock = std::chrono::steady_clock;
        auto decoration_deadline = Clock::now() + std::chrono::duration<double, std::milli>(TIME_BUDGET);
        auto& queue = world.world_state.active_chunks_pending_decoration_deque;
        auto& set = world.world_state.active_chunks_pending_decoration_set;
        auto& active = world.world_state.active_chunks;
        auto& lit = world.world_state.chunk_natural_lit;
        
        auto& chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map;
        
        while (!queue.empty() && decoration_builds < COUNT_BUDGET && Clock::now() < decoration_deadline) {
            ChunkId chunk = queue.front();
            queue.pop_front();
            set.erase(chunk);

            // Skip Non-Active Chunks and Non-Generated Chunks
            if (
                std::find(active.begin(), active.end(), chunk) == active.end() ||
                chunk_all_cube_data_unique.find(chunk) == chunk_all_cube_data_unique.end()
            ) {
                continue;
            }

            // Skip Chunks With Any Ungenerated Neighbors
            bool all_neighbors_generated = true;
            for (Vector3I neighbor_offset : NEIGHBORS_ALL) {
                ChunkId neighbor_chunk = {chunk.value + neighbor_offset};
                if (
                    chunk_all_cube_data_unique.find(neighbor_chunk) == chunk_all_cube_data_unique.end() &&
                    chunkIsInWorld(chunk, world)
                ) {
                    all_neighbors_generated = false;
                    break;
                }
            }
            if (!all_neighbors_generated) continue;

            // Perform The Decoration
            decorateChunk(world, chunk);

            world.world_state.ChunkId_To_ChunkStructurePositionData_Map.erase(chunk);
            ++decoration_builds;
            world.world_state.decorated_chunks_set.insert(chunk);

            //queueNaturalLighting(chunk, world);
        }   
    }

    void lightingCall(World& world) {
        int lighting_builds = 0;
        using Clock = std::chrono::steady_clock;
        auto lighting_deadline = Clock::now() + std::chrono::duration<double, std::milli>(TIME_BUDGET);
        auto& queue = world.world_state.active_chunks_pending_lighting_deque;
        auto& set = world.world_state.active_chunks_pending_lighting_set;
        auto& active = world.world_state.active_chunks;
        auto& lit = world.world_state.chunk_natural_lit;

        while (!queue.empty() && lighting_builds < COUNT_BUDGET && Clock::now() < lighting_deadline) {
            ChunkId chunk = queue.front();
            queue.pop_front();
            set.erase(chunk);

            // Skip Non-Generated, Non-Active Chunks, Non-Decorated Chunks, or Already Lighting-Initialized Chunks, or Fully Air/Solid Chunks
            if (
                std::find(active.begin(), active.end(), chunk) == active.end() ||
                world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk) == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end() || 
                world.world_state.decorated_chunks_set.find(chunk) == world.world_state.decorated_chunks_set.end() ||
                world.world_state.chunk_natural_lit.find(chunk) != world.world_state.chunk_natural_lit.end() ||
                world.world_state.chunk_needs_meshing.find(chunk) == world.world_state.chunk_needs_meshing.end()
            ) {
                continue;
            }
            
            ChunkAllCubeStates& r_chunk_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);

            lightChunk(world, chunk, r_chunk_cube_data_unique);

            queueMeshing(chunk, world);
            for (Vector3I neighbor_offset : NEIGHBORS_FACE) {
                ChunkId neighbor_chunk = {chunk.value + neighbor_offset};
                queueMeshing(neighbor_chunk, world);
            }

            ++lighting_builds;

            world.world_state.chunk_natural_lit.insert(chunk);
        }
    }
    
    void meshingCall(World& world) {
        int meshing_builds = 0;
        using Clock = std::chrono::steady_clock;
        auto meshing_deadline = Clock::now() + std::chrono::duration<double, std::milli>(TIME_BUDGET);
        auto& queue = world.world_state.active_chunks_pending_meshing_deque;
        auto& set = world.world_state.active_chunks_pending_meshing_set;
        auto& active = world.world_state.active_chunks;
        auto& lit = world.world_state.chunk_natural_lit;
        
        auto& chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map;

        while (!queue.empty() && meshing_builds < COUNT_BUDGET && Clock::now() < meshing_deadline) {
            ChunkId chunk = queue.front();
            queue.pop_front();
            set.erase(chunk);

            // Skip Non-Generated, Non-Active Chunks, or Non-Decorated Chunks, or Fully Air/Solid Chunks
            if (
                std::find(active.begin(), active.end(), chunk) == active.end() ||
                chunk_all_cube_data_unique.find(chunk) == chunk_all_cube_data_unique.end() || 
                world.world_state.decorated_chunks_set.find(chunk) == world.world_state.decorated_chunks_set.end() || 
                world.world_state.chunk_natural_lit.find(chunk) == world.world_state.chunk_natural_lit.end() || 
                world.world_state.chunk_needs_meshing.find(chunk) == world.world_state.chunk_needs_meshing.end()
            ) {
                continue;
            }

            // world.world_state.chunk_natural_lit.erase(chunk);
            //world.world_state.decorated_chunks_set.erase(chunk);

            // Mesh Chunk
            meshChunk(chunk, world);

            ++meshing_builds;
        }
    }

    void queueChunkMeshNow(ChunkId& chunk, World& world) {
        auto& set = world.world_state.active_chunks_pending_meshing_set;
        auto& queue = world.world_state.active_chunks_pending_meshing_deque;
        auto& active_chunks = world.world_state.active_chunks;
        auto& chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map;

        set.erase(chunk);
        if (!queue.empty()) queue.erase(std::remove(queue.begin(), queue.end(), chunk), queue.end());
        if (std::find(active_chunks.begin(), active_chunks.end(), chunk) != active_chunks.end() && chunk_all_cube_data_unique.find(chunk) != chunk_all_cube_data_unique.end()) {
            queue.push_front(chunk);
            set.insert(chunk);
        }
    }
}

void unloadInactiveChunks(World& world) {
    auto& ChunksMeshes = world.world_state.ChunkId_To_Mesh_Map;
    auto& active_chunks = world.world_state.active_chunks;

    std::set<ChunkId> active_chunk_set(active_chunks.begin(), active_chunks.end());

    // Erase Meshes
    for (auto it = ChunksMeshes.begin(); it != ChunksMeshes.end(); ) {
        const ChunkId& chunk = it->first;

        if (active_chunk_set.find(chunk) == active_chunk_set.end()) {
            it = ChunksMeshes.erase(it);
        } else { 
            ++it; 
        }
    }
}

void updateActiveChunks(Player& r_player, World& r_world, GlobalScreenData& g_screen_data) {
    
    // Pull Data
    Vector3D player_world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);
    ChunkId anchor_chunk = chunkId_From_PositionInWorld(player_world_position);

    // Booleans
    bool active_chunk_center_changed = !r_world.world_state.current_anchor_chunk || anchor_chunk != r_world.world_state.current_anchor_chunk;

    // Active Chunks Changed
    if (active_chunk_center_changed) {
        r_world.world_state.current_anchor_chunk = anchor_chunk;
        r_world.world_state.active_chunks = determineActiveChunks(r_player, r_world, anchor_chunk, g_screen_data);
        r_world.world_state.active_chunks_pending_generation_set.clear();
        r_world.world_state.active_chunks_pending_generation_deque.clear();
        r_world.world_state.active_chunks_pending_lighting_set.clear();
        r_world.world_state.active_chunks_pending_lighting_deque.clear();
        r_world.world_state.active_chunks_pending_meshing_set.clear();
        r_world.world_state.active_chunks_pending_meshing_deque.clear();
    }

    // Unload Inactive Meshes
    unloadInactiveChunks(r_world);

    // Schedule Work 
    for (std::size_t i = 0; i < r_world.world_state.active_chunks.size(); ++i) {
        ChunkId chunk = r_world.world_state.active_chunks[i];
        bool needs_meshing = r_world.world_state.chunk_needs_meshing.count(chunk) != 0;

        // Active Chunk Isn't Generated
        if (r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk) == r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {

            // logic for skip over an all air column 
            AxisDirection world_face_approximate = worldFace_From_PositionInWorld(chunk.value * CHUNK_SIZE);  // won't work well at world edges, but that is fine.
            bool chunks_above_must_be_air = false;
            int chunks_above_n_buffer = 0;  // thought this needed to be nonzero to fix a bug; wasn't it

            auto chunksAboveMustBeAir = [&](auto& ChunkUV_To_ChunkN_Map, Vector2I chunk_uv, int chunk_n) {
                if (ChunkUV_To_ChunkN_Map.find(chunk_uv) != ChunkUV_To_ChunkN_Map.end() && abs(ChunkUV_To_ChunkN_Map.at(chunk_uv)) < abs(chunk_n) + chunks_above_n_buffer) {
                    chunks_above_must_be_air = true;
                }
            };

            switch (world_face_approximate) {
            case AxisDirection::xPos: chunksAboveMustBeAir(r_world.world_state.ChunkUV_To_ChunkN_Map_xPos, {chunk.value.y, chunk.value.z}, chunk.value.x); break;
            case AxisDirection::xNeg: chunksAboveMustBeAir(r_world.world_state.ChunkUV_To_ChunkN_Map_xNeg, {chunk.value.y, chunk.value.z}, chunk.value.x); break;
            case AxisDirection::yPos: chunksAboveMustBeAir(r_world.world_state.ChunkUV_To_ChunkN_Map_yPos, {chunk.value.x, chunk.value.z}, chunk.value.y); break;
            case AxisDirection::yNeg: chunksAboveMustBeAir(r_world.world_state.ChunkUV_To_ChunkN_Map_yNeg, {chunk.value.x, chunk.value.z}, chunk.value.y); break;
            case AxisDirection::zPos: chunksAboveMustBeAir(r_world.world_state.ChunkUV_To_ChunkN_Map_zPos, {chunk.value.x, chunk.value.y}, chunk.value.z); break;
            default: chunksAboveMustBeAir(r_world.world_state.ChunkUV_To_ChunkN_Map_zNeg, {chunk.value.x, chunk.value.y}, chunk.value.z); break;
            }

            if (chunks_above_must_be_air) {
                r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map[chunk] = ChunkAllCubeStates{}; // initialized as air already
                continue;
            }

            queueGeneration(chunk, r_world);
        }

        // Active Chunk Isn't Decorated
        if (r_world.world_state.decorated_chunks_set.find(chunk) == r_world.world_state.decorated_chunks_set.end()) {
            queueDecoration(chunk, r_world);
        }

        // Active Chunk Isn't Lit 
        if (needs_meshing && r_world.world_state.chunk_natural_lit.find(chunk) == r_world.world_state.chunk_natural_lit.end()) {
            queueLighting(chunk, r_world);
        }

        // Active Chunk Isn't Meshed 
        if (needs_meshing && r_world.world_state.ChunkId_To_Mesh_Map.find(chunk) == r_world.world_state.ChunkId_To_Mesh_Map.end()) {
            queueMeshing(chunk, r_world);
        }
    }

    // Fast Queue Dirty Chunks
    std::set<ChunkId> dirty_chunks;
    dirty_chunks.swap(r_world.world_state.dirty_geometry_chunks);
    for (auto& it : dirty_chunks) {
        ChunkId dirty_chunk = it;
        queueChunkMeshNow(dirty_chunk, r_world);
    }

    // Execute Work 
    generationCall(r_world, g_screen_data);
    decorationCall(r_world);
    lightingCall(r_world);
    meshingCall(r_world);
}

void updateCubeInChunk(World& world, Vector3I cube_world_position, CubeState& r_new_cube_state, bool player_interaction) {
    
    // Pull Data
    if (!worldPositionIsInWorld(cube_world_position, world)) return;
    ChunkId                     chunk_id = chunkId_From_PositionInWorld(cube_world_position);
    if (world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk_id) == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) return;
    Vector3I                    cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
    AxisDirection               world_face = worldFace_From_PositionInWorld(cube_world_position);
    // -
    ChunkAllCubeStates&         r_chunk_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.try_emplace(chunkId_From_PositionInWorld(cube_world_position)).first->second;
    CubeState&                  r_cube_data_unique = r_chunk_cube_data_unique.at(cube_chunk_position);
    const CubeParameters&       new_cube_data_shared = cubeParameters_From_CubeId(r_new_cube_state.cube_id);
    // -
    const ChunkAllCubeStates&   old_chunk_cube_data_unique = r_chunk_cube_data_unique;
    CubeState                   old_cube_data_unique = old_chunk_cube_data_unique.at(cube_chunk_position);
    const CubeParameters&       old_cube_data_shared = cubeParameters_From_CubeId(old_cube_data_unique.cube_id);
    
    // Update Cube State
    r_chunk_cube_data_unique.at(cube_chunk_position) = r_new_cube_state;

    // Update Cube Lighting 
    updateCubeLight(world, cube_world_position, new_cube_data_shared, r_cube_data_unique, old_cube_data_unique, world_face);

    // Add To Active Cubes
    addActiveCube(world, cube_world_position);
    for (Vector3I neighbor_offset : NEIGHBORS_ALL) addActiveCube(world, {cube_world_position + neighbor_offset});
    // -
    bool old_cube_is_structural = old_cube_data_shared.cube_group != CubeGroup::Gas && old_cube_data_shared.cube_group != CubeGroup::Fluid;
    bool new_cube_is_structural = new_cube_data_shared.cube_group != CubeGroup::Gas && new_cube_data_shared.cube_group != CubeGroup::Fluid;
    if (old_cube_is_structural && !new_cube_is_structural) {
        for (const Vector3I& neighbor_offset : NEIGHBORS_FACE) {
            addFloodFillCube(world, {cube_world_position + neighbor_offset}, player_interaction ? 4000 : 500);
        }
    }

    // Add To Dirty Mesh
    std::vector<ChunkId> manipulated_chunks = touchingNeighborChunkIds_From_CubeWorldPosition(cube_world_position);
    for (int i = 0; i < manipulated_chunks.size(); ++i) world.world_state.dirty_geometry_chunks.insert(manipulated_chunks[i]);

    // Chunk Is Edited
    world.world_state.edited_chunks_set.insert(chunk_id);
    world.world_state.chunk_needs_meshing.insert(chunk_id);
}
