#include "chunk_generate.hpp"

namespace CubeStateGeneration {

    CubeId getSoilGrassCombination(CubeId soil, TintName grass) {
        switch (grass) {
        case (TintName::LushGrass):
            switch (soil) {
            case (CubeId::PeatyDirt): return CubeId::PeatyDirt_LushGrass;
            case (CubeId::LoamyDirt): return CubeId::LoamyDirt_LushGrass;
            case (CubeId::SiltyDirt): return CubeId::SiltyDirt_LushGrass;
            case (CubeId::SandyDirt): return CubeId::SandyDirt_LushGrass;
            default: break; } break;
        case (TintName::DullGrass):
            switch (soil) {
            case (CubeId::PeatyDirt): return CubeId::PeatyDirt_DullGrass;
            case (CubeId::LoamyDirt): return CubeId::LoamyDirt_DullGrass;
            case (CubeId::SiltyDirt): return CubeId::SiltyDirt_DullGrass;
            case (CubeId::SandyDirt): return CubeId::SandyDirt_DullGrass;
            default: break; } break;
        case (TintName::DeadGrass):
            switch (soil) {
            case (CubeId::PeatyDirt): return CubeId::PeatyDirt_DeadGrass;
            case (CubeId::LoamyDirt): return CubeId::LoamyDirt_DeadGrass;
            case (CubeId::SiltyDirt): return CubeId::SiltyDirt_DeadGrass;
            case (CubeId::SandyDirt): return CubeId::SandyDirt_DeadGrass;
            default: break; } break;
        default: return CubeId::Gravel;
        }
    }

    void applyCubeId(SampledData& r_sampled_data, CubeId& r_cube_id, World& r_world, CubeState& r_cube_data_unique, ChunkMaterialStatus& r_chunk_material_status, Vector3I cube_world_position, bool& r_expose_if_air) {
        //bool r_cube_data_unique = r_cube_data_unique;

        if (r_world.world_parameters.world_materials.air != CubeId::Air) { 
            if (int(r_sampled_data.n_sample) <= int(r_sampled_data.height_sample)) {
                r_cube_id = r_world.world_parameters.world_materials.air;
                if (r_sampled_data.random_sample.noise_1 > 0.7) {
                    r_cube_id = r_world.world_parameters.world_materials.air_other;
                    r_chunk_material_status.chunk_is_all_air = false;
                }
            }
            return;
        }

        int soil_layer_depth = r_world.world_parameters.world_materials.soil_layer_max_width_cubes * r_sampled_data.random_sample.noise_1 +  r_world.world_parameters.world_materials.soil_layer_min_width_cubes * (1.0f - r_sampled_data.random_sample.noise_1);
        int intermediate_layer_depth = 2;
        int bedrock_layer_depth = r_world.world_parameters.world_materials.stone_layer_max_width_cubes * r_sampled_data.random_sample.noise_2 +  r_world.world_parameters.world_materials.stone_layer_min_width_cubes * (1.0f - r_sampled_data.random_sample.noise_2);;
        int glacier_max_height = 10 + int(r_sampled_data.random_sample.noise_1 * 5.0f);
        float river_half_width = 3.0f;

        //bool sea_level = r_world.world_parameters.ocean_height_cubes;
        bool at_sea_level = int(r_sampled_data.n_sample) == r_world.world_parameters.ocean_height_cubes;
        //bool on_sea_level = int(r_sampled_data.n_sample) == r_world.world_parameters.ocean_height_cubes + 1;
        bool below_sea_level = int(r_sampled_data.n_sample) < r_world.world_parameters.ocean_height_cubes;
        bool above_sea_level = int(r_sampled_data.n_sample) > r_world.world_parameters.ocean_height_cubes;
        
        bool topsoil_layer = int(r_sampled_data.n_sample) <= int(r_sampled_data.height_sample) && int(r_sampled_data.n_sample) >= int(r_sampled_data.height_sample) - soil_layer_depth;
        bool subsoil_layer = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample) - soil_layer_depth && int(r_sampled_data.n_sample) >= int(r_sampled_data.height_sample) - soil_layer_depth * 2;
        bool intermediate_layer = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample) - soil_layer_depth * 2 && int(r_sampled_data.n_sample) >= int(r_sampled_data.height_sample) - soil_layer_depth * 2 - intermediate_layer_depth;
        bool bedrock_top_layer = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample) - soil_layer_depth * 2 - intermediate_layer_depth && int(r_sampled_data.n_sample) >= int(r_sampled_data.height_sample) - soil_layer_depth * 2 - intermediate_layer_depth - bedrock_layer_depth;
        bool bedrock_middle_layer = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample) - soil_layer_depth * 2 - intermediate_layer_depth - bedrock_layer_depth && int(r_sampled_data.n_sample) >= int(r_sampled_data.height_sample) - soil_layer_depth * 2 - intermediate_layer_depth - bedrock_layer_depth * 2;
        bool bedrock_bottom_layer = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample) - soil_layer_depth * 2 - intermediate_layer_depth - bedrock_layer_depth * 2;

        bool above_surface = int(r_sampled_data.n_sample) > int(r_sampled_data.height_sample);
        bool below_surface = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample);
        bool at_surface = int(r_sampled_data.n_sample) == int(r_sampled_data.height_sample);
        bool just_below_surface = int(r_sampled_data.n_sample) == int(r_sampled_data.height_sample) - 1;
        bool on_surface = int(r_sampled_data.n_sample) == int(r_sampled_data.height_sample) + 1;

        bool is_glacier = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample) + glacier_max_height - std::pow(r_sampled_data.river_distance_sample, 0.5f) * 0.5f && int(r_sampled_data.n_sample) > int(r_sampled_data.height_sample);

        bool at_beach = r_sampled_data.height_sample / float(r_world.world_parameters.land_height_cubes) <= (float(r_world.world_parameters.ocean_height_cubes) + r_world.world_parameters.world_materials.beach_width) / float(r_world.world_parameters.land_height_cubes);
        bool at_hotspot = r_sampled_data.hotspot_sample > 0.3f;
        bool at_hotspot_center = r_sampled_data.hotspot_sample > 0.4f;

        bool polar_bool = r_sampled_data.height_sample < r_world.world_parameters.land_height_cubes * r_world.world_parameters.world_materials.polar_altitude_edge && r_sampled_data.climate_fields.lattitude_field * 90.0f > r_world.world_parameters.world_materials.polar_latitude_edge;

        if (above_surface) r_chunk_material_status.chunk_is_all_solid = false;

        // Ocean
        if (r_world.world_parameters.ocean_height_cubes != 0 && (at_sea_level || below_sea_level)) {
            r_chunk_material_status.chunk_is_all_air = false;

            r_cube_id = r_world.world_parameters.world_materials.liquid_ocean;

            // Earth Climates
            if (r_world.world_parameters.climate_parameters.climate_set == ClimateSet::EarthClimates) {
                if (r_sampled_data.climate_sample == Climate::PolarIceCap || r_sampled_data.climate_sample == Climate::PolarDesert) {
                    r_cube_id = r_world.world_parameters.world_materials.liquid_frozen;
                } else {
                    r_cube_id = r_world.world_parameters.world_materials.liquid_ocean;
                }
            }
        }

        // Terrain Layers
        if (topsoil_layer) {
            r_chunk_material_status.chunk_is_all_air = false;

            if (at_beach) {
                r_cube_id = r_sampled_data.material_sample.ocean_soil;
            } else {
                r_cube_id = r_sampled_data.material_sample.topsoil;

                // Volcano
                if (at_hotspot) r_cube_id = CubeId::VolcanicSand;
                else if (at_hotspot_center) r_cube_id = CubeId::Lava_Full;

                // Soil Slope Gradient
                if (r_world.world_parameters.world_materials.use_soil_slope_gradient) {
                    if (r_sampled_data.slope_sample > r_world.world_parameters.world_materials.soil_slope_threshold_1) r_cube_id = r_world.world_parameters.world_materials.soil_slope_1;
                    else if (r_sampled_data.slope_sample > r_world.world_parameters.world_materials.soil_slope_threshold_2) r_cube_id = r_world.world_parameters.world_materials.soil_slope_2;
                }

                // Rain Shadow Soil
                if (r_world.world_parameters.world_materials.use_soil_rain_shadow) {

                    // Earth Climates
                    if (r_world.world_parameters.climate_parameters.climate_set == ClimateSet::EarthClimates) {
                        if (r_sampled_data.climate_sample == Climate::HotAridDesert || r_sampled_data.climate_sample == Climate::ColdAridDesert) {
                            r_cube_id = r_world.world_parameters.world_materials.soil_rain_shadow_1;
                        } else if (r_sampled_data.climate_sample == Climate::HotAridSteppe || r_sampled_data.climate_sample == Climate::ColdAridSteppe) {
                            r_cube_id = r_world.world_parameters.world_materials.soil_rain_shadow_2;
                        }
                    }
                }

                // Polar Soil
                if (r_world.world_parameters.climate_parameters.climate_set == ClimateSet::EarthClimates) {
                    if (r_sampled_data.climate_sample == Climate::PolarIceCap || r_sampled_data.climate_sample == Climate::PolarDesert) {
                        r_cube_id = r_world.world_parameters.world_materials.soil_polar_1;
                    }
                } else if (r_world.world_parameters.world_materials.use_soil_polar && polar_bool) {
                    r_cube_id = r_world.world_parameters.world_materials.soil_polar_1;
                } 

                /*// Arid
                if (
                    r_sampled_data.climate_sample == Climate::HotAridDesert ||
                    r_sampled_data.climate_sample == Climate::ColdAridDesert
                ) {
                    r_cube_id = r_world.world_parameters.world_materials.soil_shadow_1;
                    r_sampled_data.material_sample.bedrock_top = r_world.world_parameters.world_materials.stone_shadow_1;
                    r_sampled_data.material_sample.bedrock_middle = r_world.world_parameters.world_materials.stone_shadow_2;
                }
                else if (
                    r_sampled_data.climate_sample == Climate::HotAridSteppe ||
                    r_sampled_data.climate_sample == Climate::ColdAridSteppe
                ) {
                    r_cube_id = r_world.world_parameters.world_materials.soil_shadow_2;
                } else if (
                    r_sampled_data.climate_sample == Climate::PolarDesert
                ) {
                    r_cube_id = r_world.world_parameters.world_materials.soil_polar_1;
                }*/
            }
        } else if (subsoil_layer) {
            r_chunk_material_status.chunk_is_all_air = false;
            r_cube_id = r_sampled_data.material_sample.subsoil;
        } else if (intermediate_layer) {
            r_chunk_material_status.chunk_is_all_air = false;
            r_cube_id = r_sampled_data.material_sample.intermediate;
        } else if (bedrock_top_layer) {
            r_chunk_material_status.chunk_is_all_air = false;
            r_cube_id = r_sampled_data.material_sample.bedrock_top;
            if (at_beach) r_cube_id = r_world.world_parameters.world_materials.stone_ocean_1;
        } else if (bedrock_middle_layer) {
            r_chunk_material_status.chunk_is_all_air = false;
            r_cube_id = r_sampled_data.material_sample.bedrock_middle;
        } else if (bedrock_bottom_layer) {
            r_chunk_material_status.chunk_is_all_air = false;
            r_cube_id = r_sampled_data.material_sample.bedrock_bottom;
        }

        // On Surface Layer 
        if (on_surface && r_sampled_data.slope_sample < r_world.world_parameters.world_materials.soil_slope_threshold_2) {
            
            if (r_world.world_parameters.climate_parameters.climate_set == ClimateSet::EarthClimates) {
                if (r_sampled_data.climate_sample == Climate::PolarIceCap) {
                    r_chunk_material_status.chunk_is_all_air = false;
                    r_cube_id = r_world.world_parameters.world_materials.cover_polar_1;
                }
            } else if (r_world.world_parameters.world_materials.use_cover_polar && polar_bool) {
                r_chunk_material_status.chunk_is_all_air = false;
                r_cube_id = r_world.world_parameters.world_materials.cover_polar_1;
            }

            // Asteroids
            else if (r_world.world_parameters.world_materials.has_asteroids) {
                float hash_zone_1 = 0.1f;
                float hash_zone_2 = 0.01f;

                float asteroid_frequency_1 = r_world.world_parameters.world_materials.asteroid_1_frequency * 0.5f + r_sampled_data.random_sample.noise_3 * r_world.world_parameters.world_materials.asteroid_1_frequency * 2.0f;
                float asteroid_frequency_2 = r_world.world_parameters.world_materials.asteroid_2_frequency * 0.5f + r_sampled_data.random_sample.noise_3 * r_world.world_parameters.world_materials.asteroid_2_frequency * 2.0f;
                
                if (
                    r_sampled_data.random_sample.point_hash > hash_zone_1 - asteroid_frequency_1 && 
                    r_sampled_data.random_sample.point_hash < hash_zone_1 + asteroid_frequency_1
                ) {
                    r_chunk_material_status.chunk_is_all_air = false;
                    r_cube_id = r_world.world_parameters.world_materials.asteroid_1;
                } 
                if (
                    r_sampled_data.random_sample.point_hash > hash_zone_2 - asteroid_frequency_2 && 
                    r_sampled_data.random_sample.point_hash < hash_zone_2 + asteroid_frequency_2
                ) {
                    r_chunk_material_status.chunk_is_all_air = false;
                    r_cube_id = r_world.world_parameters.world_materials.asteroid_2;
                } 
            }
        }

        // Grass layer
        if (at_surface && r_world.world_parameters.world_life == LifeParameter::EarthLike) {
            bool flag = true;

            // Random Dirt patches 
            if (
                r_sampled_data.climate_sample == Climate::ColdAridSteppe ||
                r_sampled_data.climate_sample == Climate::HotAridSteppe ||
                r_sampled_data.climate_sample == Climate::PolarTundra
            ) {
                if (r_sampled_data.random_sample.noise_3 > 0.75f) flag = false; 
            } 
            
            if (flag && !polar_bool) {
                switch (r_cube_id) {
                    case (CubeId::PeatyDirt): r_cube_id = CubeId::PeatyDirt_DullGrass; break;
                    case (CubeId::LoamyDirt): r_cube_id = CubeId::LoamyDirt_LushGrass; break;
                    case (CubeId::SiltyDirt): r_cube_id = CubeId::SiltyDirt_DullGrass; break;
                    case (CubeId::SandyDirt): r_cube_id = CubeId::SandyDirt_DeadGrass; break;
                    default: break;
                }
            }
        }

        // Stone Slope
        bool use_complementary_stone = r_sampled_data.random_sample.noise_3 < r_world.world_parameters.world_materials.complementary_stone_frequency;
        if (int(r_sampled_data.n_sample) >= int(r_sampled_data.height_sample) - soil_layer_depth * 2 - intermediate_layer_depth - bedrock_layer_depth) {
            if (r_sampled_data.slope_sample > r_world.world_parameters.world_materials.stone_slope_threshold_1 && r_sampled_data.n_sample <= r_sampled_data.height_sample) {
                r_chunk_material_status.chunk_is_all_air = false;
                r_cube_id = r_sampled_data.material_sample.rocky_slope;

                // Earth Climates
                if (r_world.world_parameters.climate_parameters.climate_set == ClimateSet::EarthClimates) {
                    if (r_sampled_data.climate_sample == Climate::HotAridDesert || r_sampled_data.climate_sample == Climate::ColdAridDesert) {
                        r_cube_id = r_world.world_parameters.world_materials.stone_rain_shadow;
                    } else if (r_sampled_data.climate_sample == Climate::HotAridSteppe || r_sampled_data.climate_sample == Climate::ColdAridSteppe) {
                        r_cube_id = r_world.world_parameters.world_materials.stone_rain_shadow;
                    } else if (r_sampled_data.climate_sample == Climate::HotWetTemperate && r_world.world_parameters.world_materials.use_stone_ocean_in_wet_climates) {
                        r_cube_id = r_world.world_parameters.world_materials.stone_ocean_1;
                    }
                }

                if (at_beach) r_cube_id = r_world.world_parameters.world_materials.stone_ocean_1;

            } else if (r_sampled_data.slope_sample > r_world.world_parameters.world_materials.stone_slope_threshold_2 && r_sampled_data.n_sample <= r_sampled_data.height_sample && use_complementary_stone) {
                r_chunk_material_status.chunk_is_all_air = false;
                r_cube_id = r_sampled_data.material_sample.rocky_slope_complement;
                
                // Earth Climates
                if (r_world.world_parameters.climate_parameters.climate_set == ClimateSet::EarthClimates) {
                    if (r_sampled_data.climate_sample == Climate::HotAridDesert || r_sampled_data.climate_sample == Climate::ColdAridDesert) {
                        r_cube_id = r_world.world_parameters.world_materials.stone_rain_shadow_complement;
                    } else if (r_sampled_data.climate_sample == Climate::HotAridSteppe || r_sampled_data.climate_sample == Climate::ColdAridSteppe) {
                        r_cube_id = r_world.world_parameters.world_materials.stone_rain_shadow_complement;
                    } else if (r_sampled_data.climate_sample == Climate::HotWetTemperate && r_world.world_parameters.world_materials.use_stone_ocean_in_wet_climates) {
                        r_cube_id = r_world.world_parameters.world_materials.stone_ocean_1_complement;
                    }
                }

                if (at_beach) r_cube_id = r_world.world_parameters.world_materials.stone_ocean_1_complement;
            } /*else if (r_sampled_data.slope_sample > r_world.world_parameters.world_materials.soil_slope_threshold_1 && r_sampled_data.n_sample <= r_sampled_data.height_sample) {
                r_cube_id = r_world.world_parameters.world_materials.soil_slope_1;
            } else if (r_sampled_data.slope_sample > r_world.world_parameters.world_materials.soil_slope_threshold_2 && r_sampled_data.n_sample <= r_sampled_data.height_sample) {
                r_cube_id = r_world.world_parameters.world_materials.soil_slope_2;
            }*/
        }
        
        // River
        if (r_world.world_parameters.use_rivers) {
            if (r_sampled_data.river_distance_sample < river_half_width && (above_sea_level || at_sea_level) && at_surface) {
                r_chunk_material_status.chunk_is_all_air = false;
                r_cube_id = r_world.world_parameters.world_materials.liquid_river;
                //if (r_sampled_data.climate_sample == Climate::PolarIceCap) r_cube_id = CubeId::WaterIce;
                //else r_cube_id = CubeId::FreshWater_Full;
                setItem(r_cube_data_unique, 0);  // no items floating on water, at least for now...
            }
        }

        // Glacier
        if (r_sampled_data.climate_sample == Climate::PolarIceCap && is_glacier && r_sampled_data.river_distance_sample < 20.0f) {
            r_chunk_material_status.chunk_is_all_air = false;
            if (r_world.world_parameters.world_materials.liquid_river == CubeId::FreshWater_Full) r_cube_id = CubeId::WaterIce;
            else if (r_world.world_parameters.world_materials.liquid_river == CubeId::Hydrocarbon_Full) r_cube_id = CubeId::DryIce;
        }

        // Caves
        if (solid_table[int(r_cube_data_unique.cube_id)]) {
            if (generateCave(cube_world_position, r_world)) {
                r_chunk_material_status.chunk_is_all_solid = false;
                r_cube_data_unique.cube_id = CubeId::Air;
                r_expose_if_air = false;
            }
        }
    }

    void applyItems(CubeState& r_cube_state, World& r_world, SampledData& r_sampled_data, bool at_surface, bool at_beach) {
        float hash_zone_3 = 0.2f;
        float hash_zone_4 = 0.03f;
        float rock_frequency = r_world.world_parameters.world_materials.rock_frequency * 0.5f + r_sampled_data.random_sample.noise_3 * r_world.world_parameters.world_materials.rock_frequency * 3.0f;
        float shell_frequency = r_world.world_parameters.world_materials.shell_frequency * 0.5f + r_sampled_data.random_sample.noise_3 * r_world.world_parameters.world_materials.shell_frequency * 3.0f;
        if (at_surface) {
            if (r_world.world_parameters.world_materials.has_rocks) {
                if (
                    r_sampled_data.random_sample.point_hash > hash_zone_3 - rock_frequency && 
                    r_sampled_data.random_sample.point_hash < hash_zone_3 + rock_frequency
                ) {
                    setItem(r_cube_state, 1);
                } 
            }
            if (at_beach && r_world.world_parameters.world_materials.has_shells) {
                if (
                    r_sampled_data.random_sample.point_hash > hash_zone_4 - shell_frequency && 
                    r_sampled_data.random_sample.point_hash < hash_zone_4 + shell_frequency
                ) {
                    setItem(r_cube_state, 2);
                } 
            }
        }
    }

    void applyExposure(float height_sample, float n_sample, AxisDirection world_face, CubeState& r_cube_state, World& r_world, bool& r_expose_if_air) {
        if (r_expose_if_air && r_cube_state.cube_id == CubeId::Air) {

            bool cube_in_polar_shadow = 
            r_world.world_parameters.polar_lighting == PolarLightingParameter::Sharp && 
            (world_face == AxisDirection::yPos || world_face == AxisDirection::yNeg) &&
            n_sample < (r_world.world_parameters.land_height_cubes + 20) * r_world.world_parameters.polar_lighting_altitude_fraction;
            
            if (cube_in_polar_shadow) setExposure(r_cube_state, false);
            else setExposure(r_cube_state, true);

        } else setExposure(r_cube_state, false);
    }

    void applyChunkCubeStates(ChunkId& chunk, SampledData& sampled_data, CubeState& r_cube_state, Vector3I& cube_world_position, ChunkMaterialStatus& r_chunk_material_status, World& r_world) {
        CubeId& r_cube_id = r_cube_state.cube_id;
        AxisDirection world_face = worldFace_From_PositionInWorld(cube_world_position);
        AxisDirection cube_direction = world_face;
        bool expose_if_air = true;

        CubeStateGeneration::applyCubeId(sampled_data, r_cube_id, r_world, r_cube_state, r_chunk_material_status, cube_world_position, expose_if_air);
        CubeStateGeneration::applyExposure(sampled_data.height_sample, sampled_data.n_sample, world_face, r_cube_state, r_world, expose_if_air);
        //applyItems(r_cube_state, r_world, sampled_data,)
        setDirection(r_cube_state, cube_direction);

        // Storage Layout (by half-byte, or every four bits):
        // 1.  Artificial Red Light
        // 2.  Artificial Green Light
        // 3.  Artificial Blue Light
        // 4.  Artificial Black Light
        // 5.  +X Natural Light
        // 6.  -X Natural Light
        // 7.  +Y Natural Light
        // 8.  -Y Natural Light
        // 9.  +Z Natural Light
        // 10. -Z Natural Light
        // 11. Ray Bool & Exposure Bool & Sloped Bool & Half Bool
        // 12. Cube Direction & EMPTY BOOL
        // 13. Item
        // 14. Item
        // 15. Cube Connectivity
        // 16. Cube Connectivity

    }

    void applyChunkCubeSlopes(ChunkAllCubeStates& r_chunk_all_cube_states, ChunkAllSampledData& r_chunk_all_sampled_data, ChunkId chunk) {
        for (int xi = 0; xi < CHUNK_SIZE; xi++) {
            for (int yi = 0; yi < CHUNK_SIZE; yi++) {
                for (int zi = 0; zi < CHUNK_SIZE; zi++) {
                    Vector3I chunk_cube_position = {xi, yi, zi};
                    SampledData& r_sampled_data = r_chunk_all_sampled_data.at(chunk_cube_position);
                    CubeState& r_cube_state = r_chunk_all_cube_states.at(chunk_cube_position);
                    setSlope(r_cube_state, false);

                    //std::cout << "1" << "\n";

                    //if (int(r_sampled_data.n_sample) != int(r_sampled_data.height_sample) + 1 && int(r_sampled_data.n_sample) != int(r_sampled_data.height_sample) + 2) continue;  // if not on the surface, skip this.
                    if (r_cube_state.cube_id != CubeId::Air) continue;

                    float hash_zone_5 = 0.46354f;
                    float slope_frequency = 0.2f;
                    float point_hash = r_sampled_data.random_sample.point_hash;

                    if (
                        point_hash > hash_zone_5 - slope_frequency && 
                        point_hash < hash_zone_5 + slope_frequency
                    ) {

                        // Pull Data
                        AxisDirection world_face = worldFace_From_PositionInWorld(cubePositionInWorld_From_CubePositionInChunk(chunk_cube_position, chunk));
                        AxisDirection above_axis_direction = world_face;
                        AxisDirection below_axis_direction = getOppositeAxisDirection(above_axis_direction);
                        Vector3I above_offset = getVector3I_From_AxisDirection(above_axis_direction);
                        Vector3I below_offset = getVector3I_From_AxisDirection(below_axis_direction);

                        // Early Exits
                        if (cubeIsOnChunkBorder(chunk_cube_position)) continue;  // ignore cubes on chunk border as to avoid index errors (this is overkill since not all on chunk border cases will cause issues with checking the below cube, but it's fine; wait, no it isn't overkill since we check all neighbors in the for loop)
                        Vector3I chunk_below_cube_position = chunk_cube_position + getVector3I_From_AxisDirection(below_axis_direction);  // should get no indexing error
                        CubeState& below_cube_state = r_chunk_all_cube_states.at(chunk_below_cube_position);
                        CubeId below_cube_id = below_cube_state.cube_id;
                        if (!solid_table[int(below_cube_id)] || getSlope(below_cube_state)) continue;  // skip if the below cube isn't solid or is a slope

                        // Iterate Neighbors

                        for (int i = 0; i < 6; i++) { 
                            // shuffle using the point hash to get random slope orientations rather than same neighbor check ordering each time
                            int j = i;
                            if (point_hash > 0.46354f + slope_frequency * 0.5f) j = (i + 2) % 6;
                            else if (point_hash < 0.46354f - slope_frequency * 0.5f) j = (i + 4) % 6;
                            
                            Vector3I neighbor_offset = NEIGHBORS_FACE[j];
                            if (neighbor_offset == above_offset || neighbor_offset == below_offset) continue;  // ignore above and below cubes
                            CubeId slope_cube_id = below_cube_id;
                            CubeState& r_neighbor_cube_state = r_chunk_all_cube_states.at(chunk_cube_position + neighbor_offset);
                            
                            // Apply Slope
                            if (solid_table[int(r_neighbor_cube_state.cube_id)] && !getSlope(r_neighbor_cube_state)) {
                                r_cube_state.cube_id = slope_cube_id;
                                setSlope(r_cube_state, true);
                                AxisDirection neighbor_axis_direction = getAxisDirection_From_Vector3I(neighbor_offset);
                                setSlopeOrientation(r_cube_state, getSlopeOrientation_From_AxisDirections(below_axis_direction, neighbor_axis_direction));
                            }
                        }

                    } else {
                        continue;
                    }
                }
            }
        }
    }

}

namespace StructureDetermination {

    void determineChunkStructures(ChunkId& chunk, SampledData& r_sampled_data, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkStructurePositionData& r_chunk_structure_position_data, Vector3I& cube_chunk_position, World& world) {

        CubeState& r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
        CubeId cube_id = r_cube_data_unique.cube_id;
        int sea_level = world.world_parameters.ocean_height_cubes;

        bool at_sea_level = int(r_sampled_data.n_sample) == sea_level;
        bool below_sea_level = int(r_sampled_data.n_sample) < sea_level;
        bool is_sea = int(r_sampled_data.n_sample) <= sea_level;

        bool below_surface = int(r_sampled_data.n_sample) < int(r_sampled_data.height_sample);
        bool at_surface = int(r_sampled_data.n_sample) == int(r_sampled_data.height_sample);
        bool on_surface = int(r_sampled_data.n_sample) == int(r_sampled_data.height_sample) + 1;
        bool above_sea = int(r_sampled_data.n_sample) > world.world_parameters.ocean_height_cubes;
        bool at_beach = r_sampled_data.height_sample / float(world.world_parameters.land_height_cubes) <= (float(world.world_parameters.ocean_height_cubes) + world.world_parameters.world_materials.beach_width) / float(world.world_parameters.land_height_cubes);

        bool in_river = r_sampled_data.river_distance_sample < 5.0f;
        bool on_slope = r_sampled_data.slope_sample > 0.98;
        int i = r_chunk_structure_position_data.structure_count;

        float threshold = 0.005f;
        switch (r_sampled_data.material_sample.topsoil) {
        case CubeId::PeatyDirt: threshold = 0.003f; break;
        case CubeId::LoamyDirt: threshold = 0.006f; break;
        case CubeId::SiltyDirt: threshold = 0.005f; break;
        case CubeId::SandyDirt: threshold = 0.0005f; break;
        default: break;
        }

        // Valid Position 
        if (on_surface && above_sea && i < CHUNK_MAX_STRUCTURE_COUNT - 1 && !at_beach && !in_river && !on_slope) {
            switch (r_sampled_data.climate_sample) {
            case Climate::ColdWetTemperate:
                if (r_sampled_data.random_sample.point_hash < threshold) {
                    r_chunk_structure_position_data.structures_ids[i] = StructureId::Struct_SpruceTree1_Id;
                    r_chunk_structure_position_data.structures_chunk_positions[i] = cube_chunk_position;
                    ++r_chunk_structure_position_data.structure_count;
                }
                else if (r_sampled_data.random_sample.point_hash > 1.0f - threshold) {
                    r_chunk_structure_position_data.structures_ids[i] = StructureId::Struct_SpruceTree2_Id;
                    r_chunk_structure_position_data.structures_chunk_positions[i] = cube_chunk_position;
                    ++r_chunk_structure_position_data.structure_count;
                }
                break;
            case Climate::ColdWetContinental:
                if (r_sampled_data.random_sample.point_hash < threshold) {
                    r_chunk_structure_position_data.structures_ids[i] = StructureId::Struct_Cypress1_Id;
                    r_chunk_structure_position_data.structures_chunk_positions[i] = cube_chunk_position;
                    ++r_chunk_structure_position_data.structure_count;
                }
                else if (r_sampled_data.random_sample.point_hash > 1.0f - threshold) {
                    r_chunk_structure_position_data.structures_ids[i] = StructureId::Struct_Cypress2_Id;
                    r_chunk_structure_position_data.structures_chunk_positions[i] = cube_chunk_position;
                    ++r_chunk_structure_position_data.structure_count;
                }
                break;
            case Climate::PolarTundra:
                if (r_sampled_data.random_sample.point_hash < threshold) {
                    r_chunk_structure_position_data.structures_ids[i] = StructureId::Struct_TundraShrub1_Id;
                    r_chunk_structure_position_data.structures_chunk_positions[i] = cube_chunk_position;
                    ++r_chunk_structure_position_data.structure_count;
                }
                break;
            default: break;
            }
        }
    }
}

namespace ChunkGeneration {

    bool chunkOnSurface(ChunkId& chunk, World& world) {
        Vector3I reference_corner_cube_position = chunk.value * CHUNK_SIZE;
        int threshold = world.world_parameters.mantle_radius_cubes - CHUNK_SIZE - 1;

        return (
            std::abs(reference_corner_cube_position.x) > threshold ||
            std::abs(reference_corner_cube_position.y) > threshold ||
            std::abs(reference_corner_cube_position.z) > threshold
        );
    }

    void generateUnderground(ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkId chunk, World& world) {
        for (int i = 0; i < CHUNK_SIZE; ++i) {
            for (int j = 0; j < CHUNK_SIZE; ++j) {
                for (int k = 0; k < CHUNK_SIZE; ++k) {
                    r_chunk_all_cube_data_unique.at(i, j, k).cube_id = world.world_parameters.world_materials.mantle;
                    //CubePositionInWorld cube_world_position = cubePositionInWorld_From_CubePositionInChunk(CubePositionInChunk{i, j, k}, chunk);
                    //generateStone(cube_world_position, r_chunk_all_cube_data_unique.at(i, j, k), world);
                }
            }
        }
    }

    SurfaceFields getCachedFields(Vector3I& sampled_values, SurfaceFields& r_surface_fields, World& r_world, std::map<Vector3I, SurfaceFields>& CoordinateCache, bool b_only) {
        Vector3I key = {sampled_values.x, sampled_values.y, sampled_values.z};

        if (CoordinateCache.find(key) != CoordinateCache.end()) {
            r_surface_fields = CoordinateCache[key];  // missing line; bug found by Claude Code
            return CoordinateCache[key];
        }

        if (b_only) generateSurface_B(sampled_values, r_world, r_surface_fields, false);
        else generateSurface(sampled_values, r_surface_fields, r_world);
        CoordinateCache[key] = r_surface_fields;

        return r_surface_fields;
    }

    float interpolationHelper(SampleGrid<float>& grid, float f_x, float f_y, float f_z, int sx_i0, int sy_i0, int sz_i0, int sx_i1, int sy_i1, int sz_i1) {
        float g000 = grid[sx_i0][sy_i0][sz_i0];
        float g100 = grid[sx_i1][sy_i0][sz_i0];
        float g010 = grid[sx_i0][sy_i1][sz_i0];
        float g110 = grid[sx_i1][sy_i1][sz_i0];
        float g001 = grid[sx_i0][sy_i0][sz_i1];
        float g101 = grid[sx_i1][sy_i0][sz_i1];
        float g011 = grid[sx_i0][sy_i1][sz_i1];
        float g111 = grid[sx_i1][sy_i1][sz_i1];

        float hx00 = g000 * (1.0 - f_x) + g100 * f_x;
        float hx10 = g010 * (1.0 - f_x) + g110 * f_x;
        float hx01 = g001 * (1.0 - f_x) + g101 * f_x;
        float hx11 = g011 * (1.0 - f_x) + g111 * f_x;

        float hy0 = hx00 * (1.0 - f_y) + hx10 * f_y;
        float hy1 = hx01 * (1.0 - f_y) + hx11 * f_y;

        return hy0 * (1.0 - f_z) + hy1 * f_z;
    }

    void generatChunkSurface(ChunkId& chunk, ChunkAllCubeStates& r_chunk_all_cube_data_unique, ChunkStructurePositionData& r_chunk_structure_position_data, World& world, ChunkCoordinateAxes& chunk_coord_axes, GlobalScreenData& g_screen_data) {
        bool use_slope = world.world_parameters.use_expensive_slope_calculation;
        std::map<Vector3I, SurfaceFields> CoordinateCache;  // Initialize Coordinate Cache For This Chunk
        
        // From Sampled Values Indices (i), Define Full Values Indices (j)
        std::vector<int> sampled_values_ids(sampled_length);
        for (int i = 0; i < sampled_length; ++i) {
            int j = i * NOISE_SAMPLE_STEP;
            if (j > CHUNK_SIZE - 1) j = CHUNK_SIZE - 1;
            sampled_values_ids[i] = j;
        }

        // Grids
        SampleGrid<float> height_grid{};
        SampleGrid<float> du_height_grid{};
        SampleGrid<float> dv_height_grid{};
        SampleGrid<float> cheap_slope_grid{};
        
        // Stepwise, Non-Interpolated Grids (needed for generateWorld_B, but don't need to be per point known, hopefully...)
        SampleGrid<PlateFields> plate_grid{};
        SampleGrid<ContinentFields> continent_grid{};

        // Interpolated because stepwise doens't look good
        SampleGrid<float> shadow_interior_grid{};
        SampleGrid<float> shadow_border_grid{};
        SampleGrid<float> land_grid{};
        SampleGrid<float> mountain_grid{};

        // Sample Noise & Interpolate
        for (int i_x = 0; i_x < sampled_length; ++i_x) {
            int j_x = sampled_values_ids[i_x];
            int x_cent = chunk_coord_axes.x_values[j_x];
            for (int i_y = 0; i_y < sampled_length; ++i_y) {
                int j_y = sampled_values_ids[i_y];
                int y_cent = chunk_coord_axes.y_values[j_y];
                for (int i_z = 0; i_z < sampled_length; ++i_z) {
                    int j_z = sampled_values_ids[i_z];
                    int z_cent = chunk_coord_axes.z_values[j_z];
                    
                    Vector3I sampled_values = mantleProjectedPositionInWorld_From_PositionInWorld(Vector3I{x_cent, y_cent, z_cent}, world);
                    
                    // height only for now, but will include all fields later
                    SurfaceFields surface_fields;
                    getCachedFields(sampled_values, surface_fields, world, CoordinateCache, false);
                    height_grid[i_x][i_y][i_z] = surface_fields.height_field;
                    plate_grid[i_x][i_y][i_z] = surface_fields.plate_fields;
                    continent_grid[i_x][i_y][i_z] = surface_fields.continent_fields;
                    cheap_slope_grid[i_x][i_y][i_z] = surface_fields.erosion_fields.slope_field;
                    shadow_interior_grid[i_x][i_y][i_z] = surface_fields.continent_fields.shadow_interior_field;
                    shadow_border_grid[i_x][i_y][i_z] = surface_fields.continent_fields.shadow_border_field;
                    land_grid[i_x][i_y][i_z] = surface_fields.continent_fields.land_field;
                    mountain_grid[i_x][i_y][i_z] = surface_fields.continent_fields.mountains_field;

                    if (use_slope) {
                        int a_x = std::abs(sampled_values.x);
                        int a_y = std::abs(sampled_values.y);
                        int a_z = std::abs(sampled_values.z);

                        int du_x_cent = x_cent;
                        int du_y_cent = y_cent;
                        int du_z_cent = z_cent;
                        int dv_x_cent = x_cent;
                        int dv_y_cent = y_cent;
                        int dv_z_cent = z_cent;
                        if (a_x >= a_y && a_x >= a_z) {
                            du_z_cent = z_cent + 1;
                            dv_y_cent = y_cent + 1;
                        } else if (a_y >= a_x && a_y >= a_z) {
                            du_z_cent = z_cent + 1;
                            dv_x_cent = x_cent + 1;
                        } else {
                            du_x_cent = x_cent + 1;
                            dv_y_cent = y_cent + 1;
                        }
                        float height = height_grid[i_x][i_y][i_z];
                        Vector3I du_sampled_values = mantleProjectedPositionInWorld_From_PositionInWorld(Vector3I{du_x_cent, du_y_cent, du_z_cent}, world);
                        Vector3I dv_sampled_values = mantleProjectedPositionInWorld_From_PositionInWorld(Vector3I{dv_x_cent, dv_y_cent, dv_z_cent}, world);

                        SurfaceFields surface_fields_du;
                        getCachedFields(du_sampled_values, surface_fields_du, world, CoordinateCache, false);
                        float du_height = surface_fields_du.height_field;

                        SurfaceFields surface_fields_dv;
                        getCachedFields(dv_sampled_values, surface_fields_dv, world, CoordinateCache, false);
                        float dv_height = surface_fields_dv.height_field;

                        du_height_grid[i_x][i_y][i_z] = std::abs(du_height - height);
                        dv_height_grid[i_x][i_y][i_z] = std::abs(dv_height - height);
                    }
                }
            }
        }
        std::vector<int> s0(CHUNK_SIZE);
        std::vector<int> s1(CHUNK_SIZE);
        std::vector<float> f(CHUNK_SIZE); 

        if (sampled_length == 1) {
            std::fill(s0.begin(), s0.end(), 0);
            std::fill(s1.begin(), s1.end(), 0);
            std::fill(f.begin(), f.end(), 0.0); 
        } else {
            for (int i = 0; i < CHUNK_SIZE; ++i) {
                int s = i / NOISE_SAMPLE_STEP;
                if (s >= sampled_length - 1) s = sampled_length - 2;
                int s_next = s + 1;
                int i0 = sampled_values_ids[s];
                int i1 = sampled_values_ids[s_next];
                s0[i] = s;
                s1[i] = s_next;
                if (i1 != i0) f[i] = static_cast<float>(i - i0) / static_cast<float>(i1 - i0);
            }
        }

        ChunkMaterialStatus chunk_material_status;
        ChunkAllSampledData chunk_all_sampled_data;

        for (int i_x = 0; i_x < CHUNK_SIZE; ++i_x) {
            int x_cent = chunk_coord_axes.x_values[i_x];
            int sx_i0 = s0[i_x];
            int sx_i1 = s1[i_x];
            float f_x = f[i_x];
            for (int i_y = 0; i_y < CHUNK_SIZE; ++i_y) {
                int y_cent = chunk_coord_axes.y_values[i_y];
                int sy_i0 = s0[i_y];
                int sy_i1 = s1[i_y];
                float f_y = f[i_y];
                for (int i_z = 0; i_z < CHUNK_SIZE; ++i_z) {
                    int z_cent = chunk_coord_axes.z_values[i_z];
                    int sz_i0 = s0[i_z];
                    int sz_i1 = s1[i_z];
                    float f_z = f[i_z];
                    
                    // True Interpolation (floats)
                    float du_height_sample;
                    float dv_height_sample;
                    float n_sample = std::max({std::abs(x_cent), std::abs(y_cent), std::abs(z_cent)}) - world.world_parameters.mantle_radius_cubes;
                    float height_sample = interpolationHelper(height_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);
                    float slope_sample = 0.0f;
                    if (use_slope) {
                        du_height_sample = interpolationHelper(du_height_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);
                        dv_height_sample = interpolationHelper(dv_height_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);
                        slope_sample = std::abs(du_height_sample) + std::abs(dv_height_sample);
                    } else {
                        slope_sample = interpolationHelper(cheap_slope_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);
                    }
                    float shadow_interior_sample = interpolationHelper(shadow_interior_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);
                    float shadow_border_sample = interpolationHelper(shadow_border_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);
                    float land_sample = interpolationHelper(land_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);
                    float mountain_sample = interpolationHelper(mountain_grid, f_x, f_y, f_z, sx_i0, sy_i0, sz_i0, sx_i1, sy_i1, sz_i1);

                    // Not Interpolated, Stepwise (because they aren't floats)
                    PlateFields plate_sample = plate_grid[sx_i0][sy_i0][sz_i0];
                    ContinentFields continent_sample = continent_grid[sx_i0][sy_i0][sz_i0];

                    SurfaceFields surface_fields_b;
                    surface_fields_b.height_field = height_sample;
                    surface_fields_b.plate_fields = plate_sample;
                    surface_fields_b.continent_fields = continent_sample;
                    surface_fields_b.continent_fields.shadow_interior_field = shadow_interior_sample;
                    surface_fields_b.continent_fields.shadow_border_field = shadow_border_sample;
                    surface_fields_b.continent_fields.land_field = land_sample;
                    surface_fields_b.continent_fields.mountains_field = mountain_sample;

                    Vector3I surface_point = mantleProjectedPositionInWorld_From_PositionInWorld(Vector3I{x_cent, y_cent, z_cent}, world);
                    getCachedFields(surface_point, surface_fields_b, world, CoordinateCache, true);

                    SampledData sampled_data = {

                        // Interpolated
                        .n_sample = n_sample,
                        .height_sample = height_sample,
                        .du_height_sample = du_height_sample,
                        .dv_height_sample = dv_height_sample,
                        .slope_sample = slope_sample,

                        // Per-Point
                        /* .material_sample = surface_fields_b.material_fields, */  // Line removed by Claude Code. (Entry 46) (moved below .climate_fields, its declaration order)
                        .climate_sample = surface_fields_b.climate_fields.climate_field,
                        .climate_fields = surface_fields_b.climate_fields,
                        .material_sample = surface_fields_b.material_fields,  // Line significantly edited by Claude Code. (Entry 46) (moved: GCC requires designators in declaration order)
                        .river_distance_sample = surface_fields_b.river_fields.river_distance_field,
                        .hotspot_sample = surface_fields_b.continent_fields.hotspot_field,
                        .random_sample = surface_fields_b.random_fields,
                    };

                    // Apply Chunk Materials (CubeId) And Some States (Exposure, Items, Direction)
                    Vector3I cube_chunk_position = {i_x, i_y, i_z};
                    chunk_all_sampled_data.at(cube_chunk_position) = sampled_data;  // fill this for use in applyChunkCubeSlopes()
                    CubeState& r_cube_data_unique = r_chunk_all_cube_data_unique.at(cube_chunk_position);
                    Vector3I cube_world_position = cubePositionInWorld_From_CubePositionInChunk(cube_chunk_position, chunk);
                    CubeStateGeneration::applyChunkCubeStates(chunk, sampled_data, r_cube_data_unique, cube_world_position, chunk_material_status, world);

                    // Determine Chunk Structures
                    StructureDetermination::determineChunkStructures(chunk, sampled_data, r_chunk_all_cube_data_unique, r_chunk_structure_position_data, cube_chunk_position, world);
                }
            }
        }

        // Chunk All Air? Cache In Order To Avoid Meshing It's Above Neighbors
        if (chunk_material_status.chunk_is_all_air) {
            AxisDirection world_face_approximate = worldFace_From_PositionInWorld(chunk.value * CHUNK_SIZE);  // won't work well at world edges, but that is fine.
            switch (world_face_approximate) {
            case AxisDirection::xPos: world.world_state.ChunkUV_To_ChunkN_Map_xPos[Vector2I{chunk.value.y, chunk.value.z}] = chunk.value.x; break;
            case AxisDirection::xNeg: world.world_state.ChunkUV_To_ChunkN_Map_xNeg[Vector2I{chunk.value.y, chunk.value.z}] = chunk.value.x; break;
            case AxisDirection::yPos: world.world_state.ChunkUV_To_ChunkN_Map_yPos[Vector2I{chunk.value.x, chunk.value.z}] = chunk.value.y; break;
            case AxisDirection::yNeg: world.world_state.ChunkUV_To_ChunkN_Map_yNeg[Vector2I{chunk.value.x, chunk.value.z}] = chunk.value.y; break;
            case AxisDirection::zPos: world.world_state.ChunkUV_To_ChunkN_Map_zPos[Vector2I{chunk.value.x, chunk.value.y}] = chunk.value.z; break;
            case AxisDirection::zNeg: world.world_state.ChunkUV_To_ChunkN_Map_zNeg[Vector2I{chunk.value.x, chunk.value.y}] = chunk.value.z; break;
            default: break;
            }
        
        // Heterogenous Chunk? This Chunk Needs Meshing And Lighting
        } else if (!chunk_material_status.chunk_is_all_air && !chunk_material_status.chunk_is_all_solid) {
            if (g_screen_data.generate_slopes) CubeStateGeneration::applyChunkCubeSlopes(r_chunk_all_cube_data_unique, chunk_all_sampled_data, chunk);
            world.world_state.chunk_needs_meshing.insert(chunk);
        }
    }

}

GeneratedChunk generateChunk(ChunkId& chunk, World& world, ChunkCoordinateAxes& chunk_coord_axes, GlobalScreenData& g_screen_data) {
    GeneratedChunk generated;

    if (ChunkGeneration::chunkOnSurface(chunk, world)) ChunkGeneration::generatChunkSurface(chunk, generated.cubes, generated.structures, world, chunk_coord_axes, g_screen_data);
    else ChunkGeneration::generateUnderground(generated.cubes, chunk, world);

    return generated;
}

CubeId generateCube(SampledData& r_sampled_data, CubeId& r_cube_id, World& r_world, CubeState& r_cube_data_unique, ChunkMaterialStatus& r_chunk_material_status, Vector3I cube_world_position, bool& r_expose_if_air) {
    CubeStateGeneration::applyCubeId(r_sampled_data, r_cube_id, r_world, r_cube_data_unique, r_chunk_material_status, cube_world_position, r_expose_if_air);
    return r_cube_id;
}
