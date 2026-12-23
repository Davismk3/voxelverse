#include "world_lighting.hpp"

#include <chrono>
#include <algorithm>  // Line added by Claude Code. (Entry 40) (std::clamp)
#include <cmath>  // Line added by Claude Code. (Entry 40) (std::remainder, std::lround)

namespace HelperFunctions {
    
    // Return Type For pullData()
    struct DataArtificial {
        CubeState& r_neighbor_cube_data_unique;
        const CubeParameters& neighbor_cube_data_shared;
        TemporaryLightStore& r_neighbor_temporary_light_store;
        ChunkId neighbor_chunk;
    };

    struct DataNatural {
        CubeState& r_neighbor_cube_data_unique;
        const CubeParameters& neighbor_cube_data_shared;
        ChunkId neighbor_chunk;
    };

    // Pull Temporary Light Data, Or Fill It If It Doesn't Exist
    TemporaryLightStore& pullFromTemporaryStore(World& world, Vector3I cube_world_position, CubeState& r_cube_data_unique) {
        auto& r_tempory_light_store = world.world_state.CubePositionInWorld_To_TemporaryArtificialLightStore_Map;
        auto [it, emplace_true] = r_tempory_light_store.try_emplace(cube_world_position);
        if (emplace_true) {
            TemporaryLightStore& temporary = it->second;
            temporary.temporary_red_level = getArtificialLight_Red(r_cube_data_unique);
            temporary.temporary_green_level = getArtificialLight_Green(r_cube_data_unique);
            temporary.temporary_blue_level = getArtificialLight_Blue(r_cube_data_unique);
            temporary.temporary_black_level = getArtificialLight_Black(r_cube_data_unique);
            temporary.temporary_is_a_ray = getRay(r_cube_data_unique);
        }
        return it->second;
    }

    // Cube's Chunk Is Loaded
    bool cubeChunkLoaded(Vector3I cube_world_position, World& world) {
        return world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunkId_From_PositionInWorld(cube_world_position)) != world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end();
    }

    // Pull Data
    DataArtificial pullDataForArtificial(Vector3I neighbor_cube_world_position, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkId chunk, World& world) {
        ChunkId                 neighbor_chunk = chunkId_From_PositionInWorld(neighbor_cube_world_position);  // note neighbor_chunk = chunk in most cases
        Vector3I                neighbor_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(neighbor_cube_world_position);
        ChunkAllCubeStates* p_neighbor_chunk_all_cube_data_unique = &r_chunk_all_cube_data_unique;

        // Neighbor Cube In Different Chunk
        if (neighbor_chunk != chunk) {
            auto chunk_it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(neighbor_chunk);

            // Redirect Pointer
            if (chunk_it != world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {
                p_neighbor_chunk_all_cube_data_unique = &chunk_it->second;
            }
        }

        CubeState& r_neighbor_cube_data_unique = p_neighbor_chunk_all_cube_data_unique->at(neighbor_cube_chunk_position);
        const CubeParameters&  neighbor_cube_data_shared = cubeParameters_From_CubeId(r_neighbor_cube_data_unique.cube_id);
        TemporaryLightStore& r_neighbor_temporary_light_store = HelperFunctions::pullFromTemporaryStore(world, neighbor_cube_world_position, r_neighbor_cube_data_unique);

        return {
            r_neighbor_cube_data_unique,
            neighbor_cube_data_shared,
            r_neighbor_temporary_light_store,
            neighbor_chunk,
        };
    }

    // Pull Data
    DataNatural pullDataForNatural(Vector3I neighbor_cube_world_position, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkId chunk, World& world) {
        ChunkId                 neighbor_chunk = chunkId_From_PositionInWorld(neighbor_cube_world_position);  // note neighbor_chunk = chunk in most cases
        Vector3I                neighbor_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(neighbor_cube_world_position);
        ChunkAllCubeStates* p_neighbor_chunk_all_cube_data_unique = &r_chunk_all_cube_data_unique;

        // Neighbor Cube In Different Chunk
        if (neighbor_chunk != chunk) {
            auto chunk_it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(neighbor_chunk);
                                
            // Redirect Pointer
            if (chunk_it != world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {
                p_neighbor_chunk_all_cube_data_unique = &chunk_it->second;
            }
        }

        CubeState& r_neighbor_cube_data_unique = p_neighbor_chunk_all_cube_data_unique->at(neighbor_cube_chunk_position);
        const CubeParameters&  neighbor_cube_data_shared = cubeParameters_From_CubeId(r_neighbor_cube_data_unique.cube_id);

        return {
            r_neighbor_cube_data_unique,
            neighbor_cube_data_shared,
            neighbor_chunk,
        };
    }
}

namespace SpotLightHandling {
    void handleLightSpotLight(World& world, CubeParameters cube_data_shared, Vector3I& cube_world_position, CubeState& r_cube_data_unique) {
        // right now, illuminate in the +x direction
        // iterate over the length of the spotlight

        // Iterate Over Spotlight Range
        for (int distance = 1; distance < cube_data_shared.spotlight_range; distance++) {
            bool hit_wall = false;

            // Pull Data
            AxisDirection cube_direction = getDirection(r_cube_data_unique);
            Vector3I cube_direction_vector;

            switch (cube_direction) {
            case AxisDirection::xPos:
                cube_direction_vector = {1, 0, 0};
                break;
            case AxisDirection::xNeg:
                cube_direction_vector = {-1, 0, 0};
                break;
            case AxisDirection::yPos:
                cube_direction_vector = {0, 1, 0};
                break;
            case AxisDirection::yNeg:
                cube_direction_vector = {0, -1, 0};
                break;
            case AxisDirection::zPos:
                cube_direction_vector = {0, 0, 1};
                break;
            case AxisDirection::zNeg:
                cube_direction_vector = {0, 0, -1};
                break;
            default: break;
            }

            Vector3I direction = {cube_direction_vector * distance};
            Vector3I ray_world_position = {cube_world_position + direction};  // ray iteration position 
            Vector3I ahead_world_position = {ray_world_position + cube_direction_vector};  // +1 directly ahead of the ray iteration position

            // Spotlight Is Blocked Early Exit
            if (distance == 1 && !cubeParameters_From_CubeId(cubeId_From_PositionInWorld(ray_world_position, world)).is_translucent) return;

            // Ahead Cube Not In World Early Exit
            if (!worldPositionIsInWorld(ray_world_position, world) || !HelperFunctions::cubeChunkLoaded(ray_world_position, world)) {
                return;
            }
            if (!worldPositionIsInWorld(ahead_world_position, world) || !HelperFunctions::cubeChunkLoaded(ahead_world_position, world)) {
                return;
            }
            // Spotlight Ray Has Hit A Wall
            if (!cubeParameters_From_CubeId(cubeId_From_PositionInWorld(ahead_world_position, world)).is_translucent) hit_wall = true;;

            // Append Spotlight Ray Values
            LightQueueElement spot_light_queue_element = {
                .element_cube_world_position = ray_world_position, 
                .element_red_level = cube_data_shared.emission_red_level,
                .element_green_level = cube_data_shared.emission_green_level,
                .element_blue_level = cube_data_shared.emission_blue_level,
                .element_black_level = cube_data_shared.emission_black_level,
                .element_is_a_ray = true
            };

            auto spotLightBeam = [](std::uint8_t emission_color_level, int distance, const CubeParameters& cube_data_shared) -> std::uint8_t {
                if (emission_color_level == 0) return 0;
                return static_cast<std::uint8_t>(std::min(int(MAX_LIGHTING_LEVEL), std::max(3, static_cast<int>(3 + emission_color_level * distance / cube_data_shared.spotlight_range))));
            };

            // Spotlight Ray Light Level Increases W/ Distance
            spot_light_queue_element.element_red_level = spotLightBeam(cube_data_shared.emission_red_level, distance, cube_data_shared);
            spot_light_queue_element.element_green_level = spotLightBeam(cube_data_shared.emission_green_level, distance, cube_data_shared);
            spot_light_queue_element.element_blue_level = spotLightBeam(cube_data_shared.emission_blue_level, distance, cube_data_shared);
            spot_light_queue_element.element_black_level = spotLightBeam(cube_data_shared.emission_black_level, distance, cube_data_shared);

            // If Hit Wall, Spotlight Ray Light Level Replaced By Max Level
            if (hit_wall) {
                spot_light_queue_element.element_red_level = cube_data_shared.emission_red_level;
                spot_light_queue_element.element_green_level = cube_data_shared.emission_green_level;
                spot_light_queue_element.element_blue_level = cube_data_shared.emission_blue_level;
                spot_light_queue_element.element_black_level = cube_data_shared.emission_black_level;
            }

            // Add Spotlight Ray To Pending Lighting Queue
            world.world_state.pending_artificial_lighting.push(spot_light_queue_element);

            // If Hit Wall, Early Exit, Do Not Continue
            if (hit_wall) return;
        }
    }

    void handleDarkSpotlight(World& world, CubeParameters cube_data_shared, Vector3I& cube_world_position, AxisDirection cube_direction) {
        for (int distance = 1; distance < cube_data_shared.spotlight_range + 1; distance++) {

            // Pull Data
            Vector3I cube_direction_vector;

            switch (cube_direction) {
            case AxisDirection::xPos:
                cube_direction_vector = {1, 0, 0};
                break;
            case AxisDirection::xNeg:
                cube_direction_vector = {-1, 0, 0};
                break;
            case AxisDirection::yPos:
                cube_direction_vector = {0, 1, 0};
                break;
            case AxisDirection::yNeg:
                cube_direction_vector = {0, -1, 0};
                break;
            case AxisDirection::zPos:
                cube_direction_vector = {0, 0, 1};
                break;
            case AxisDirection::zNeg:
                cube_direction_vector = {0, 0, -1};
                break;
            default: break;
            }

            Vector3I direction = {cube_direction_vector * distance};
            Vector3I ray_world_position = {cube_world_position + direction};  // adds the cube infront of the spotlight, and only this one. the rest of the beam is handled in the updateArtificialDarkQueue

            // Ahead Cube Not In World Early Exit
            if (!worldPositionIsInWorld(ray_world_position, world) || !HelperFunctions::cubeChunkLoaded(ray_world_position, world)) {
                return;
            }

            DarkQueueElement spot_dark_queue_element;
            spot_dark_queue_element.element_cube_world_position = ray_world_position;
            
            spot_dark_queue_element.element_red_level = static_cast<std::uint8_t>(std::max(1, static_cast<int>(cube_data_shared.emission_red_level)));
            spot_dark_queue_element.element_green_level = static_cast<std::uint8_t>(std::max(1, static_cast<int>(cube_data_shared.emission_green_level)));
            spot_dark_queue_element.element_blue_level = static_cast<std::uint8_t>(std::max(1, static_cast<int>(cube_data_shared.emission_blue_level)));
            spot_dark_queue_element.element_black_level = static_cast<std::uint8_t>(std::max(1, static_cast<int>(cube_data_shared.emission_black_level)));

            world.world_state.pending_artificial_darkening.push(spot_dark_queue_element);
        }
    }
}

namespace Artificial {

    template <typename T>
    void updateArtificialLightQueue(World& world, T& deadline) {
        using Clock = std::chrono::steady_clock;

        while (!world.world_state.pending_artificial_lighting.empty() && Clock::now() < deadline) {
            LightQueueElement artificial_light_queue_element = world.world_state.pending_artificial_lighting.front();
            world.world_state.pending_artificial_lighting.pop();

            // Pull Data
            Vector3I     cube_world_position = artificial_light_queue_element.element_cube_world_position;
            ChunkId                 chunk = chunkId_From_PositionInWorld(cube_world_position);
            if                      (!HelperFunctions::cubeChunkLoaded(cube_world_position, world)) continue;
            Vector3I     cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
            // -
            ChunkAllCubeStates& r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);
            //std::cout << "issue is here, 4 \n";
            CubeState&         r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
            const CubeParameters&   cube_data_shared = cubeParameters_From_CubeId(r_cube_data_unique.cube_id);
            // -
            TemporaryLightStore& r_tempory_light_store = HelperFunctions::pullFromTemporaryStore(world, cube_world_position, r_cube_data_unique);

            // Spotlight Separate Handling
            if (cubeIsSpotlight(cube_data_shared)) {
                SpotLightHandling::handleLightSpotLight(world, cube_data_shared, cube_world_position, r_cube_data_unique);
                continue;
            }

            // Spotlight Ray Handling
            if (artificial_light_queue_element.element_is_a_ray) r_tempory_light_store.temporary_is_a_ray = true;

            // Next Light Levels
            if (
                artificial_light_queue_element.element_red_level == 0 && 
                artificial_light_queue_element.element_green_level == 0 &&
                artificial_light_queue_element.element_blue_level == 0 &&
                artificial_light_queue_element.element_black_level == 0
            ) {
                continue;
            }

            std::uint8_t next_red_level = 0;
            std::uint8_t next_green_level = 0;
            std::uint8_t next_blue_level = 0;
            std::uint8_t next_black_level = 0;

            if (artificial_light_queue_element.element_red_level != 0) next_red_level = artificial_light_queue_element.element_red_level - 1; 
            if (artificial_light_queue_element.element_green_level != 0) next_green_level = artificial_light_queue_element.element_green_level - 1; 
            if (artificial_light_queue_element.element_blue_level != 0) next_blue_level = artificial_light_queue_element.element_blue_level - 1; 
            if (artificial_light_queue_element.element_black_level != 0) next_black_level = artificial_light_queue_element.element_black_level - 1; 

            // No Propagation Needed Early Exit
            if (
                next_red_level == 0 && 
                next_green_level == 0 &&
                next_blue_level == 0 &&
                next_black_level == 0
            ) {
                continue;
            }

            // Iterate Face Neighbors
            for (const Vector3I& direction : NEIGHBORS_FACE) {
                Vector3I neighbor_cube_world_position = {cube_world_position + direction};

                // Neighbor Not In World Early Exit 
                if (!worldPositionIsInWorld(neighbor_cube_world_position, world) || !HelperFunctions::cubeChunkLoaded(neighbor_cube_world_position, world)) continue;

                // Pull Data
                HelperFunctions::DataArtificial   pulled_data = HelperFunctions::pullDataForArtificial(neighbor_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                CubeState&         r_neighbor_cube_data_unique = pulled_data.r_neighbor_cube_data_unique;
                const CubeParameters&   neighbor_cube_data_shared = pulled_data.neighbor_cube_data_shared;
                TemporaryLightStore&    r_neighbor_temporary_light_store = pulled_data.r_neighbor_temporary_light_store;
                ChunkId                 neighbor_chunk = pulled_data.neighbor_chunk;
                
                // Light To Propagate Usually Differs From Neighbor's Current Light
                // the purpose of this is to avoid propagating mixed color, and instead propagate the original color
                LightQueueElement light_to_propagate = {
                    .element_cube_world_position = neighbor_cube_world_position,
                    .element_red_level = next_red_level,
                    .element_green_level = next_green_level,
                    .element_blue_level = next_blue_level,
                    .element_black_level = next_black_level,
                };

                // Opaque Cube Early Exit
                if (!neighbor_cube_data_shared.is_translucent && !neighbor_cube_data_shared.is_alpha) continue;

                // Light Combination
                bool improves_light = 
                next_red_level > r_neighbor_temporary_light_store.temporary_red_level || 
                next_green_level > r_neighbor_temporary_light_store.temporary_green_level || 
                next_blue_level > r_neighbor_temporary_light_store.temporary_blue_level || 
                next_black_level > r_neighbor_temporary_light_store.temporary_black_level;
                if (!improves_light) continue;
                // - 
                //if (artificial_light_queue_element.element_is_a_ray) r_tempory_light_store.temporary_is_a_ray = true;
                r_neighbor_temporary_light_store.temporary_red_level = static_cast<std::uint8_t>(std::max({static_cast<int>(light_to_propagate.element_red_level), static_cast<int>(r_neighbor_temporary_light_store.temporary_red_level), static_cast<int>(0)}));
                r_neighbor_temporary_light_store.temporary_green_level = static_cast<std::uint8_t>(std::max({static_cast<int>(light_to_propagate.element_green_level), static_cast<int>(r_neighbor_temporary_light_store.temporary_green_level), static_cast<int>(0)}));
                r_neighbor_temporary_light_store.temporary_blue_level = static_cast<std::uint8_t>(std::max({static_cast<int>(light_to_propagate.element_blue_level), static_cast<int>(r_neighbor_temporary_light_store.temporary_blue_level), static_cast<int>(0)}));
                r_neighbor_temporary_light_store.temporary_black_level = static_cast<std::uint8_t>(std::max({static_cast<int>(light_to_propagate.element_black_level), static_cast<int>(r_neighbor_temporary_light_store.temporary_black_level), static_cast<int>(0)}));

                // Add Neighbors To Pending Lighting Queue For Same Processing
                world.world_state.pending_artificial_lighting.push(light_to_propagate);

                // Neighbor Chunk Is Dirty
                if (neighbor_chunk != chunk) world.world_state.dirty_lighting_chunks.insert(neighbor_chunk);
            }

            // Current Chunk Is Dirty
            world.world_state.dirty_lighting_chunks.insert(chunk);
        }
    }

    template <typename T>
    void updateArtificalDarkQueue(World& world, T& deadline) {
        using Clock = std::chrono::steady_clock;

        while (!world.world_state.pending_artificial_darkening.empty() && Clock::now() < deadline) {
            DarkQueueElement artificial_dark_queue_element = world.world_state.pending_artificial_darkening.front();
            world.world_state.pending_artificial_darkening.pop();
            
            // Pull Data
            Vector3I     cube_world_position = artificial_dark_queue_element.element_cube_world_position;
            std::uint8_t            dark_level = static_cast<std::uint8_t>(std::max({
                                    static_cast<int>(artificial_dark_queue_element.element_red_level),
                                    static_cast<int>(artificial_dark_queue_element.element_green_level),
                                    static_cast<int>(artificial_dark_queue_element.element_blue_level),
                                    static_cast<int>(artificial_dark_queue_element.element_black_level),
                                    }));
            ChunkId                 chunk = chunkId_From_PositionInWorld(cube_world_position);
            if                      (!HelperFunctions::cubeChunkLoaded(cube_world_position, world)) continue;
            Vector3I     cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
            // -
            ChunkAllCubeStates& r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);
            //std::cout << "issue is here, 5 \n";
            CubeState&         r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
            const CubeParameters&   new_cube_data_shared = cubeParameters_From_CubeId(r_cube_data_unique.cube_id);
            const CubeParameters&   old_cube_data_shared = cubeParameters_From_CubeId(artificial_dark_queue_element.element_cube_id);
            AxisDirection           old_cube_direction = artificial_dark_queue_element.element_cube_direction;
            // - 
            TemporaryLightStore&    r_temporary_light_store = HelperFunctions::pullFromTemporaryStore(world, cube_world_position, r_cube_data_unique);

            // Avoid Re-Processing
            auto it = world.world_state.processed_artificial_dark_levels.find(cube_world_position);
            if (it != world.world_state.processed_artificial_dark_levels.end() && it->second >= dark_level) continue;
            world.world_state.processed_artificial_dark_levels[cube_world_position] = dark_level;
            

            // Dirty Chunk
            world.world_state.dirty_lighting_chunks.insert(chunk);

            // Next Dark Level
            if (dark_level == 0) continue;
            std::uint8_t next_dark_level = dark_level - 1; 


            // CASE 1: If Spotlight Is Deleted From World, Handle Removing Its Light
            if (cubeIsSpotlight(old_cube_data_shared)) {
                SpotLightHandling::handleDarkSpotlight(world, old_cube_data_shared, cube_world_position, old_cube_direction);
            }

            // CASE 2: Found Spotlight Ray Special Case 
            if (r_temporary_light_store.temporary_is_a_ray) {
                r_temporary_light_store.temporary_is_a_ray = false;

                for (const Vector3I& direction : NEIGHBORS_FACE) {
                    Vector3I neighbor_cube_world_position = {cube_world_position + direction};
                    
                    // Neighbor Not In World Early Exit 
                    if (!worldPositionIsInWorld(neighbor_cube_world_position, world) || !HelperFunctions::cubeChunkLoaded(neighbor_cube_world_position, world)) continue;

                    // Pull Data
                    HelperFunctions::DataArtificial   pulled_data = HelperFunctions::pullDataForArtificial(neighbor_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                    CubeState&         r_neighbor_cube_data_unique = pulled_data.r_neighbor_cube_data_unique;
                    const CubeParameters&   neighbor_cube_data_shared = pulled_data.neighbor_cube_data_shared;
                    TemporaryLightStore&    r_neighbor_temporary_light_store = pulled_data.r_neighbor_temporary_light_store;

                    // Neighbor Is Not A Ray, So Continue To Next Neighbor
                    if (!r_neighbor_temporary_light_store.temporary_is_a_ray) continue;

                    // Add Neighbors To Pending Darkening Queue For Same Processing
                    DarkQueueElement dark_queue_element = {
                        .element_cube_world_position = neighbor_cube_world_position,
                        .element_red_level = MAX_LIGHTING_LEVEL,  // a ray should always have a light level of MAX_LIGHTING_LEVEL. for some reason, it sometimes isn't. so 'MAX_LIGHTING_LEVEL' is used manually here to resolve a bug, hence why CASE 2 isn't merged with Case 6
                        .element_green_level = MAX_LIGHTING_LEVEL,
                        .element_blue_level = MAX_LIGHTING_LEVEL,
                        .element_black_level = MAX_LIGHTING_LEVEL,
                        .element_cube_id = r_neighbor_cube_data_unique.cube_id,  // note that this is using the acutal id, and not values from the temporary storage, not sure if this will be an issue or is necessary
                    };
                    world.world_state.pending_artificial_darkening.push(dark_queue_element);  // must be max light level for some reason...
                }
            }

            // CASE 3: If Cube Placed In World Is Glowing, Don't Forget To Light It
            if (cubeEmitsLight(new_cube_data_shared)) {

                // is this even needed?
                r_temporary_light_store.temporary_red_level = new_cube_data_shared.emission_red_level;
                r_temporary_light_store.temporary_green_level = new_cube_data_shared.emission_green_level;
                r_temporary_light_store.temporary_blue_level = new_cube_data_shared.emission_blue_level;
                r_temporary_light_store.temporary_black_level = new_cube_data_shared.emission_black_level;

                LightQueueElement light_queue_element = {
                    .element_cube_world_position = cube_world_position,
                    .element_red_level = new_cube_data_shared.emission_red_level,
                    .element_green_level = new_cube_data_shared.emission_green_level,
                    .element_blue_level = new_cube_data_shared.emission_blue_level,
                    .element_black_level = new_cube_data_shared.emission_black_level,
                    .element_is_a_ray = getRay(r_cube_data_unique),
                };
                world.world_state.pending_artificial_lighting.push(light_queue_element);
            } 
            
            // CASE 4: If Cube Placed In World Isn't Glowing, Preliminarily Darken That Spot
            else {
                r_temporary_light_store.temporary_red_level = 0;
                r_temporary_light_store.temporary_green_level = 0;
                r_temporary_light_store.temporary_blue_level = 0;
                r_temporary_light_store.temporary_black_level = 0;  // there should be no non-zero minimum dark light level, lest fluorescent cubes always hold a slight blue-ish glow.
            }

            // CASE 5: Edge Of Darkness Domain Reached, Refill With Remaining Light
            if (next_dark_level <= 0) {
                for (const Vector3I& direction : NEIGHBORS_FACE) {
                    Vector3I neighbor_cube_world_position = {cube_world_position + direction};

                    // Neighbor Not In World Early Exit 
                    if (!worldPositionIsInWorld(neighbor_cube_world_position, world) || !HelperFunctions::cubeChunkLoaded(neighbor_cube_world_position, world)) continue;
                    
                    // Pull Data
                    HelperFunctions::DataArtificial   pulled_data = HelperFunctions::pullDataForArtificial(neighbor_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                    CubeState&         r_neighbor_cube_data_unique = pulled_data.r_neighbor_cube_data_unique;
                    const CubeParameters&   neighbor_cube_data_shared = pulled_data.neighbor_cube_data_shared;
                    TemporaryLightStore&    r_neighbor_temporary_light_store = pulled_data.r_neighbor_temporary_light_store;

                    // Add Remaining Neighbor Light To Lighting Queue
                    LightQueueElement artificial_light_queue_element = {
                        .element_cube_world_position = neighbor_cube_world_position,
                        .element_red_level = r_neighbor_temporary_light_store.temporary_red_level,
                        .element_green_level = r_neighbor_temporary_light_store.temporary_green_level,
                        .element_blue_level = r_neighbor_temporary_light_store.temporary_blue_level,
                        .element_black_level = r_neighbor_temporary_light_store.temporary_black_level,
                        .element_is_a_ray = r_neighbor_temporary_light_store.temporary_is_a_ray,
                    };
                    world.world_state.pending_artificial_lighting.push(artificial_light_queue_element);
                }

                // Continue To Next Pending Darkening Element
                continue;
            }

            // CASE 6: If Not At Edge Of Darkness Domain, Add Neighbors To Darkening Queue 
            for (const Vector3I& direction : NEIGHBORS_FACE) {
                Vector3I neighbor_cube_world_position = {cube_world_position + direction};
                
                // Neighbor Not In World Early Exit 
                if (!worldPositionIsInWorld(neighbor_cube_world_position, world) || !HelperFunctions::cubeChunkLoaded(neighbor_cube_world_position, world)) continue;
                
                // Pull Data
                HelperFunctions::DataArtificial   pulled_data = HelperFunctions::pullDataForArtificial(neighbor_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                CubeState&         r_neighbor_cube_data_unique = pulled_data.r_neighbor_cube_data_unique;
                const CubeParameters&   neighbor_cube_data_shared = pulled_data.neighbor_cube_data_shared;
                TemporaryLightStore&    r_neighbor_temporary_light_store = pulled_data.r_neighbor_temporary_light_store;
                
                // this bloc recommended by Claude Code 
                bool neighbor_has_light =
                    r_neighbor_temporary_light_store.temporary_red_level   > 0 ||
                    r_neighbor_temporary_light_store.temporary_green_level > 0 ||
                    r_neighbor_temporary_light_store.temporary_blue_level  > 0 ||
                    r_neighbor_temporary_light_store.temporary_black_level > 0;
                if (!neighbor_has_light) continue;

                // If Find A Glowing Cube, Add It To Lighting Queue Like The 'Edge Of Darkness Domain Reached' Case
                if (cubeEmitsLight(neighbor_cube_data_shared)) {
                    LightQueueElement artificial_light_queue_element = {
                        .element_cube_world_position = neighbor_cube_world_position,
                        .element_red_level = neighbor_cube_data_shared.emission_red_level,
                        .element_green_level = neighbor_cube_data_shared.emission_green_level,
                        .element_blue_level = neighbor_cube_data_shared.emission_blue_level,
                        .element_black_level = neighbor_cube_data_shared.emission_black_level,
                        .element_is_a_ray = r_neighbor_temporary_light_store.temporary_is_a_ray,  // incase the previous cube was a ray, keep it
                    };
                    world.world_state.pending_artificial_lighting.push(artificial_light_queue_element);
                    continue;
                }   

                // before pushing artificial_dark_queue_element
                auto processed_it = world.world_state.processed_artificial_dark_levels.find(neighbor_cube_world_position);
                if (processed_it != world.world_state.processed_artificial_dark_levels.end() && processed_it->second >= next_dark_level) continue;


                // Add Neighbors To Pending Darkening Queue For Same Processing
                DarkQueueElement artificial_dark_queue_element = {
                    .element_cube_world_position = neighbor_cube_world_position,
                    .element_red_level = next_dark_level,
                    .element_green_level = next_dark_level,
                    .element_blue_level = next_dark_level,
                    .element_black_level = next_dark_level,
                };
                world.world_state.pending_artificial_darkening.push(artificial_dark_queue_element);
            }
        }
    }
}

namespace NaturalLocal {

    template <typename T>
    void updateNaturalLightQueue(World& world, T& deadline) {
        using Clock = std::chrono::steady_clock;
        while (!world.world_state.pending_natural_lighting.empty() && Clock::now() < deadline) {
            NaturalLightQueueElement natural_light_queue_element = world.world_state.pending_natural_lighting.front();
            world.world_state.pending_natural_lighting.pop();

            // perform flood fill always. 
            // if the above cube is exposed, set the current exposure value to 1 and set the light to propagate for the below position to the current level
            
            // Pull Data
            Vector3I                cube_world_position = natural_light_queue_element.element_cube_world_position;
            ChunkId                 chunk = chunkId_From_PositionInWorld(cube_world_position);
            Vector3I                cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
            AxisDirection           source_world_face = natural_light_queue_element.source_world_face;
            bool                    add_exposure = natural_light_queue_element.add_exposure;
            if (!HelperFunctions::cubeChunkLoaded(cube_world_position, world)) continue;
            ChunkAllCubeStates&     r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);
            CubeState&              r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
            const CubeParameters&   cube_data_shared = cubeParameters_From_CubeId(r_cube_data_unique.cube_id);
            Vector3I                gravity_direction = gravityDirection_From_PositionInWorld(cube_world_position, world);
            Vector3I                below_cube_world_position = {cube_world_position + gravity_direction};
            
            // Set Cube Light Level
            std::uint8_t stored_level = getNaturalLight(r_cube_data_unique, source_world_face);
            std::uint8_t effective_level = add_exposure
                ? std::max(stored_level, natural_light_queue_element.light_level)   // creation element: cube level not set yet
                : stored_level;                                                     // everything else: current level wins
            if (!add_exposure && effective_level <= MINIMUM_LIGHT_LEVEL) continue;  // Darkened after this element was queued, so it's stale
            setNaturalLight(r_cube_data_unique, effective_level, source_world_face);

            // CASE 1: If Add Exposure, Update Current Exposure Value And Add To Queue
            bool column_continues = false;  // Line added by Claude Code. (Entry 3)
            if (add_exposure) {

                // Add 
                if (worldPositionIsInWorld(below_cube_world_position, world) && HelperFunctions::cubeChunkLoaded(below_cube_world_position, world)) {  // Line significantly edited by Claude Code. (Entry 25) (pullDataForNatural falls back to the current chunk, wrapping to its opposite side)

                    // Pull Data
                    HelperFunctions::DataNatural    below_pulled_data = HelperFunctions::pullDataForNatural(below_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                    CubeState&                 r_below_cube_data_unique = below_pulled_data.r_neighbor_cube_data_unique;
                    const CubeParameters&           below_cube_data_shared = below_pulled_data.neighbor_cube_data_shared;
                    ChunkId                         below_chunk = below_pulled_data.neighbor_chunk;

                    // Sharp Lighting Handling
                    AxisDirection world_face = worldFace_From_PositionInWorld(below_cube_world_position);
                    float altitude = std::abs(dotProduct(getVector3I_From_AxisDirection(world_face), below_cube_world_position)) - world.world_parameters.mantle_radius_cubes;
                    
                    bool still_add_exposure =
                    world.world_parameters.polar_lighting == PolarLightingParameter::Sharp && 
                    (world_face == AxisDirection::yPos || world_face == AxisDirection::yNeg) && 
                    altitude < (world.world_parameters.land_height_cubes + 20) * world.world_parameters.polar_lighting_altitude_fraction
                    ? false : true;

                    setExposure(r_cube_data_unique, still_add_exposure);

                    // Light To Propagate
                    NaturalLightQueueElement light_to_propagate = {
                        .element_cube_world_position = below_cube_world_position,
                        .source_world_face = source_world_face,
                        .light_level = effective_level,
                        .add_exposure = still_add_exposure,
                    };

                    // Opaque Cube Early Exit
                    if (still_add_exposure && below_cube_data_shared.is_translucent && below_cube_data_shared.cube_group != CubeGroup::Fluid) {  // Line significantly edited by Claude Code. (Entry 3) (exposure columns stop at fluids, matching generation)
                        column_continues = true;  // Line added by Claude Code. (Entry 3)

                        if (getSlope(r_below_cube_data_unique)) continue;

                        setNaturalLight(r_below_cube_data_unique, effective_level, source_world_face);

                        // Add Neighbors To Pending Lighting Queue For Same Processing
                        world.world_state.pending_natural_lighting.push(light_to_propagate);

                        // Neighbor Chunk Is Dirty
                        if (below_chunk != chunk) world.world_state.dirty_lighting_chunks.insert(below_chunk);
                    }
                }
            }

            // Next Light Levels
            if (effective_level == MINIMUM_LIGHT_LEVEL) continue;
            std::uint8_t next_light_level = MINIMUM_LIGHT_LEVEL;
            if (effective_level > MINIMUM_LIGHT_LEVEL) next_light_level = effective_level - 1;

            // No Propagation Needed Early Exit
            if (next_light_level == MINIMUM_LIGHT_LEVEL) continue;

            // Iterate Face Neighbors
            for (const Vector3I& direction : NEIGHBORS_FACE) {
                Vector3I neighbor_cube_world_position = {cube_world_position + direction};

                if (column_continues && neighbor_cube_world_position == below_cube_world_position) continue; // handled this previosuly  // Line significantly edited by Claude Code. (Entry 3) (a fluid below still gets regular fading light)

                // Neighbor Not In World Early Exit
                if (!worldPositionIsInWorld(neighbor_cube_world_position, world) || !HelperFunctions::cubeChunkLoaded(neighbor_cube_world_position, world)) continue;  // Line significantly edited by Claude Code. (Entry 25) (same check the artificial queues use)

                // Pull Data
                HelperFunctions::DataNatural    pulled_data = HelperFunctions::pullDataForNatural(neighbor_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                CubeState&                 r_neighbor_cube_data_unique = pulled_data.r_neighbor_cube_data_unique;
                const CubeParameters&           neighbor_cube_data_shared = pulled_data.neighbor_cube_data_shared;
                ChunkId                         neighbor_chunk = pulled_data.neighbor_chunk;

                // Light To Propagate
                NaturalLightQueueElement light_to_propagate = {
                    .element_cube_world_position = neighbor_cube_world_position,
                    .source_world_face = source_world_face,
                    .light_level = next_light_level,
                    .add_exposure = false,
                };

                // Opaque Cube Early Exit
                if (!neighbor_cube_data_shared.is_translucent && !neighbor_cube_data_shared.is_alpha && !getSlope(r_neighbor_cube_data_unique)) continue;

                // Light Doesn't Improve Early Exit
                bool improves_light = next_light_level > getNaturalLight(r_neighbor_cube_data_unique, source_world_face);
                if (!improves_light) continue;

                setNaturalLight(r_neighbor_cube_data_unique, next_light_level, source_world_face);

                // Add Neighbors To Pending Lighting Queue For Same Processing
                world.world_state.pending_natural_lighting.push(light_to_propagate);

                // Neighbor Chunk Is Dirty
                if (neighbor_chunk != chunk) world.world_state.dirty_lighting_chunks.insert(neighbor_chunk);
            }
            
            // Current Chunk Is Dirty
            world.world_state.dirty_lighting_chunks.insert(chunk);
        }
    }

    template <typename T>
    void updateNaturalDarkQueue(World& world, T& deadline) {
        using Clock = std::chrono::steady_clock;

        // Activate Darkening So 'updateLightQueue()' Doesn't Update
        if (!world.world_state.natural_darkening_active && !world.world_state.pending_natural_darkening.empty()) {
            world.world_state.processed_natural_dark_levels.clear();
            world.world_state.natural_darkening_active = true;
        }

        while (!world.world_state.pending_natural_darkening.empty() && Clock::now() < deadline) {
            NaturalDarkQueueElement dark_queue_element = world.world_state.pending_natural_darkening.front();
            world.world_state.pending_natural_darkening.pop();

            // Pull Data
            Vector3I cube_world_position = dark_queue_element.element_cube_world_position;
            AxisDirection source_world_face = dark_queue_element.source_world_face;
            std::uint8_t dark_level = dark_queue_element.dark_level;
            bool remove_exposure = dark_queue_element.remove_exposure;
            // - 
            ChunkId                 chunk = chunkId_From_PositionInWorld(cube_world_position);
            Vector3I     cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
            if                      (!HelperFunctions::cubeChunkLoaded(cube_world_position, world)) continue;
            ChunkAllCubeStates& r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);
            //std::cout << "issue is here, 7 \n";
            CubeState&         r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
            const CubeParameters&   cube_data_shared = cubeParameters_From_CubeId(r_cube_data_unique.cube_id);
            // - 
            Vector3I gravity_direction = gravityDirection_From_PositionInWorld(cube_world_position, world);
            Vector3I below_cube_world_position = {cube_world_position + gravity_direction};

            // Avoid Re-Processing
            auto it = world.world_state.processed_natural_dark_levels.find(cube_world_position);
            if (it != world.world_state.processed_natural_dark_levels.end() && it->second >= dark_level) continue;
            world.world_state.processed_natural_dark_levels[cube_world_position] = dark_level;
            
            // Set Cube Light Level
            setNaturalLight(r_cube_data_unique, MINIMUM_LIGHT_LEVEL, source_world_face);

            if (remove_exposure) {
                setExposure(r_cube_data_unique, false);

                // remove 
                if (worldPositionIsInWorld(below_cube_world_position, world) && HelperFunctions::cubeChunkLoaded(below_cube_world_position, world)) {  // Line significantly edited by Claude Code. (Entry 25) (pullDataForNatural falls back to the current chunk, wrapping to its opposite side)

                    // Pull Data
                    HelperFunctions::DataNatural    below_pulled_data = HelperFunctions::pullDataForNatural(below_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                    CubeState&                 r_below_cube_data_unique = below_pulled_data.r_neighbor_cube_data_unique;
                    const CubeParameters&           below_cube_data_shared = below_pulled_data.neighbor_cube_data_shared;
                    ChunkId                         below_chunk = below_pulled_data.neighbor_chunk;

                    // Light To Propagate
                    NaturalDarkQueueElement dark_to_propagate = {
                        .element_cube_world_position = below_cube_world_position,
                        .source_world_face = source_world_face,
                        .dark_level = dark_level,
                        .remove_exposure = true,
                    };

                    // Opaque Cube Early Exit
                    if (below_cube_data_shared.is_translucent || below_cube_data_shared.is_alpha) {

                        if (getSlope(r_below_cube_data_unique)) continue;
                        
                        // Add Neighbors To Pending Lighting Queue For Same Processing
                        world.world_state.pending_natural_darkening.push(dark_to_propagate);

                        // Neighbor Chunk Is Dirty
                        if (below_chunk != chunk) world.world_state.dirty_lighting_chunks.insert(below_chunk);
                    }
                }
            }

            // Dirty Chunk
            world.world_state.dirty_lighting_chunks.insert(chunk);

            // STEP 3: If Not At Edge Of Darkness Domain, Add Neighbors To Darkening Queue
            for (const Vector3I& direction : NEIGHBORS_FACE) {
                Vector3I neighbor_cube_world_position = {cube_world_position + direction};

                if (remove_exposure && neighbor_cube_world_position == below_cube_world_position) continue; // handled this previosuly

                // Neighbor Not In World Early Exit 
                if (!worldPositionIsInWorld(neighbor_cube_world_position, world) || !HelperFunctions::cubeChunkLoaded(neighbor_cube_world_position, world)) continue;  // Line significantly edited by Claude Code. (Entry 25) (same check the artificial queues use)
                
                // Pull Data
                HelperFunctions::DataNatural   pulled_data = HelperFunctions::pullDataForNatural(neighbor_cube_world_position, r_chunk_all_cube_data_unique, chunk, world);
                CubeState&         r_neighbor_cube_data_unique = pulled_data.r_neighbor_cube_data_unique;
                const CubeParameters&   neighbor_cube_data_shared = pulled_data.neighbor_cube_data_shared;

                std::uint8_t neighbor_level = getNaturalLight(r_neighbor_cube_data_unique, source_world_face);
                if (neighbor_level <= MINIMUM_LIGHT_LEVEL) continue;

                if (neighbor_level < dark_level) {
                    // This neighbor depended on the removed light.
                    NaturalDarkQueueElement dark_to_propagate = {
                        .element_cube_world_position = neighbor_cube_world_position,
                        .source_world_face = source_world_face,
                        .dark_level = neighbor_level,
                        .remove_exposure = false,
                    };
                    setNaturalLight(r_neighbor_cube_data_unique, MINIMUM_LIGHT_LEVEL, source_world_face);
                    world.world_state.pending_natural_darkening.push(dark_to_propagate);
                } else {
                    // This neighbor has independent surviving light.
                    NaturalLightQueueElement light_to_propagate = {
                        .element_cube_world_position = neighbor_cube_world_position,
                        .source_world_face = source_world_face,
                        .light_level = neighbor_level,
                        .add_exposure = false,
                    };
                    world.world_state.pending_natural_lighting.push(light_to_propagate);
                }
            }
        }

        if (world.world_state.pending_natural_darkening.empty()) {
            world.world_state.natural_darkening_active = false;
        }
    }
}

namespace NaturalGlobal {

    void updateLight(int target, uint8_t& r_level, World& r_world) {
        if (r_world.world_state.immediate_light) {
            r_level = target;
        }
        if (r_level != target) {
            if (r_world.world_state.sunset_timer == 0) {
                r_world.world_state.sunset_timer = r_world.world_parameters.sunset_step_size;
                if (r_level < target) r_level++;
                else r_level--;                
            }
            r_world.world_state.sunset_timer--;
            if (r_world.world_state.sunset_timer < 0) r_world.world_state.sunset_timer = 0;
        }
    }
}

void updateArtificialLighting(World& world) {
    using Clock = std::chrono::steady_clock;
    auto deadline = Clock::now() + std::chrono::duration<double, std::milli>(TIME_BUDGET);

    // Do Dark Pass
    Artificial::updateArtificalDarkQueue(world, deadline);
    
    // If Dark Pass Done, Do Light Pass
    if (world.world_state.pending_artificial_darkening.empty()) {
        if (!world.world_state.processed_artificial_dark_levels.empty()) world.world_state.processed_artificial_dark_levels.clear();
        Artificial::updateArtificialLightQueue(world, deadline);
        
        // If Light Pass Done, Re-Mesh Everything
        if (world.world_state.pending_artificial_lighting.empty()) {
            std::set<ChunkId> committed_chunks;

            // Update Real Data w/ Temporary Store
            for (const auto& [cube_world_position, artificial_temporary_light_store] : world.world_state.CubePositionInWorld_To_TemporaryArtificialLightStore_Map) {
                
                // Pull Data
                ChunkId                 chunk = chunkId_From_PositionInWorld(cube_world_position);
                if                      (!HelperFunctions::cubeChunkLoaded(cube_world_position, world)) continue;
                Vector3I                cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
                ChunkAllCubeStates&     r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(chunk);
                //std::cout << "issue is here, 8 \n";
                CubeState&              r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);

                setArtificialLight(
                    r_cube_data_unique,
                    artificial_temporary_light_store.temporary_red_level,
                    artificial_temporary_light_store.temporary_green_level,
                    artificial_temporary_light_store.temporary_blue_level,
                    artificial_temporary_light_store.temporary_black_level
                );
                setRay(r_cube_data_unique, artificial_temporary_light_store.temporary_is_a_ray);
                
                committed_chunks.insert(chunk);
            }
            world.world_state.CubePositionInWorld_To_TemporaryArtificialLightStore_Map.clear();
            for (const ChunkId& chunk : committed_chunks) {
                world.world_state.dirty_geometry_chunks.insert(chunk);
            }
            world.world_state.dirty_geometry_chunks.merge(world.world_state.dirty_lighting_chunks);
            world.world_state.processed_artificial_dark_levels.clear();
        }
    }
}

void updateNaturalLighting_Local(World& world) {
    using Clock = std::chrono::steady_clock;
    auto deadline = Clock::now() + std::chrono::duration<double, std::milli>(TIME_BUDGET);

    // Do Dark Pass
    NaturalLocal::updateNaturalDarkQueue(world, deadline);
    
    // If Dark Pass Done, Do Light Pass
    if (world.world_state.pending_natural_darkening.empty()) {
    //if (true) {
        NaturalLocal::updateNaturalLightQueue(world, deadline);
        
        // If Light Pass Done, Re-Mesh Everything
        if (world.world_state.pending_natural_lighting.empty()) {
            world.world_state.dirty_geometry_chunks.merge(world.world_state.dirty_lighting_chunks);

            std::set<ChunkId> dirty_lighting_chunks = world.world_state.dirty_lighting_chunks;
            for (ChunkId chunk : dirty_lighting_chunks) {
                world.world_state.dirty_geometry_chunks.insert(chunk);
                world.world_state.dirty_lighting_chunks.erase(chunk);
            }

            world.world_state.processed_natural_dark_levels.clear();
        }
    }
}

void updateNaturalLighting_Global(World& r_world) {
    Vector3D sun_world_position = worldPosition_From_LevelPosition(Vector3D{0.0, 0.0, 0.0}, r_world);  // Line significantly edited by Claude Code. (Entry 5) (sun is at the level origin; this is its position in this world's local frame)
    /* float rotation_degrees = world.world_state.world_rotation_radians * 180.0f / PI; */  // Line removed by Claude Code. (Entry 5)
    float local_sun_angle = std::atan2(sun_world_position.z, sun_world_position.x) * 180.0f / PI;  // Line significantly edited by Claude Code. (Entry 5)
    if (local_sun_angle < 0.0f) local_sun_angle += 360.0f;

    // Side Face Light From Sun Angle: each side face is lit for the 180 degrees centered on its noon angle, and fades over sunset_degrees centered on the sun crossing its horizon (90 degrees from noon), so every sunset/sunrise starts before the horizon and lasts the same time  // Line added by Claude Code. (Entry 40)
    float fade_degrees = std::max(r_world.world_parameters.sunset_degrees, 0.001f);  // Line added by Claude Code. (Entry 40) (avoids dividing by 0)
    auto faceLevel = [&](float noon_angle) -> std::uint8_t {  // Line added by Claude Code. (Entry 40)
        float degrees_from_noon = std::abs(std::remainder(local_sun_angle - noon_angle, 360.0f));  // Line added by Claude Code. (Entry 40) (0 = noon, 180 = midnight)
        float lit_fraction = std::clamp((90.0f + fade_degrees * 0.5f - degrees_from_noon) / fade_degrees, 0.0f, 1.0f);  // Line added by Claude Code. (Entry 40) (1 = fully lit, 0 = dark, 0.5 at the horizon)
        return std::uint8_t(std::lround(MINIMUM_LIGHT_LEVEL + lit_fraction * (MAX_LIGHTING_LEVEL - MINIMUM_LIGHT_LEVEL)));  // Line added by Claude Code. (Entry 40)
    };  // Line added by Claude Code. (Entry 40)

    // Determine The Polar Illuminated Face By Season
    if (r_world.world_state.current_world_season == SeasonInNorth::Spring || r_world.world_state.current_world_season == SeasonInNorth::Summer) {
        r_world.world_state.current_illuminated_world_faces[2] = AxisDirection::yPos;

        if (r_world.world_parameters.polar_lighting == PolarLightingParameter::Sharp) r_world.world_state.yPos_natural_light_level = MAX_LIGHTING_LEVEL;
        else r_world.world_state.yPos_natural_light_level = MAX_LIGHTING_LEVEL / 2;  // not as bright as equatorial faces
        r_world.world_state.yNeg_natural_light_level = MINIMUM_LIGHT_LEVEL;
    }
    else {
        r_world.world_state.current_illuminated_world_faces[2] = AxisDirection::yNeg;

        r_world.world_state.yPos_natural_light_level = MINIMUM_LIGHT_LEVEL;
        if (r_world.world_parameters.polar_lighting == PolarLightingParameter::Sharp) r_world.world_state.yNeg_natural_light_level = MINIMUM_LIGHT_LEVEL;
        else r_world.world_state.yNeg_natural_light_level = MAX_LIGHTING_LEVEL / 2;  // not as bright as equatorial faces
    }

    // Determine The Sunrising & Sunsetting Illuminated Faces By Sun Position
    if (local_sun_angle < 90.0f) {
        r_world.world_state.current_illuminated_world_faces[0] = AxisDirection::zPos;  //sun rising
        r_world.world_state.current_illuminated_world_faces[1] = AxisDirection::xPos;  // sun setting

        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.xPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40) (face levels now come from faceLevel below)
        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.xNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.zPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)
        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.zNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /*world.world_state.xPos_natural_light_level = MAX_LIGHTING_LEVEL;
        world.world_state.xNeg_natural_light_level = MINIMUM_LIGHT_LEVEL;

        world.world_state.zPos_natural_light_level = MAX_LIGHTING_LEVEL;
        world.world_state.zNeg_natural_light_level = MINIMUM_LIGHT_LEVEL;*/
    }
    else if (local_sun_angle < 180.0f) {
        r_world.world_state.current_illuminated_world_faces[0] = AxisDirection::xNeg;  //sun rising
        r_world.world_state.current_illuminated_world_faces[1] = AxisDirection::zPos;  // sun setting

        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.xPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)
        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.xNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.zPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)
        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.zNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /*world.world_state.xPos_natural_light_level = MINIMUM_LIGHT_LEVEL;
        world.world_state.xNeg_natural_light_level = MAX_LIGHTING_LEVEL;

        world.world_state.zPos_natural_light_level = MAX_LIGHTING_LEVEL;
        world.world_state.zNeg_natural_light_level = MINIMUM_LIGHT_LEVEL;*/
    }
    else if (local_sun_angle < 270.0f) {
        r_world.world_state.current_illuminated_world_faces[0] = AxisDirection::zNeg;  //sun rising
        r_world.world_state.current_illuminated_world_faces[1] = AxisDirection::xNeg;  // sun setting

        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.xPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)
        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.xNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.zPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)
        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.zNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /*world.world_state.xPos_natural_light_level = MINIMUM_LIGHT_LEVEL;
        world.world_state.xNeg_natural_light_level = MAX_LIGHTING_LEVEL;

        world.world_state.zPos_natural_light_level = MINIMUM_LIGHT_LEVEL;
        world.world_state.zNeg_natural_light_level = MAX_LIGHTING_LEVEL;*/
    }
    else {
        r_world.world_state.current_illuminated_world_faces[0] = AxisDirection::xPos;  //sun rising
        r_world.world_state.current_illuminated_world_faces[1] = AxisDirection::zNeg;  // sun setting

        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.xPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)
        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.xNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /* NaturalGlobal::updateLight(MINIMUM_LIGHT_LEVEL, world.world_state.zPos_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)
        /* NaturalGlobal::updateLight(MAX_LIGHTING_LEVEL, world.world_state.zNeg_natural_light_level, world); */  // Line removed by Claude Code. (Entry 40)

        /*world.world_state.xPos_natural_light_level = MAX_LIGHTING_LEVEL;
        world.world_state.xNeg_natural_light_level = MINIMUM_LIGHT_LEVEL;

        world.world_state.zPos_natural_light_level = MINIMUM_LIGHT_LEVEL;
        world.world_state.zNeg_natural_light_level = MAX_LIGHTING_LEVEL;*/
    }

    // Side Face Levels (noon angles match the quadrants above: xPos lit for 270-90, zPos 0-180, xNeg 90-270, zNeg 180-360)  // Line added by Claude Code. (Entry 40)
    r_world.world_state.xPos_natural_light_level = faceLevel(0.0f);  // Line added by Claude Code. (Entry 40)
    r_world.world_state.zPos_natural_light_level = faceLevel(90.0f);  // Line added by Claude Code. (Entry 40)
    r_world.world_state.xNeg_natural_light_level = faceLevel(180.0f);  // Line added by Claude Code. (Entry 40)
    r_world.world_state.zNeg_natural_light_level = faceLevel(270.0f);  // Line added by Claude Code. (Entry 40)

    if (r_world.world_state.immediate_light == true) r_world.world_state.immediate_light = false;

    /* if (r_world.world_state.previous_illuminated_world_faces[0] != r_world.world_state.current_illuminated_world_faces[0]) { */  // Line removed by Claude Code. (Entry 41) (the sky no longer uses a timer)
        /* r_world.world_state.time_since_sky_color_change_start = 0; */  // Line removed by Claude Code. (Entry 41)
        /* std::cout << "time = 0 \n"; */  // Line removed by Claude Code. (Entry 41)
    /* } */  // Line removed by Claude Code. (Entry 41)
    /* r_world.world_state.previous_illuminated_world_faces[0] = r_world.world_state.current_illuminated_world_faces[0]; */  // Line removed by Claude Code. (Entry 41)
}   

void updateCubeLight(World& r_world, Vector3I cube_world_position, const CubeParameters& new_cube_data_shared, CubeState& r_cube_data_unique, CubeState& old_cube_data_unique, AxisDirection world_face) {

    // Bools
    bool remove_exposure_column = (getExposure(old_cube_data_unique) && new_cube_data_shared.cube_id != CubeId::Air);
    bool create_exposure_column = (new_cube_data_shared.cube_id == CubeId::Air && !getExposure(old_cube_data_unique));
    
    // Artificial Lighting
    // skipped for cubes that are moving 
    auto [it, emplace_true] = r_world.world_state.CubePositionInWorld_To_Moving_Map.try_emplace(cube_world_position);
    if (emplace_true) {

        // Dark Queue For The Old CubeDataUnique
        DarkQueueElement dark_queue_element = {
            .element_cube_world_position = cube_world_position,
            .element_red_level = MAX_LIGHTING_LEVEL,
            .element_green_level = MAX_LIGHTING_LEVEL,
            .element_blue_level = MAX_LIGHTING_LEVEL,
            .element_black_level = MAX_LIGHTING_LEVEL,
            .element_cube_id = old_cube_data_unique.cube_id,
            .element_cube_direction = getDirection(old_cube_data_unique)
        };
        r_world.world_state.pending_artificial_darkening.push(dark_queue_element);
    }

    // If New CubeDataUnique Emits Light, Replace CubeDataUnique w/ Emission And Queue Light
    if (cubeEmitsLight(new_cube_data_shared)) {

        setArtificialLight(
            r_cube_data_unique,
            new_cube_data_shared.emission_red_level,
            new_cube_data_shared.emission_green_level,
            new_cube_data_shared.emission_blue_level,
            new_cube_data_shared.emission_black_level
        );

        LightQueueElement light_queue_element = {
            .element_cube_world_position = cube_world_position,
            .element_red_level = getArtificialLight_Red(r_cube_data_unique),
            .element_green_level = getArtificialLight_Green(r_cube_data_unique),
            .element_blue_level = getArtificialLight_Blue(r_cube_data_unique),
            .element_black_level = getArtificialLight_Black(r_cube_data_unique),
            .element_is_a_ray = getRay(r_cube_data_unique)  // don't change incase previous spot was a ray
        };
        r_world.world_state.pending_artificial_lighting.push(light_queue_element);
    }

    // Natural Darkening
    NaturalDarkQueueElement natural_dark_queue_element = {  // always perform dark queue
        .element_cube_world_position = cube_world_position,
        .source_world_face = world_face,
        .dark_level = getNaturalLight(old_cube_data_unique, world_face),
        .remove_exposure = remove_exposure_column,
    };
    r_world.world_state.pending_natural_darkening.push(natural_dark_queue_element);

    // Natural Lightening
    if (create_exposure_column) {
        
        Vector3I gravity_direction = gravityDirection_From_PositionInWorld(cube_world_position, r_world);
        Vector3I up_direction = gravity_direction * -1;
        Vector3I above_cube_world_position = {cube_world_position + up_direction};
        CubeState* p_above_cube_data_unique = p_cubeDataUnique_From_PositionInWorld(above_cube_world_position, r_world);
        
        if (p_above_cube_data_unique != nullptr && getExposure(*p_above_cube_data_unique)) {
            // light queue only if removed a cube, it was dark, and the above spot is exposed

            // No Exposure Condition
            float altitude = std::abs(dotProduct(getVector3I_From_AxisDirection(world_face), above_cube_world_position)) - r_world.world_parameters.mantle_radius_cubes;
            bool add_exposure = 
            r_world.world_parameters.polar_lighting == PolarLightingParameter::Sharp && 
            (world_face == AxisDirection::yPos || world_face == AxisDirection::yNeg) &&
            altitude < (r_world.world_parameters.land_height_cubes + 20) * r_world.world_parameters.polar_lighting_altitude_fraction
            ? false : true;

            NaturalLightQueueElement natural_light_queue_element = {
                .element_cube_world_position = cube_world_position,
                .source_world_face = world_face,
                .light_level = getNaturalLight(*p_above_cube_data_unique, world_face),
                .add_exposure = add_exposure,  // entry from here always will add exposure, entry from inside the dark queue at edges will not add exposure
            };
            r_world.world_state.pending_natural_lighting.push(natural_light_queue_element);
        }
    }
}

/* void updateSkyLighting(Player& r_player, World& r_world, Vector3F& r_sky_color, bool& r_is_night) { */  // Line removed by Claude Code. (Entry 41)
void updateSkyLighting(Player& r_player, World& r_world, Vector3F& r_sky_color, bool& r_is_night, float& r_night_amount) {  // Line significantly edited by Claude Code. (Entry 41) (r_night_amount: 0 = day, 1 = night, for fading the stars)
    Vector3D world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);
    AxisDirection world_face = worldFace_From_PositionInWorld(world_position);


    /* r_world.world_state.time_since_sky_color_change_start++; */  // Line removed by Claude Code. (Entry 41) (frame-timer blend that started at the horizon; replaced below by a blend from the sun angle)
    /* int time_to_transition_color = 2000; */  // Line removed by Claude Code. (Entry 41)

    /* int& t = r_world.world_state.time_since_sky_color_change_start; */  // Line removed by Claude Code. (Entry 41)
    /* //if (t % 10 == 0) std::cout << std::to_string(t) << "\n"; */  // Line removed by Claude Code. (Entry 41)


    /* auto lerpSkyColor = [&](Vector3F target_previous, Vector3F target_twilight, Vector3F target_final) { */  // Line removed by Claude Code. (Entry 41)
        /* float lerp_value1 = std::min(float(t) / float(time_to_transition_color), 1.0f);  // in [0.0f, 1.0f] */  // Line removed by Claude Code. (Entry 41)
        /* float lerp_value2 = std::min((float(t) - float(time_to_transition_color)) / float(time_to_transition_color), 1.0f); */  // Line removed by Claude Code. (Entry 41)

        /* //std::cout << nearest_crater_string + "\n"; */  // Line removed by Claude Code. (Entry 41)

        /* // lerp to twilight */  // Line removed by Claude Code. (Entry 41)
        /* if (r_world.world_state.time_since_sky_color_change_start < time_to_transition_color) { */  // Line removed by Claude Code. (Entry 41)
            /* r_sky_color = target_twilight * (lerp_value1) + target_previous * (1.0f - lerp_value1); */  // Line removed by Claude Code. (Entry 41)

        /* // lerp to final */  // Line removed by Claude Code. (Entry 41)
        /* } else if (r_world.world_state.time_since_sky_color_change_start < time_to_transition_color * 2) { */  // Line removed by Claude Code. (Entry 41)
            /* r_sky_color = target_final * (lerp_value2) + target_twilight * (1.0f - lerp_value2); */  // Line removed by Claude Code. (Entry 41)
        
        /* // Final */  // Line removed by Claude Code. (Entry 41)
        /* } else { */  // Line removed by Claude Code. (Entry 41)
            /* r_sky_color = target_final; */  // Line removed by Claude Code. (Entry 41)
            /* //std::cout << "is final\n"; */  // Line removed by Claude Code. (Entry 41)
        /* } */  // Line removed by Claude Code. (Entry 41)
    /* }; */  // Line removed by Claude Code. (Entry 41)
    
    /* // World Face Is Illuminated */  // Line removed by Claude Code. (Entry 41)
    /* if ( */  // Line removed by Claude Code. (Entry 41)
        /* (world_face == r_world.world_state.current_illuminated_world_faces[0] || world_face == r_world.world_state.current_illuminated_world_faces[1] || world_face == r_world.world_state.current_illuminated_world_faces[2]) */  // Line removed by Claude Code. (Entry 41)
        /* //&& r_world.world_parameters.atmosphere_thickness > 0.001f */  // Line removed by Claude Code. (Entry 41)
    /* ) { */  // Line removed by Claude Code. (Entry 41)
        /* if (r_world.world_state.immediate_light == true) r_sky_color = r_player.player_state.p_current_world->world_parameters.day_sky_color; */  // Line removed by Claude Code. (Entry 41)
        /* else lerpSkyColor(r_world.world_parameters.night_sky_color, r_world.world_parameters.twilight_sky_color, r_world.world_parameters.day_sky_color); */  // Line removed by Claude Code. (Entry 41)
        /* r_is_night = false; */  // Line removed by Claude Code. (Entry 41)
    /* } */  // Line removed by Claude Code. (Entry 41)
    
    /* // World Face Is Not Illuminated */  // Line removed by Claude Code. (Entry 41)
    /* else { */  // Line removed by Claude Code. (Entry 41)
        /* if (r_world.world_state.immediate_light == true) r_sky_color = r_player.player_state.p_current_world->world_parameters.night_sky_color; */  // Line removed by Claude Code. (Entry 41)
        /* else lerpSkyColor(r_world.world_parameters.day_sky_color, r_world.world_parameters.twilight_sky_color, r_world.world_parameters.night_sky_color); */  // Line removed by Claude Code. (Entry 41)
        /* r_is_night = true; */  // Line removed by Claude Code. (Entry 41)
    /* } */  // Line removed by Claude Code. (Entry 41)

    // Sun Angle: computed here rather than read from updateNaturalLighting_Global, which runs later in the frame, so a level's first frame already has the right sky  // Line added by Claude Code. (Entry 41)
    Vector3D sun_world_position = worldPosition_From_LevelPosition(Vector3D{0.0, 0.0, 0.0}, r_world);  // Line added by Claude Code. (Entry 41)
    float local_sun_angle = std::atan2(sun_world_position.z, sun_world_position.x) * 180.0f / PI;  // Line added by Claude Code. (Entry 41)

    // Lit Fraction Of The Player's Face: same band as the chunk lighting (sunset_degrees, centered on the horizon), so the sky and the chunks change together  // Line added by Claude Code. (Entry 41)
    float lit_fraction = 0.0f;  // Line added by Claude Code. (Entry 41)
    if (world_face == AxisDirection::yPos || world_face == AxisDirection::yNeg) {  // Line added by Claude Code. (Entry 41) (polar faces have no sunrise or sunset, only seasons)
        bool north_lit = r_world.world_state.current_world_season == SeasonInNorth::Spring || r_world.world_state.current_world_season == SeasonInNorth::Summer;  // Line added by Claude Code. (Entry 41)
        lit_fraction = ((world_face == AxisDirection::yPos) == north_lit) ? 1.0f : 0.0f;  // Line added by Claude Code. (Entry 41)
    } else {  // Line added by Claude Code. (Entry 41)
        float noon_angle = (world_face == AxisDirection::xPos) ? 0.0f : (world_face == AxisDirection::zPos) ? 90.0f : (world_face == AxisDirection::xNeg) ? 180.0f : 270.0f;  // Line added by Claude Code. (Entry 41) (matches faceLevel in updateNaturalLighting_Global)
        float fade_degrees = std::max(r_world.world_parameters.sunset_degrees, 0.001f);  // Line added by Claude Code. (Entry 41)
        float degrees_from_noon = std::abs(std::remainder(local_sun_angle - noon_angle, 360.0f));  // Line added by Claude Code. (Entry 41)
        lit_fraction = std::clamp((90.0f + fade_degrees * 0.5f - degrees_from_noon) / fade_degrees, 0.0f, 1.0f);  // Line added by Claude Code. (Entry 41) (0.5 when the sun is on the horizon)
    }  // Line added by Claude Code. (Entry 41)

    // Sky Color: night -> twilight -> day, with pure twilight at lit_fraction 0.5 (the sun exactly on the horizon)  // Line added by Claude Code. (Entry 41)
    const WorldParameters& world_parameters = r_world.world_parameters;  // Line added by Claude Code. (Entry 41)
    if (lit_fraction >= 0.5f) {  // Line added by Claude Code. (Entry 41)
        float to_day = (lit_fraction - 0.5f) * 2.0f;  // Line added by Claude Code. (Entry 41)
        r_sky_color = world_parameters.day_sky_color * to_day + world_parameters.twilight_sky_color * (1.0f - to_day);  // Line added by Claude Code. (Entry 41)
    } else {  // Line added by Claude Code. (Entry 41)
        float to_twilight = lit_fraction * 2.0f;  // Line added by Claude Code. (Entry 41)
        r_sky_color = world_parameters.twilight_sky_color * to_twilight + world_parameters.night_sky_color * (1.0f - to_twilight);  // Line added by Claude Code. (Entry 41)
    }  // Line added by Claude Code. (Entry 41)
    r_night_amount = 1.0f - lit_fraction;  // Line added by Claude Code. (Entry 41)
    r_is_night = lit_fraction < 0.5f;  // Line added by Claude Code. (Entry 41)
}