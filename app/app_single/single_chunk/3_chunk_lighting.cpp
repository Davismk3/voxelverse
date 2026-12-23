#include "chunk_lighting.hpp"

void lightChunk(World& r_world, ChunkId& chunk_id, ChunkAllCubeStates& r_chunk_cube_data_unique) {
    for (int i_x = 0; i_x < CHUNK_SIZE; ++i_x) {
        for (int i_y = 0; i_y < CHUNK_SIZE; ++i_y) {
            for (int i_z = 0; i_z < CHUNK_SIZE; ++i_z) {

                // Pull Data
                Vector3I                cube_chunk_position = {i_x, i_y, i_z};
                Vector3I                cube_world_position = cubePositionInWorld_From_CubePositionInChunk(cube_chunk_position, chunk_id);
                CubeState&              r_cube_state = r_chunk_cube_data_unique.at(cube_chunk_position);
                const CubeParameters&   cube_parameters = cubeParameters_From_CubeId(r_cube_state.cube_id);
                AxisDirection           cube_world_face = worldFace_From_PositionInWorld(cube_world_position);
                bool                    cube_exposure = getExposure(r_cube_state);

                if (cubeEmitsLight(cube_parameters)) {

                    // Set Artificial Lighting
                    setArtificialLight_Red(r_cube_state, cube_parameters.emission_red_level);
                    setArtificialLight_Green(r_cube_state, cube_parameters.emission_green_level);
                    setArtificialLight_Blue(r_cube_state, cube_parameters.emission_blue_level);
                    setArtificialLight_Black(r_cube_state, cube_parameters.emission_black_level);

                    // Queue Artificial Lighting
                    r_world.world_state.pending_artificial_lighting.push({ .element_cube_world_position = cube_world_position, .element_red_level = cube_parameters.emission_red_level, .element_green_level = cube_parameters.emission_green_level, .element_blue_level = cube_parameters.emission_blue_level, .element_black_level = cube_parameters.emission_black_level, .element_is_a_ray = false });
                }

                // Set Natural Lighting
                if (cube_exposure) setNaturalLight(r_cube_state, MAX_LIGHTING_LEVEL, cube_world_face);
                else setNaturalLight(r_cube_state, MINIMUM_LIGHT_LEVEL, cube_world_face);

                for (Vector3I offset : NEIGHBORS_FACE) {

                    // Pull Data
                    Vector3I neighbor_cube_world_position = {cube_world_position + offset};
                    AxisDirection neighbor_cube_world_face = worldFace_From_PositionInWorld(neighbor_cube_world_position);
                    CubeState* p_neighbor_cube_data_unique = p_cubeDataUnique_From_PositionInWorld(neighbor_cube_world_position, r_world);

                    // Conditions For Natural Light Queue
                    bool neighbor_cube_in_another_chunk = chunkId_From_PositionInWorld(neighbor_cube_world_position) != chunk_id;
                    bool neighbor_cube_not_generated = p_neighbor_cube_data_unique == nullptr;
                    /* bool exposed_cube_next_to_unexposed = (!getExposure(*p_neighbor_cube_data_unique) && cube_exposure); */  // Line removed by Claude Code. (Entry 45)
                    bool exposed_cube_next_to_unexposed = !neighbor_cube_not_generated && !getExposure(*p_neighbor_cube_data_unique) && cube_exposure;  // Line significantly edited by Claude Code. (Entry 45) (p_neighbor_cube_data_unique is nullptr outside the world or when the neighbor chunk isn't generated yet)
                    bool exposed_cube_on_world_edge = (cube_world_face != neighbor_cube_world_face && cube_exposure);

                    //if (neighbor_cube_in_another_chunk || neighbor_cube_not_generated) r_world.world_state.dirty_geometry_chunks.insert(chunk_id);
                    
                    if (exposed_cube_next_to_unexposed || exposed_cube_on_world_edge) {
                        
                        // Exposure Handling
                        bool cube_in_polar_shadow = 
                        r_world.world_parameters.polar_lighting == PolarLightingParameter::Sharp && 
                        (cube_world_face == AxisDirection::yPos || cube_world_face == AxisDirection::yNeg) &&
                        std::abs(dotProduct(getVector3I_From_AxisDirection(cube_world_face), cube_world_position)) - r_world.world_parameters.mantle_radius_cubes < (r_world.world_parameters.land_height_cubes + 20) * r_world.world_parameters.polar_lighting_altitude_fraction;
                        bool add_exposure = neighbor_cube_in_another_chunk || neighbor_cube_not_generated || cube_in_polar_shadow ? false : true;

                        // Queue Light
                        r_world.world_state.pending_natural_lighting.push({ .element_cube_world_position = cube_world_position, .source_world_face = cube_world_face, .light_level = MAX_LIGHTING_LEVEL, .add_exposure = add_exposure});
                    }
                }
            }
        }
    }  
}
