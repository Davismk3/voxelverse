#include "world_start.hpp"

namespace WorldImage {

    Vector3I getPixelColor(Vector2I pixel_position, World& r_world, GlobalScreenData& g_screen_data) {
        float factor = float(r_world.world_parameters.mantle_radius_cubes * 2) / 100.0f;
        Vector3I surface_position = {int(factor * pixel_position.u), int(factor * pixel_position.v), r_world.world_parameters.mantle_radius_cubes};
        Vector3I world_position = positionInWorld_From_SurfacePositionInWorld(surface_position);

        SurfaceFields surface_fields;
        if (g_screen_data.lod_quality == LODQuality::VeryHigh || g_screen_data.lod_quality == LODQuality::High) { 
            generateSurface(world_position, surface_fields, r_world);
        } else {
            generateSurface_LOD_LowQuality(world_position, surface_fields, r_world);
        }
        
        int u_sector = (int(surface_position.x) - 1) / (int(surface_position.z) * 2) + 1;  // result is either 1,2,3,4
        int v_sector = (int(surface_position.y) - 1) / (int(surface_position.z) * 2) + 1;  // result is either 1,2,3

        bool is_on_world = true;

        Vector3I pixel_color = {0, 0, 0};

        // Pixel Is/Isn't On World
        if (v_sector == 1 || v_sector == 3) {
            if (u_sector == 1 || u_sector == 3 || u_sector == 4) {
                is_on_world = false;
            }
        }

        float slope_sample = surface_fields.erosion_fields.slope_field;
        if (g_screen_data.lod_quality == LODQuality::VeryHigh) {
            // --- this block was written by Claude Code, implemented by Michael ---
            if (r_world.world_parameters.use_expensive_slope_calculation) {
                Vector3I du_surface_position = surface_position; du_surface_position.x += 1;
                Vector3I dv_surface_position = surface_position; dv_surface_position.y += 1;

                SurfaceFields du_fields, dv_fields;
                generateSurface(positionInWorld_From_SurfacePositionInWorld(du_surface_position), du_fields, r_world);
                generateSurface(positionInWorld_From_SurfacePositionInWorld(dv_surface_position), dv_fields, r_world);

                slope_sample = std::abs(du_fields.height_field - surface_fields.height_field) + std::abs(dv_fields.height_field - surface_fields.height_field);
            }
        }
        // ---

        SampledData sampled_data = {

            // Interpolated
            .n_sample = surface_fields.height_field,
            .height_sample = surface_fields.height_field,
            .du_height_sample = 0.0f,
            .dv_height_sample = 0.0f,
            .slope_sample = slope_sample,

            // Per-Point
            /* .material_sample = surface_fields.material_fields, */  // Line removed by Claude Code. (Entry 46) (moved below .climate_fields, its declaration order)
            .climate_sample = surface_fields.climate_fields.climate_field,
            .climate_fields = surface_fields.climate_fields,
            .material_sample = surface_fields.material_fields,  // Line significantly edited by Claude Code. (Entry 46) (moved: GCC requires designators in declaration order)
            .river_distance_sample = surface_fields.river_fields.river_distance_field,
            .hotspot_sample = surface_fields.continent_fields.hotspot_field,
            .random_sample = surface_fields.random_fields,
        };

        CubeId exposed_cube_id = surface_fields.material_fields.topsoil;
        CubeState cube_state_placeholder;
        ChunkMaterialStatus chunk_material_status_placeholder;
        bool expose_if_air_placeholder = true;
        exposed_cube_id = generateCube(sampled_data, exposed_cube_id, r_world, cube_state_placeholder, chunk_material_status_placeholder, {0, 0, 0}, expose_if_air_placeholder);


        // Redundancies ---
        bool on_land = false;
        if (surface_fields.height_field <= r_world.world_parameters.ocean_height_cubes) {
            exposed_cube_id = r_world.world_parameters.world_materials.liquid_ocean;
            if (sampled_data.climate_sample == Climate::PolarIceCap || sampled_data.climate_sample == Climate::PolarDesert) exposed_cube_id = r_world.world_parameters.world_materials.liquid_frozen;
        } else {
            on_land = true;
        }
        bool polar_bool = sampled_data.height_sample < r_world.world_parameters.land_height_cubes * r_world.world_parameters.world_materials.polar_altitude_edge && sampled_data.climate_fields.lattitude_field * 90.0f > r_world.world_parameters.world_materials.polar_latitude_edge;
        if (r_world.world_parameters.climate_parameters.climate_set == ClimateSet::EarthClimates && surface_fields.height_field > r_world.world_parameters.ocean_height_cubes) {
            if (sampled_data.climate_sample == Climate::PolarIceCap) exposed_cube_id = r_world.world_parameters.world_materials.cover_polar_1;
        } else if (r_world.world_parameters.world_materials.use_cover_polar && polar_bool) {
            exposed_cube_id = r_world.world_parameters.world_materials.cover_polar_1;
        }
        // ---

        if (CubeId_To_AverageColor_Map.find(exposed_cube_id) == CubeId_To_AverageColor_Map.end()) pixel_color = {100, 100, 100};
        else pixel_color = CubeId_To_AverageColor_Map.at(exposed_cube_id);

        if (on_land) {
            float altitude = 0.7f + 0.4f * surface_fields.height_field / r_world.world_parameters.land_height_cubes;
            pixel_color.x = std::min(int(float(pixel_color.x) * altitude), 255);
            pixel_color.y = std::min(int(float(pixel_color.y) * altitude), 255);
            pixel_color.z = std::min(int(float(pixel_color.z) * altitude), 255);
        }

        AxisDirection world_face = worldFace_From_PositionInWorld(world_position);
        if (r_world.world_parameters.polar_lighting == PolarLightingParameter::Sharp && (world_face == AxisDirection::yPos || world_face == AxisDirection::yNeg)) {
            bool exposure_boolean = sampled_data.height_sample > r_world.world_parameters.land_height_cubes * r_world.world_parameters.polar_lighting_altitude_fraction && sampled_data.n_sample > (r_world.world_parameters.land_height_cubes + 10) * r_world.world_parameters.polar_lighting_altitude_fraction;
            if (!exposure_boolean && exposed_cube_id != CubeId::Lava_Full) {
                float shadow = 0.25f;
                float polar_position = polarPositionInWorld_From_PositionInWorld(world_position);
                if (abs(polar_position) < 0.55) shadow = 0.5f;
                if (abs(polar_position) < 0.525) shadow = 0.75f;
                pixel_color.x = int(float(pixel_color.x) * shadow);
                pixel_color.y = int(float(pixel_color.y) * shadow);
                pixel_color.z = int(float(pixel_color.z) * shadow);
            }
        }



        //int max_noise_range = 50;
        //pixel_color = pixel_color + int(surface_fields.random_fields.noise_3 * 2.0f - 1.0f) * max_noise_range;
        //pixel_color = {100, 100, 100};

        return pixel_color;
    }

    void createAndSaveLODImage(World& r_world, GlobalScreenData& g_screen_data) {
        ensureLodDirectoryExists();
        const std::string path = pathLOD(r_world.world_parameters.name).string();
        int lod_width = 100 * 4;
        int lod_height = 100 * 3;
        int channels = 4;

        std::vector<uint8_t> rbga;

        // Iterate Over Each Pixel
        for (int i = 0; i < lod_width * lod_height; ++i) {
            int pixel_u = i % lod_width + 1;
            int pixel_v = i / lod_width + 1;

            Vector3I pixel_color = getPixelColor(Vector2I{pixel_u, pixel_v}, r_world, g_screen_data);

            rbga.push_back(pixel_color.x); // red
            rbga.push_back(pixel_color.y); // green
            rbga.push_back(pixel_color.z); // blue
            rbga.push_back(255); // alpha
        }

        // Save The PNG
        savePNG(path, lod_width, lod_height, rbga);
    }
}

namespace WorldMesh {

    void appendWorldLODPrimitive(World& r_world, Mesh& r_mesh, float mesh_radius, Vector2F var1, Vector2F var2, Vector2F var3, Vector2F var4, AxisDirection world_face, bool is_atmosphere = false, bool lod_of_lod = false) {
        Vector3F level_origin = {0.0f, 0.0f, 0.0f};
        Primitive primitive;
        uint8_t light = r_world.world_parameters.light_emission_level;
        setPrimitive_NaturalLight_One(primitive, light, AxisDirection::xPos);
        setPrimitive_NaturalLight_One(primitive, light, AxisDirection::xNeg);
        setPrimitive_NaturalLight_One(primitive, light, AxisDirection::yPos);
        setPrimitive_NaturalLight_One(primitive, light, AxisDirection::yNeg);
        setPrimitive_NaturalLight_One(primitive, light, AxisDirection::zPos);
        setPrimitive_NaturalLight_One(primitive, light, AxisDirection::zNeg);

        Vertex v1;
        Vertex v2;
        Vertex v3;
        Vertex v4;
        
        switch (world_face) {
        case AxisDirection::xPos:
            v1 = {level_origin.x + mesh_radius, level_origin.y - mesh_radius, level_origin.z - mesh_radius, var1.u, var1.v};
            v2 = {level_origin.x + mesh_radius, level_origin.y + mesh_radius, level_origin.z - mesh_radius, var2.u, var2.v};
            v3 = {level_origin.x + mesh_radius, level_origin.y + mesh_radius, level_origin.z + mesh_radius, var3.u, var3.v};
            v4 = {level_origin.x + mesh_radius, level_origin.y - mesh_radius, level_origin.z + mesh_radius, var4.u, var4.v};

            if (r_world.world_parameters.has_clouds && (lod_of_lod || is_atmosphere)) {
                setVertex_OverlayUVsIndices(v1, 3, 14);
                setVertex_OverlayUVsIndices(v2, 3, 15);
                setVertex_OverlayUVsIndices(v3, 2, 15);
                setVertex_OverlayUVsIndices(v4, 2, 14);
            }

            primitive = quadrilateralPrimitive(v1, v2, v3, v4);
            
            if (!is_atmosphere) setPrimitive_NaturalLight_One(primitive, MAX_LIGHTING_LEVEL, AxisDirection::xPos);
            break;
        case AxisDirection::xNeg:
            v1 = {level_origin.x - mesh_radius, level_origin.y - mesh_radius, level_origin.z - mesh_radius, var1.u, var1.v};
            v2 = {level_origin.x - mesh_radius, level_origin.y - mesh_radius, level_origin.z + mesh_radius, var2.u, var2.v};
            v3 = {level_origin.x - mesh_radius, level_origin.y + mesh_radius, level_origin.z + mesh_radius, var3.u, var3.v};
            v4 = {level_origin.x - mesh_radius, level_origin.y + mesh_radius, level_origin.z - mesh_radius, var4.u, var4.v};

            if (r_world.world_parameters.has_clouds && (lod_of_lod || is_atmosphere)) {
                setVertex_OverlayUVsIndices(v1, 3, 14);
                setVertex_OverlayUVsIndices(v2, 3, 15);
                setVertex_OverlayUVsIndices(v3, 2, 15);
                setVertex_OverlayUVsIndices(v4, 2, 14);
            }

            primitive = quadrilateralPrimitive(v1, v2, v3, v4);

            if (!is_atmosphere) setPrimitive_NaturalLight_One(primitive, MAX_LIGHTING_LEVEL, AxisDirection::xNeg);  // Line recommended by Claude Code, implemented by Michael. (Entry 19)
            break;
        case AxisDirection::yPos:
            v1 = {level_origin.x - mesh_radius, level_origin.y + mesh_radius, level_origin.z - mesh_radius, var1.u, var1.v};
            v2 = {level_origin.x - mesh_radius, level_origin.y + mesh_radius, level_origin.z + mesh_radius, var2.u, var2.v};
            v3 = {level_origin.x + mesh_radius, level_origin.y + mesh_radius, level_origin.z + mesh_radius, var3.u, var3.v};
            v4 = {level_origin.x + mesh_radius, level_origin.y + mesh_radius, level_origin.z - mesh_radius, var4.u, var4.v};

            if (r_world.world_parameters.has_clouds && (lod_of_lod || is_atmosphere)) {
                setVertex_OverlayUVsIndices(v1, 3, 14);
                setVertex_OverlayUVsIndices(v2, 3, 15);
                setVertex_OverlayUVsIndices(v3, 2, 15);
                setVertex_OverlayUVsIndices(v4, 2, 14);
            }

            primitive = quadrilateralPrimitive(v1, v2, v3, v4);

            if (!is_atmosphere) setPrimitive_NaturalLight_One(primitive, MAX_LIGHTING_LEVEL, AxisDirection::yPos);
            break;
        case AxisDirection::yNeg:
            v1 = {level_origin.x - mesh_radius, level_origin.y - mesh_radius, level_origin.z - mesh_radius, var1.u, var1.v};
            v2 = {level_origin.x + mesh_radius, level_origin.y - mesh_radius, level_origin.z - mesh_radius, var2.u, var2.v};
            v3 = {level_origin.x + mesh_radius, level_origin.y - mesh_radius, level_origin.z + mesh_radius, var3.u, var3.v};
            v4 = {level_origin.x - mesh_radius, level_origin.y - mesh_radius, level_origin.z + mesh_radius, var4.u, var4.v};

            if (r_world.world_parameters.has_clouds && (lod_of_lod || is_atmosphere)) {
                setVertex_OverlayUVsIndices(v1, 3, 14);
                setVertex_OverlayUVsIndices(v2, 3, 15);
                setVertex_OverlayUVsIndices(v3, 2, 15);
                setVertex_OverlayUVsIndices(v4, 2, 14);
            }

            primitive = quadrilateralPrimitive(v1, v2, v3, v4);

            if (!is_atmosphere) setPrimitive_NaturalLight_One(primitive, MAX_LIGHTING_LEVEL, AxisDirection::yNeg);
            break;
        case AxisDirection::zPos:
            v1 = {level_origin.x - mesh_radius, level_origin.y - mesh_radius, level_origin.z + mesh_radius, var1.u, var1.v};
            v2 = {level_origin.x + mesh_radius, level_origin.y - mesh_radius, level_origin.z + mesh_radius, var2.u, var2.v};
            v3 = {level_origin.x + mesh_radius, level_origin.y + mesh_radius, level_origin.z + mesh_radius, var3.u, var3.v};
            v4 = {level_origin.x - mesh_radius, level_origin.y + mesh_radius, level_origin.z + mesh_radius, var4.u, var4.v};

            if (r_world.world_parameters.has_clouds && (lod_of_lod || is_atmosphere)) {
                setVertex_OverlayUVsIndices(v1, 3, 14);
                setVertex_OverlayUVsIndices(v2, 3, 15);
                setVertex_OverlayUVsIndices(v3, 2, 15);
                setVertex_OverlayUVsIndices(v4, 2, 14);
            }
 
            primitive = quadrilateralPrimitive(v1, v2, v3, v4);

            if (!is_atmosphere) setPrimitive_NaturalLight_One(primitive, MAX_LIGHTING_LEVEL, AxisDirection::zPos);
            break;
        case AxisDirection::zNeg:
            v1 = {level_origin.x - mesh_radius, level_origin.y - mesh_radius, level_origin.z - mesh_radius, var1.u, var1.v};
            v2 = {level_origin.x - mesh_radius, level_origin.y + mesh_radius, level_origin.z - mesh_radius, var2.u, var2.v};
            v3 = {level_origin.x + mesh_radius, level_origin.y + mesh_radius, level_origin.z - mesh_radius, var3.u, var3.v};
            v4 = {level_origin.x + mesh_radius, level_origin.y - mesh_radius, level_origin.z - mesh_radius, var4.u, var4.v};

            if (r_world.world_parameters.has_clouds && (lod_of_lod || is_atmosphere)) {
                setVertex_OverlayUVsIndices(v1, 3, 14);
                setVertex_OverlayUVsIndices(v2, 3, 15);
                setVertex_OverlayUVsIndices(v3, 2, 15);
                setVertex_OverlayUVsIndices(v4, 2, 14);
            }

            primitive = quadrilateralPrimitive(v1, v2, v3, v4);

            if (!is_atmosphere) setPrimitive_NaturalLight_One(primitive, MAX_LIGHTING_LEVEL, AxisDirection::zNeg);
            break;
        default: break;
        }
 
        setPrimitive_WorldFace(primitive, world_face);
        if (is_atmosphere) {
            if (r_world.world_parameters.atmosphere != WorldLOD::Procedural) {
                /*setPrimitive_ArtificialLight(
                    primitive,
                    int(MAX_LIGHTING_LEVEL), 
                    int(MAX_LIGHTING_LEVEL), 
                    int(MAX_LIGHTING_LEVEL)
                );*/
                setPrimitive_ArtificialLight(
                    primitive, 
                    int(r_world.world_parameters.natural_lighting_color.x * 10.0f), 
                    int(r_world.world_parameters.natural_lighting_color.y * 10.0f), 
                    int(r_world.world_parameters.natural_lighting_color.z * 10.0f)
                );
            } else {
                setPrimitive_ArtificialLight(
                    primitive,
                    int(r_world.world_parameters.atmosphere_lod_color.x * 10.0f), 
                    int(r_world.world_parameters.atmosphere_lod_color.y * 10.0f), 
                    int(r_world.world_parameters.atmosphere_lod_color.z * 10.0f)
                );
            }
        } else {
            setPrimitive_ArtificialLight(
                primitive,
                int(r_world.world_parameters.light_emission_level * r_world.world_parameters.lod_tint.x),
                int(r_world.world_parameters.light_emission_level * r_world.world_parameters.lod_tint.y), 
                int(r_world.world_parameters.light_emission_level * r_world.world_parameters.lod_tint.z)
            );
        }
        
        setPrimitive_NaturalLight_AffectedBy(primitive, true);

        r_mesh.meshAppendPrimitives(primitive);
    };
}

LODuvs getLODUVs(WorldLOD world_lod_preset) {
    int texture_index = static_cast<int>(world_lod_preset);
    int tiles_per_row = 16;
    Vector2I lod_texture_uv = {texture_index % tiles_per_row, texture_index / tiles_per_row};

    float u0 = lod_texture_uv.u * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float v0 = 1.0f - lod_texture_uv.v * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float u1 = (lod_texture_uv.u + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float v1 = 1.0f - (lod_texture_uv.v + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);

    if (world_lod_preset == WorldLOD::Galaxy) {
        u0 = 0.0f;
        v0 = 22.0f / float(ATLAS_RESOLUTION);
        u1 = 22.0f / float(ATLAS_RESOLUTION);
        v1 = 0.0f;
    }

    return LODuvs{
        .a = {u1, v1},
        .b = {u1, v0},
        .c = {u0, v0},
        .d = {u0, v1},
    };
}

void initializeWorldMeshes(World& r_world, bool lod_of_lod) {
    Vector3F level_origin = {0.0f, 0.0f, 0.0f};

    Vector2F a = {2.0f / 4.0f, 1.0f / 3.0f};
    Vector2F b = {2.0f / 4.0f, 2.0f / 3.0f};
    Vector2F c = {1.0f / 4.0f, 2.0f / 3.0f};
    Vector2F d = {1.0f / 4.0f, 1.0f / 3.0f};
    Vector2F e = {0.0f, 1.0f / 3.0f};
    Vector2F f = {0.0f, 2.0f / 3.0f};
    Vector2F g = {1.0f / 4.0f, 0.0f};
    Vector2F h = {2.0f / 4.0f, 0.0f};
    Vector2F I = {1.0f / 4.0f, 1.0f};
    Vector2F j = {2.0f / 4.0f, 1.0f};
    Vector2F k = {3.0f / 4.0f, 1.0f / 3.0f};
    Vector2F l = {3.0f / 4.0f, 2.0f / 3.0f};
    Vector2F m = {1.0, 1.0f / 3.0f};
    Vector2F n = {1.0f, 2.0f / 3.0f};

    float LOD_radius = r_world.world_parameters.mantle_radius_cubes + r_world.world_parameters.ocean_height_cubes + 0.5f;
    float LOD_atmosphere_radius = r_world.world_parameters.mantle_radius_cubes + r_world.world_parameters.atmosphere_height_cubes;

    // LOD Uses World Atlas Texture 
    if (r_world.world_parameters.lod != WorldLOD::Procedural) {
        LODuvs lod_uvs = getLODUVs(r_world.world_parameters.lod); // WorldLODPreset_To_LODuvs_Map.at(world.world_parameters.world_lod);
        
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::xPos, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::xNeg, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::yPos, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::yNeg, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::zPos, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::zNeg, false, lod_of_lod);
    }
    
    // LOD Uses Procedural Net Texture
    else {
        r_world.world_texture.textureLoad(pathLOD(r_world.world_parameters.name).string());

        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, a, b, c, d, AxisDirection::xPos, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, k, m, n, l, AxisDirection::xNeg, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, j, I, c, b, AxisDirection::yPos, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, h, a, d, g, AxisDirection::yNeg, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, e, d, c, f, AxisDirection::zPos, false, lod_of_lod);
        WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.world_lod_mesh, LOD_radius, k, l, b, a, AxisDirection::zNeg, false, lod_of_lod);
    }

    // World Atmosphere
    if (r_world.world_parameters.atmosphere_thickness > 0.0001f) {
        if (r_world.world_parameters.atmosphere != WorldLOD::Procedural) {
            LODuvs lod_uvs = getLODUVs(r_world.world_parameters.atmosphere);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::xPos, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::xNeg, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::yPos, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::yNeg, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::zPos, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, lod_uvs.a, lod_uvs.b, lod_uvs.c, lod_uvs.d, AxisDirection::zNeg, true);
        } else {
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, a, b, c, d, AxisDirection::xPos, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, k, m, n, l, AxisDirection::xNeg, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, j, I, c, b, AxisDirection::yPos, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, h, a, d, g, AxisDirection::yNeg, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, e, d, c, f, AxisDirection::zPos, true);
            WorldMesh::appendWorldLODPrimitive(r_world, r_world.world_meshes.atmosphere_lod_mesh, LOD_atmosphere_radius, k, l, b, a, AxisDirection::zNeg, true);
        }
    }

    // World Rings 
    if (r_world.world_parameters.has_rings) {
        LODuvs lod_uvs = getLODUVs(WorldLOD::Rings);

        Vector2F var1 = lod_uvs.a;
        Vector2F var2 = lod_uvs.b;
        Vector2F var3 = lod_uvs.c;
        Vector2F var4 = lod_uvs.d;

        float ring_radius = LOD_radius * 3.0f;
        Primitive primitive = quadrilateralPrimitive(
            {level_origin.x - ring_radius, level_origin.y, level_origin.z - ring_radius, var1.u, var1.v},
            {level_origin.x - ring_radius, level_origin.y, level_origin.z + ring_radius, var2.u, var2.v},
            {level_origin.x + ring_radius, level_origin.y, level_origin.z + ring_radius, var3.u, var3.v},
            {level_origin.x + ring_radius, level_origin.y, level_origin.z - ring_radius, var4.u, var4.v}
        );

        setPrimitive_ArtificialLight(
            primitive,
            MAX_LIGHTING_LEVEL,
            MAX_LIGHTING_LEVEL, 
            MAX_LIGHTING_LEVEL
        );
        setPrimitive_NaturalLight_AffectedBy(primitive, false);
        r_world.world_meshes.rings_lod_mesh.meshAppendPrimitives(primitive);
    }

    // Upload 
    r_world.world_meshes.world_lod_mesh.meshUpload();
    r_world.world_meshes.atmosphere_lod_mesh.meshUpload();
    r_world.world_meshes.rings_lod_mesh.meshUpload();
}

void startWorld(World& r_world, GlobalScreenData& g_screen_data) {
    r_world.world_state.plate_centers_list = getWorldPlateCentersList(r_world);  // all worlds get them, may be useful later for generating monoliths?
    
    WorldImage::createAndSaveLODImage(r_world, g_screen_data);
    initializeWorldMeshes(r_world);
}
