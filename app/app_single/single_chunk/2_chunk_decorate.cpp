#include "chunk_decorate.hpp"

namespace {

    // Add Structure
    void addStructure(const std::vector<std::vector<std::vector<CubeId>>>& StructureVector, World& r_world, Vector3I& cube_chunk_position, ChunkId& chunk) {
        Vector3I cube_world_position = cubePositionInWorld_From_CubePositionInChunk(cube_chunk_position, chunk);

        int ax = abs(cube_world_position.x);
        int ay = abs(cube_world_position.y);
        int az = abs(cube_world_position.z);

        int normal_axis;
        int normal_sign;

        AxisDirection world_face;

        if (ay >= ax && ay >= az) {
            normal_axis = 1; // Y
            if (cube_world_position.y >= 0) {
                normal_sign = 1;
                world_face = AxisDirection::yPos;
            }
            else {
                normal_sign = -1;
                world_face = AxisDirection::yNeg;
            }
        }
        else if (ax >= ay && ax >= az) {
            normal_axis = 0; // X
            if (cube_world_position.x >= 0) {
                normal_sign = 1;
                world_face = AxisDirection::xPos;
            }
            else {
                normal_sign = -1;
                world_face = AxisDirection::xNeg;
            }
        }
        else {
            normal_axis = 2; // Z
            if (cube_world_position.z >= 0) {
                normal_sign = 1;
                world_face = AxisDirection::zPos;
            }
            else {
                normal_sign = -1;
                world_face = AxisDirection::zNeg;
            }
        }

        int x_length = StructureVector.size();
        int y_length = StructureVector[0].size();
        int z_length = StructureVector[0][0].size();

        for (int ix = 0; ix < x_length; ++ix) {
            for (int iy = 0; iy < y_length; ++iy) {
                for (int iz = 0; iz < z_length; ++iz) {
                    CubeId structure_cube_id = StructureVector[ix][iy][iz];

                    if (structure_cube_id == CubeId::Air) continue;

                    int wx;
                    int wy;
                    int wz;

                    if (normal_axis == 1) {
                        wx = int(cube_world_position.x - x_length / 2 + ix);
                        wy = int(cube_world_position.y + normal_sign * iy);
                        wz = int(cube_world_position.z - z_length / 2 + iz);
                    } else if (normal_axis == 0) {
                        wx = int(cube_world_position.x + normal_sign * iy);
                        wy = int(cube_world_position.y - z_length / 2 + iz);
                        wz = int(cube_world_position.z - x_length / 2 + ix);
                    } else {
                        wx = int(cube_world_position.x - x_length / 2 + ix);
                        wy = int(cube_world_position.y - z_length / 2 + iz);
                        wz = int(cube_world_position.z + normal_sign * iy);
                    }

                    if (!worldPositionIsInWorld(Vector3I{wx, wy, wz}, r_world)) continue;

                    ChunkId target_chunk = chunkId_From_PositionInWorld(Vector3I{wx, wy, wz});
                    r_world.world_state.chunk_needs_meshing.insert(target_chunk);
                    r_world.world_state.dirty_geometry_chunks.insert(target_chunk); 
                    r_world.world_state.dirty_lighting_chunks.insert(target_chunk); 
                    if (r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(target_chunk) == r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) continue;
                    ChunkAllCubeStates& r_target_chunk_all_cube_data_unique = r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.at(target_chunk);  // this should always exist given chunk_update.cpp's pipeline
                    //ChunkAllCubeStates& r_target_chunk_all_cube_data_unique = mapAt(world.world_state.ChunkId_To_ChunkAllCubeStates_Map, target_chunk, "structures chunk");
                    Vector3I target_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(Vector3I{wx, wy, wz});
                    CubeState& r_target_cube_data_unique = r_target_chunk_all_cube_data_unique.at(target_cube_chunk_position);
                    //const CubeParameters& structure_cube_data_shared = cubeParameters_From_CubeId(structure_cube_id);
                    const CubeParameters& target_cube_parameters = cubeParameters_From_CubeId(r_target_cube_data_unique.cube_id);

                    if (solid_table[int(r_target_cube_data_unique.cube_id)] && !(target_cube_parameters.is_alpha || target_cube_parameters.is_translucent)) continue;


                    // Update Exposure Value
                    //r_target_cube_data_unique.exposure_value = 2;  // preliminarily set to non-exposed

                    NaturalDarkQueueElement natural_dark_queue_element = {  // always perform dark queue
                        .element_cube_world_position = Vector3I{wx, wy, wz},
                        .source_world_face = worldFace_From_PositionInWorld(Vector3I{wx, wy, wz}),
                        .dark_level = getNaturalLight(r_target_cube_data_unique, world_face),
                        .remove_exposure = true,
                    };
                    r_world.world_state.pending_natural_darkening.push(natural_dark_queue_element);

                    r_target_cube_data_unique.cube_id = structure_cube_id;
                    setSlope(r_target_cube_data_unique, false);
                }
            }
        }
    }
}

void decorateChunk(World& r_world, ChunkId chunk_id) {
    if (!STRUCTURES_ON || r_world.world_parameters.world_life == LifeParameter::None) return;

    auto [it, emplace_true] = r_world.world_state.ChunkId_To_ChunkStructurePositionData_Map.try_emplace(chunk_id);
    if (emplace_true) return;
    ChunkStructurePositionData& r_chunk_structure_position_data = it->second;

    for (int i = 0; i < r_chunk_structure_position_data.structure_count; ++i) {

        Vector3I cube_chunk_position = r_chunk_structure_position_data.structures_chunk_positions[i];
        if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_DeadMediumConifer_Id) {
            addStructure(Struct_DeadMediumConifer, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_LushMediumEvergreen_Id) {
            addStructure(Struct_LushMediumEvergreen, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_LushSoftDeciduous_Id) {
            addStructure(Struct_LushSoftDeciduous, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_SpruceTree1_Id) {
            addStructure(Struct_SpruceTree1, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_SpruceTree2_Id) {
            addStructure(Struct_SpruceTree2, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_Cypress1_Id) {
            addStructure(Struct_Cypress1, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_Cypress2_Id) {
            addStructure(Struct_Cypress2, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_TundraShrub1_Id) {
            addStructure(Struct_TundraShrub1, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_Cactus1_Id) {
            addStructure(Struct_Cactus1, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_TemperateShrub1_Id) {
            addStructure(Struct_TemperateShrub1, r_world, cube_chunk_position, chunk_id);
        }
        else if (r_chunk_structure_position_data.structures_ids[i] == StructureId::Struct_PalmTree1_Id) {
            addStructure(Struct_PalmTree1, r_world, cube_chunk_position, chunk_id);
        }
    }
}
