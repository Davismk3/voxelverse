#include "level_render.hpp"

namespace Initialize {

    void initializeShaders(SimulationShaders& r_shaders) {
        r_shaders.basic_shader.shaderInitialize("engine/engine_assets/shaders/basic.vert", "engine/engine_assets/shaders/basic.frag");
        r_shaders.voxelverse_shader.shaderInitialize("app/app_assets/shaders/voxelverse.vert", "app/app_assets/shaders/voxelverse.frag");

        r_shaders.basic_shader.shaderUse();
        r_shaders.basic_shader.shaderSetFloat("u_light", 1.0f);
        r_shaders.basic_shader.shaderSetFloat("u_opacity", 1.0f);
        r_shaders.basic_shader.shaderSetFloat("u_alpha_cutoff", 0.5f);
        r_shaders.basic_shader.shaderSetFloat("a_initial_angle", 0.0f);

        r_shaders.voxelverse_shader.shaderUse();
        r_shaders.voxelverse_shader.shaderSetFloat("u_light", 1.0f);
        r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0f);
        r_shaders.voxelverse_shader.shaderSetFloat("u_alpha_cutoff", 0.5f);
        r_shaders.voxelverse_shader.shaderSetFloat("a_initial_angle", 0.0f);

        r_shaders.voxelverse_shader.shaderSetVec3("fog_colour", SKY_COLOR.x, SKY_COLOR.y, SKY_COLOR.z);
        r_shaders.voxelverse_shader.shaderSetVec3("fog_inv_colour", WATER_COLOR.x, WATER_COLOR.y, WATER_COLOR.z);
    }
 
    void initializeTextures(SimulationShaders& r_shaders, SimulationTextures& r_textures) {
        r_textures.block_atlas.textureLoad("app/app_assets/textures/atlases/block_atlas.png");
        r_textures.item_atlas.textureLoad("app/app_assets/textures/atlases/item_atlas.png");
        r_textures.overlay_atlas.textureLoad("app/app_assets/textures/atlases/overlay_atlas.png");
        r_textures.world_atlas.textureLoad("app/app_assets/textures/atlases/world_atlas.png");

        r_textures.item_atlas.textureBind(1);  // Line recommended by Claude Code, implemented by Michael. (Entry 18)
        r_textures.overlay_atlas.textureBind(2);
        glActiveTexture(GL_TEXTURE0); 

        r_shaders.voxelverse_shader.shaderUse();   

        r_shaders.voxelverse_shader.shaderSetInt("u_texture", 0);  // Line recommended by Claude Code, implemented by Michael. (Entry 18)
        r_shaders.voxelverse_shader.shaderSetInt("u_texture_2", 1);  // Line recommended by Claude Code, implemented by Michael. (Entry 18)
        r_shaders.voxelverse_shader.shaderSetInt("u_texture_3", 2);
 
        r_shaders.voxelverse_shader.shaderSetBool("use_texture", true); 
        r_shaders.voxelverse_shader.shaderSetBool("u_use_texture_2", true);  // Line added by Claude Code. (Entry 20) (item overlay only for the world shader)
        r_shaders.voxelverse_shader.shaderSetBool("u_use_texture_3", true);
    }
 
    void initializeSkyBox(Mesh& r_skybox_mesh) {
        // stars, galaxies

        int star_count = 210;
        Vector3F mesh_origin = {0.0f, 0.0f, 0.0f};

        for (int i = 0; i < star_count; i++) {
            bool is_galaxy = false;

            float r = 5000.0f;
            float theta = randomFloat(PI, 0.0f);
            float phi = randomFloat(2.0f * PI, 0.0f);
            float size = randomFloat(30.0f, 20.0f);
            Vector3F position = {r * std::sin(theta) * std::cos(phi), r * std::sin(theta) * std::sin(phi), r * std::cos(theta)};
            LODuvs lod_uvs = getLODUVs(WorldLOD::WhiteStar);
            
            // i put this here to avoid stars overlaping The Smile of Spode!
            if (Point{position}.pointDistanceToPoint({r, 0.0f, 0.0f}) < 0.1f * r) {
                continue;
                //position = position * -1.0f;
            }

            // thank you Claude Code for making me smile.
            if (i < 10) {  // Line slightly edited by Claude Code. (Entry 28) (was 1 < 10, which is true for every star)
                // Smiley Face Constellation: stars 0-1 are the eyes, stars 2-9 are the smile, as angular offsets (radians) around the +x direction  // Line added by Claude Code. (Entry 28)
                float offset_right = 0.0f;  // Line added by Claude Code. (Entry 28)
                float offset_up = 0.0f;  // Line added by Claude Code. (Entry 28)
                if (i < 2) {  // Line added by Claude Code. (Entry 28)
                    offset_right = (i == 0) ? -0.06f : 0.06f;  // Line added by Claude Code. (Entry 28)
                    offset_up = 0.06f;  // Line added by Claude Code. (Entry 28)
                } else {  // Line added by Claude Code. (Entry 28)
                    float smile_angle = PI * (1.15f + 0.7f * float(i - 2) / 7.0f);  // Line added by Claude Code. (Entry 28) (207 to 333 degrees, the bottom of a circle)
                    offset_right = 0.12f * std::cos(smile_angle);  // Line added by Claude Code. (Entry 28)
                    offset_up = 0.12f * std::sin(smile_angle);  // Line added by Claude Code. (Entry 28)
                }  // Line added by Claude Code. (Entry 28)
                position = Vector3F{1.0f, offset_up, offset_right}.vectorNormalized() * r;  // Line added by Claude Code. (Entry 28)
                size = 25.0f;  // Line added by Claude Code. (Entry 28) (same size for every constellation star)
            }

            if (randomFloat(1.0f, 0.0f) > 0.9f && i >= 10) is_galaxy = true;  // Line slightly edited by Claude Code. (Entry 28) (constellation stars are never galaxies; the random roll still happens so the other stars don't change)
            if (is_galaxy) lod_uvs = getLODUVs(WorldLOD::Galaxy);
            if (is_galaxy) size = randomFloat(160.0f, 80.0f);

            Vector3F direction_vector = position - mesh_origin;
            if (is_galaxy) {
                direction_vector.x = hash11(0, 0, 0, i);
                direction_vector.y = hash11(0, 0, 0, i + 1); 
                direction_vector.z = hash11(0, 0, 0, i + 2);
                direction_vector = direction_vector.vectorNormalized();
            }
            Vector3F perpendic_to_direction_vector = Vector3F{randomFloat(1.0f, 0.0f), randomFloat(1.0f, 0.0f), 0.0f};
            perpendic_to_direction_vector.z = -(direction_vector.x * perpendic_to_direction_vector.x + direction_vector.y * perpendic_to_direction_vector.y) / (direction_vector.z + 1e-12);
            perpendic_to_direction_vector = perpendic_to_direction_vector.vectorNormalized();
            Vector3F other_perpendic_to_direction_vector = crossProduct(perpendic_to_direction_vector, direction_vector).vectorNormalized();
 
            Primitive star_primitive = quadrilateralPrimitive(
                {position.x + (perpendic_to_direction_vector.x + other_perpendic_to_direction_vector.x) * size, position.y + (perpendic_to_direction_vector.y + other_perpendic_to_direction_vector.y) * size, position.z + (perpendic_to_direction_vector.z + other_perpendic_to_direction_vector.z) * size, lod_uvs.a.u, lod_uvs.a.v},
                {position.x + (-perpendic_to_direction_vector.x + other_perpendic_to_direction_vector.x) * size, position.y + (-perpendic_to_direction_vector.y + other_perpendic_to_direction_vector.y) * size, position.z + (-perpendic_to_direction_vector.z + other_perpendic_to_direction_vector.z) * size, lod_uvs.b.u, lod_uvs.b.v},
                {position.x + (-perpendic_to_direction_vector.x - other_perpendic_to_direction_vector.x) * size, position.y + (-perpendic_to_direction_vector.y - other_perpendic_to_direction_vector.y) * size, position.z + (-perpendic_to_direction_vector.z - other_perpendic_to_direction_vector.z) * size, lod_uvs.c.u, lod_uvs.c.v},  // Claude Code states the d and c need to be swapped. not sure why, nor do i care.
                {position.x + (perpendic_to_direction_vector.x - other_perpendic_to_direction_vector.x) * size, position.y + (perpendic_to_direction_vector.y - other_perpendic_to_direction_vector.y) * size, position.z + (perpendic_to_direction_vector.z - other_perpendic_to_direction_vector.z) * size, lod_uvs.d.u, lod_uvs.d.v}
            );
            setPrimitive_NaturalLight_AffectedBy(star_primitive, false);
            r_skybox_mesh.meshAppendPrimitives(star_primitive); 
        }
        r_skybox_mesh.meshUpload();
    }
}

namespace Render {

    void renderSkybox(SimulationData& r_data, Mesh& m_skybox_mesh, SimulationTextures& r_textures, SimulationShaders& r_shaders, Player& r_player, float& aspect) {
        Vector3D origin = r_player.player_state.player_level_position;

        // Additional Context & Draw
        glDepthMask(GL_FALSE);
        r_textures.world_atlas.textureBind();
        r_shaders.voxelverse_shader.shaderSetBool("use_texture", true);
        r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", false);

        r_shaders.voxelverse_shader.shaderSetVec3("a_shift", 0.0f, 0.0f, 0.0f);
        r_shaders.voxelverse_shader.shaderSetMat4("u_projection", getProjMatrix(aspect));
        r_shaders.voxelverse_shader.shaderSetMat4("u_view", getViewMatrix_CameraRelative(r_player));
        r_shaders.voxelverse_shader.shaderSetBool("u_use_sunlight", false);
        r_shaders.voxelverse_shader.shaderSetFloat("u_alpha_cutoff", 0.0f);

        float star_opacity = 1.0f;  // in space: full stars
        if (r_player.player_state.player_in_a_world) {
            float thickness = std::clamp(r_player.player_state.p_current_world->world_parameters.atmosphere_thickness, 0.0f, 1.0f);
            /* if (r_data.is_night) star_opacity = 1.0f - thickness;  // thick air (Venus 0.95) hides them even at night */  // Line removed by Claude Code. (Entry 41) (day/night switch; now blended by night_amount)
            /* else star_opacity = std::max(0.0f, 1.0f - thickness * 4.0f);  // day: Earth (0.5) → 0, thin air (0.15) → 0.4 */  // Line removed by Claude Code. (Entry 41)
            
            /* if (!r_data.is_night) { */  // Line removed by Claude Code. (Entry 41)
                /* star_opacity *= r_player.player_state.p_current_world->world_parameters.object_opacity_in_sky_day; */  // Line removed by Claude Code. (Entry 41)
            /* } else { */  // Line removed by Claude Code. (Entry 41)
                /* star_opacity *= r_player.player_state.p_current_world->world_parameters.object_opacity_in_sky_night; */  // Line removed by Claude Code. (Entry 41)
            /* } */  // Line removed by Claude Code. (Entry 41)
            float night_star_opacity = (1.0f - thickness) * r_player.player_state.p_current_world->world_parameters.object_opacity_in_sky_night;  // Line added by Claude Code. (Entry 41) (thick air (Venus 0.95) hides them even at night)
            float day_star_opacity = std::max(0.0f, 1.0f - thickness * 4.0f) * r_player.player_state.p_current_world->world_parameters.object_opacity_in_sky_day;  // Line added by Claude Code. (Entry 41) (Earth (0.5) -> 0, thin air (0.15) -> 0.4)
            star_opacity = day_star_opacity * (1.0f - r_data.night_amount) + night_star_opacity * r_data.night_amount;  // Line added by Claude Code. (Entry 41) (stars fade in and out through twilight)
        }

        r_shaders.voxelverse_shader.shaderSetBool("u_match_unlit_lod_to_sky", false);
        r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", star_opacity);

        glBlendFunc(GL_SRC_ALPHA, GL_ONE);  // Line added by Claude Code. (Entry 24) (additive blending for the one remaining sky draw)
        if (star_opacity > 0.01f) drawMesh(m_skybox_mesh, r_shaders.voxelverse_shader);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  // Line added by Claude Code. (Entry 24)

        r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0f);   // reset: renderWorlds_Color doesn't set it

        r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0);

        /* glBlendFunc(GL_SRC_ALPHA, GL_ONE); */  // Line removed by Claude Code. (Entry 24) (moved above the first draw)
        /* drawMesh(m_skybox_mesh, r_shaders.voxelverse_shader); */  // Line removed by Claude Code. (Entry 24) (second draw ignored star_opacity, so stars were always at full strength)
        /* glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); */  // Line removed by Claude Code. (Entry 24) (moved below the first draw)
        r_shaders.voxelverse_shader.shaderSetBool("u_use_sunlight", true); 
        r_shaders.voxelverse_shader.shaderSetFloat("u_alpha_cutoff", 0.5f);
        glDepthMask(GL_TRUE);
    }

    void setWorldContext(World& r_world, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures) {
        r_shaders.voxelverse_shader.shaderSetBool("use_texture", true);

        double wrld_rot = r_world.world_state.world_rotation_radians;
        r_shaders.voxelverse_shader.shaderSetVec3("a_normal", 0.0f, 1.0f, 0.0f);
        /* r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", wrld_rot); */  // Line removed by Claude Code. (Entry 42)
        r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", float(std::remainder(wrld_rot, 2.0 * PI)));  // Line significantly edited by Claude Code. (Entry 42) (wrapped to [-pi, pi]: the accumulated angle loses float precision as it grows)

        Vector3D rel = r_world.world_state.world_level_position - r_player.player_state.player_level_position;
        r_shaders.voxelverse_shader.shaderSetVec3("a_shift", rel.x, rel.y, rel.z);
        
        r_shaders.voxelverse_shader.shaderSetInt("xPos_sun_intensity", r_world.world_state.xPos_natural_light_level);
        r_shaders.voxelverse_shader.shaderSetInt("xNeg_sun_intensity", r_world.world_state.xNeg_natural_light_level);
        r_shaders.voxelverse_shader.shaderSetInt("yPos_sun_intensity", r_world.world_state.yPos_natural_light_level);
        r_shaders.voxelverse_shader.shaderSetInt("yNeg_sun_intensity", r_world.world_state.yNeg_natural_light_level);
        r_shaders.voxelverse_shader.shaderSetInt("zPos_sun_intensity", r_world.world_state.zPos_natural_light_level);
        r_shaders.voxelverse_shader.shaderSetInt("zNeg_sun_intensity", r_world.world_state.zNeg_natural_light_level);

        r_shaders.voxelverse_shader.shaderSetBool("u_use_sunlight", true);
        r_shaders.voxelverse_shader.shaderSetVec3("fog_colour", r_data.sky_color.x, r_data.sky_color.y, r_data.sky_color.z);
    }

    // Chunk Pivot: rotates chunk vertices around the player instead of the world center, so the shader rotates short vectors (render distance) rather than ~world-radius ones, whose float rounding made the camera jitter as the world rotated. Call after setWorldContext, before drawing chunks.  // Line added by Claude Code. (Entry 42)
    void setChunkPivot(World& r_world, Player& r_player, SimulationShaders& r_shaders) {  // Line added by Claude Code. (Entry 42)
        Vector3D pivot_world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);  // Line added by Claude Code. (Entry 42)
        Vector3D pivot = {double(float(pivot_world_position.x)), double(float(pivot_world_position.y)), double(float(pivot_world_position.z))};  // Line added by Claude Code. (Entry 42) (exactly the value the shader receives as a_center)
        Vector3D shift = levelPosition_From_WorldPosition(pivot, r_world) - r_player.player_state.player_level_position - pivot;  // Line added by Claude Code. (Entry 42) (camera-relative pivot after rotation, minus a_center, in doubles)
        r_shaders.voxelverse_shader.shaderSetVec3("a_center", float(pivot.x), float(pivot.y), float(pivot.z));  // Line added by Claude Code. (Entry 42)
        r_shaders.voxelverse_shader.shaderSetVec3("a_shift", float(shift.x), float(shift.y), float(shift.z));  // Line added by Claude Code. (Entry 42)
    }  // Line added by Claude Code. (Entry 42)

    void renderWorlds_Color(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures) {
        for (std::size_t i = 0; i < r_level.level_worlds.size(); ++i) {
            World& r_world = r_level.level_worlds[i];
            bool distance_flag = r_world.world_state.world_distance_to_player > 100000.0f;

            r_shaders.voxelverse_shader.shaderSetMat4("u_projection", getProjMatrix_Large(r_data.aspect));

            // player just left or entered the lod of lod range
            r_world.world_state.remesh_lod_flag = distance_flag;
            if (r_world.world_state.previous_remesh_lod_flag != r_world.world_state.remesh_lod_flag) {
                if (distance_flag) initializeWorldMeshes(r_world, true);
                else initializeWorldMeshes(r_world, false);
            }
            r_world.world_state.previous_remesh_lod_flag = r_world.world_state.remesh_lod_flag;

            if (distance_flag && r_world.world_parameters.atmosphere_thickness > 0.01f) {
                Vector3F day_sky_color = r_world.world_parameters.atmosphere_lod_color;
                r_shaders.voxelverse_shader.shaderSetVec3("u_lod_tint", day_sky_color.x, day_sky_color.y, day_sky_color.z);
                r_shaders.voxelverse_shader.shaderSetFloat("u_lod_tint_strength", 0.5f);
                
                //r_world.world_meshes.atmosphere_lod_mesh.meshUpload();
            }

            // Daytime & Player In A World, But Not This One (fade other worlds into the day sky)
            /* r_shaders.voxelverse_shader.shaderSetBool("u_fade_to_sky", true); */  // Line removed by Claude Code. (Entry 24) (moved inside the sky object check below; it also applied to the player's own world)
            if (r_player.player_state.p_current_world != &r_world && r_player.player_state.player_in_a_world) {
                r_shaders.voxelverse_shader.shaderSetBool("u_fade_to_sky", true);  // Line added by Claude Code. (Entry 24)
                r_shaders.voxelverse_shader.shaderSetVec3("u_current_sky_color", r_data.sky_color.x, r_data.sky_color.y, r_data.sky_color.z);  // Line added by Claude Code. (Entry 24) (set day and night; at night objects faded toward the stale day sky color)
                if (!r_data.is_night) {
                    if (i != 0) {
                        r_shaders.voxelverse_shader.shaderSetFloat("u_atmosphere_thickness", 0.0f);

                        r_shaders.voxelverse_shader.shaderSetBool("u_match_unlit_lod_to_sky", true);
                        r_shaders.voxelverse_shader.shaderSetFloat("u_match_unlit_lod_to_sky_strength", 0.5f);
                        /* r_shaders.voxelverse_shader.shaderSetVec3("u_current_sky_color", r_data.sky_color.x, r_data.sky_color.y, r_data.sky_color.z); */  // Line removed by Claude Code. (Entry 24) (moved up, now set for every sky object)
                        r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", r_player.player_state.p_current_world->world_parameters.object_opacity_in_sky_day);
                    } 
                    if (i == 0) {
                        r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", r_player.player_state.p_current_world->world_parameters.sun_opacity_in_sky);
                    }
                } else if (i != 0) {
                    r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", r_player.player_state.p_current_world->world_parameters.object_opacity_in_sky_night);
                }
                
            }

            if (i > 0) {
                r_shaders.voxelverse_shader.shaderSetVec3("a_normal", 0.0f, 1.0f, 0.0f);  // world orbits y axis
                r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", r_data.time_elapsed * (2.0f * PI) / r_world.world_parameters.orbit_period_seconds);  // day-night cycle speed
            }

            if (r_player.player_state.player_in_a_world && r_player.player_state.p_current_world == &r_world && r_world.world_parameters.atmosphere_thickness > 0.01f) r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", true);
            else r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", false);
 
            Render::setWorldContext(r_world, r_player, r_data, r_shaders, r_textures);

            if (r_world.world_parameters.lod != WorldLOD::Procedural) r_textures.world_atlas.textureBind();
            else r_world.world_texture.textureBind();

            if (r_player.player_state.p_current_world == &r_world && r_player.player_state.player_in_a_world) {
                Vector3F natural_light_color = r_world.world_parameters.natural_lighting_color;
                r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", natural_light_color.x, natural_light_color.y, natural_light_color.z);
            }

            //Vector3F sun_light_color = r_level.level_worlds[0].world_parameters.lod_tint;
            r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", r_world.world_parameters.lod_tint.x, r_world.world_parameters.lod_tint.y, r_world.world_parameters.lod_tint.z);

            r_shaders.voxelverse_shader.shaderSetBool("u_fog_inv_enabled", true);
            r_shaders.voxelverse_shader.shaderSetVec3("fog_inv_colour", r_data.sky_color.x, r_data.sky_color.y, r_data.sky_color.z);
            r_shaders.voxelverse_shader.shaderSetFloat("fog_inv_maxdist", 50.0f);
            
            float d  = r_world.world_state.world_distance_to_player;
            float d0 = 500000.0f;                                       // start compressing beyond this
            float d_compressed = (d > d0) ? d0 + (d - d0) * 0.1f : d;   // monotonic, so far worlds keep their order
            float s = d_compressed / d;
            r_shaders.voxelverse_shader.shaderSetMat4("u_model", Matrix4F::scaleMatrix({s, s, s}));
            drawMesh(r_world.world_meshes.world_lod_mesh, r_shaders.voxelverse_shader);
            r_shaders.voxelverse_shader.shaderSetMat4("u_model", Matrix4F::identityMatrix());   // reset

            r_shaders.voxelverse_shader.shaderSetBool("u_match_unlit_lod_to_sky", false);

            // Reset
            r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0f);
            r_shaders.voxelverse_shader.shaderSetBool("u_fade_to_sky", false);
            r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", 0.0f);
            r_shaders.voxelverse_shader.shaderSetVec3("u_lod_tint", 0.0f, 0.0f, 0.0f);
            r_shaders.voxelverse_shader.shaderSetFloat("u_lod_tint_strength", 0.0f);
            r_shaders.voxelverse_shader.shaderSetFloat("u_match_unlit_lod_to_sky_strength", 1.0f);
            r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", 1.0f, 1.0f, 1.0f); // LATER SET THIS TO THE SUN'S EMMISION COLOR 
        }
    }

    void renderChunks_Opaque(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures) {
        if (r_player.player_state.player_in_a_world) {
            World& r_world = *r_player.player_state.p_current_world;

            r_textures.block_atlas.textureBind();
            r_shaders.voxelverse_shader.shaderUse();
            r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", true);
            r_shaders.voxelverse_shader.shaderSetMat4("u_projection", getProjMatrix(r_data.aspect));
            r_shaders.voxelverse_shader.shaderSetMat4("u_view", getViewMatrix_CameraRelative(r_player));
            r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0f);

            glClear(GL_DEPTH_BUFFER_BIT);
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
            glDepthMask(GL_TRUE);

            // Player In This World (enable foggy atmosphere effect)
            if (r_world.world_parameters.atmosphere_thickness > 0.01f) {
                r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", true);
                float fog_factor = 1.0 - r_world.world_parameters.atmosphere_thickness;
                r_shaders.voxelverse_shader.shaderSetFloat("fog_maxdist", 50.0f + fog_factor * 1000.0f);
                r_shaders.voxelverse_shader.shaderSetFloat("fog_mindist", fog_factor * 50.0f + fog_factor * 2.0f);

            }
            else r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", false);

            // set natural lighting color
            //r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", r_world.world_parameters.natural_lighting_color.x, r_world.world_parameters.natural_lighting_color.y, r_world.world_parameters.natural_lighting_color.z);

            Render::setWorldContext(r_world, r_player, r_data, r_shaders, r_textures);
            Render::setChunkPivot(r_world, r_player, r_shaders);  // Line added by Claude Code. (Entry 42)

            // World Specific Lighting 
            Vector3F natural_light_color = r_world.world_parameters.natural_lighting_color;
            r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", natural_light_color.x, natural_light_color.y, natural_light_color.z);

            // Draw Chunks
            r_textures.block_atlas.textureBind();
            r_shaders.voxelverse_shader.shaderSetBool("u_fog_inv_enabled", false);
            for (auto& [chunk_id, chunk_meshes] : r_world.world_state.ChunkId_To_Mesh_Map) {
                Vector3D chunkCenter_world_position{chunk_id.value.x * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5, chunk_id.value.y * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5, chunk_id.value.z * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5};
                Vector3D chunkCenter_level_position = levelPosition_From_WorldPosition(chunkCenter_world_position, r_world);
                if (levelPositionIsInFrustrum(chunkCenter_level_position, r_data.tan_vertical_fov, r_data.tan_horizontal_fov, r_player)) {
                    drawMesh(chunk_meshes.chunk_mesh_opaque, r_shaders.voxelverse_shader);
                }
            }
        }
        r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", 1.0f, 1.0f, 1.0f);
        r_shaders.voxelverse_shader.shaderSetVec3("a_center", 0.0f, 0.0f, 0.0f);  // Line added by Claude Code. (Entry 42) (LOD, sky and ring draws rotate around the world center)
    }

    void renderChunks_Translucent(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures) {
        if (r_player.player_state.player_in_a_world) {
            World& r_world = *r_player.player_state.p_current_world;
            
            r_textures.block_atlas.textureBind();
            r_shaders.voxelverse_shader.shaderUse();
            r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", true);
            r_shaders.voxelverse_shader.shaderSetMat4("u_projection", getProjMatrix(r_data.aspect));
            r_shaders.voxelverse_shader.shaderSetMat4("u_view", getViewMatrix_CameraRelative(r_player));
            r_shaders.voxelverse_shader.shaderSetBool("u_use_sunlight", true);

            Vector3F natural_light_color = r_world.world_parameters.natural_lighting_color;
            r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", natural_light_color.x, natural_light_color.y, natural_light_color.z);

            Render::setWorldContext(r_world, r_player, r_data, r_shaders, r_textures);
            Render::setChunkPivot(r_world, r_player, r_shaders);  // Line added by Claude Code. (Entry 42)

            graphicsContextBeginTranslucentTwoPassA();
            for (auto& [chunk_id, chunk_meshes] : r_world.world_state.ChunkId_To_Mesh_Map) {
                Vector3D chunkCenter_world_position{chunk_id.value.x * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5,chunk_id.value.y * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5, chunk_id.value.z * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5};
                Vector3D level_position = levelPosition_From_WorldPosition(chunkCenter_world_position, r_world);
                if (levelPositionIsInFrustrum(level_position, r_data.tan_vertical_fov, r_data.tan_horizontal_fov, r_player)) {
                    drawMesh(chunk_meshes.chunk_mesh_translucent, r_shaders.voxelverse_shader);
                }
            }

            graphicsContextBeginTranslucentTwoPassB();
            for (auto& [chunk_id, chunk_meshes] : r_world.world_state.ChunkId_To_Mesh_Map) {
                Vector3D chunkCenter_world_position{chunk_id.value.x * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5,chunk_id.value.y * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5, chunk_id.value.z * CHUNK_SIZE + (CHUNK_SIZE - 1) * 0.5};
                Vector3D level_position = levelPosition_From_WorldPosition(chunkCenter_world_position, r_world);
                if (levelPositionIsInFrustrum(level_position, r_data.tan_vertical_fov, r_data.tan_horizontal_fov, r_player)) {
                    drawMesh(chunk_meshes.chunk_mesh_translucent, r_shaders.voxelverse_shader);
                }
            }
        }
        r_shaders.voxelverse_shader.shaderSetBool("u_use_sunlight", false);
        r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", 1.0f, 1.0f, 1.0f);
        r_shaders.voxelverse_shader.shaderSetVec3("a_center", 0.0f, 0.0f, 0.0f);  // Line added by Claude Code. (Entry 42) (LOD, sky and ring draws rotate around the world center)
    }

    void renderWorlds_Depth(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures) {
        
        // Needed GL Context
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glDepthMask(GL_TRUE);
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);

        // Iterate Worlds
        for (std::size_t i = 0; i < r_level.level_worlds.size(); ++i) {
            World& r_world = r_level.level_worlds[i];

            //bool distance_flag = r_world.world_state.world_distance_to_player > 50000.0f;
            r_shaders.voxelverse_shader.shaderSetMat4("u_projection", getProjMatrix_Large(r_data.aspect));
            /* if (!distance_flag) m_cubes_shader.shaderSetMat4("u_projection", player.getProjMatrix(m_aspect)); */  // Line removed by Claude Code. (Entry 17) (all LODs share getProjMatrix_Large so their depths are comparable)

            if (i > 0) {
                r_shaders.voxelverse_shader.shaderSetVec3("a_normal", 0.0f, 1.0f, 0.0f);  // world orbits y axis
                r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", r_data.time_elapsed * (2.0f * PI) / r_world.world_parameters.orbit_period_seconds);  // day-night cycle speed
            }

            Render::setWorldContext(r_world, r_player, r_data, r_shaders, r_textures);

            float d  = r_world.world_state.world_distance_to_player;
            float d0 = 500000.0f;                                       // start compressing beyond this
            float d_compressed = (d > d0) ? d0 + (d - d0) * 0.1f : d;   // monotonic, so far worlds keep their order
            float s = d_compressed / d;
            r_shaders.voxelverse_shader.shaderSetMat4("u_model", Matrix4F::scaleMatrix({s, s, s}));
            drawMesh(r_world.world_meshes.world_lod_mesh, r_shaders.voxelverse_shader);
            r_shaders.voxelverse_shader.shaderSetMat4("u_model", Matrix4F::identityMatrix());   // reset
        }

        // Reset GL Context
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

        // Reset 
        r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", 0.0f);
    }

    void renderWorlds_Atmosphere(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures) {
        
        // Shader Context
        r_shaders.voxelverse_shader.shaderSetBool("u_fog_inv_enabled", false);
        r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", false);
        r_shaders.voxelverse_shader.shaderSetMat4("u_projection", getProjMatrix_Large(r_data.aspect));

        // Iterate Worlds 
        for (std::size_t i = 0; i < r_level.level_worlds.size(); ++i) {
            World& r_world = r_level.level_worlds[i];
            double wrld_rot = r_world.world_state.world_rotation_radians;
            bool distance_flag = r_world.world_state.world_distance_to_player > 100000.0f;
            bool on_world_flag = r_player.player_state.player_in_a_world && r_player.player_state.p_current_world == &r_world;

            if ((on_world_flag || distance_flag) && !r_world.world_parameters.has_rings) continue;  // Line recommended by Claude Code, implemented by Michael. (Entry 19)
            //if ((distance_flag) && !r_world.world_parameters.has_rings) continue; 

            if (i > 0) {
                r_shaders.voxelverse_shader.shaderSetVec3("a_normal", 0.0f, 1.0f, 0.0f);  // world orbits y axis
                r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", r_data.time_elapsed * (2.0f * PI) / r_world.world_parameters.orbit_period_seconds);  // day-night cycle speed
                r_shaders.voxelverse_shader.shaderSetBool("u_sunlight_affects_opacity", true);
            } else r_shaders.voxelverse_shader.shaderSetBool("u_sunlight_affects_opacity", false);;

            //if (r_world.world_parameters.has_clouds) r_shaders.voxelverse_shader.shaderSetFloat("u_cloud_opacity", r_world.world_parameters.cloud_opacity);

            if (!r_data.is_night) r_shaders.voxelverse_shader.shaderSetFloat("u_atmosphere_thickness", r_world.world_parameters.atmosphere_thickness);

            /*if (r_player.player_state.p_current_world != &r_world && r_player.player_state.player_in_a_world && !r_data.is_night && i != 0) {            
                r_shaders.voxelverse_shader.shaderSetBool("u_match_unlit_lod_to_sky", true);
                r_shaders.voxelverse_shader.shaderSetFloat("u_match_unlit_lod_to_sky_strength", 0.2f);
                r_shaders.voxelverse_shader.shaderSetVec3("u_current_sky_color", r_data.sky_color.x, r_data.sky_color.y, r_data.sky_color.z);
            }*/

            Vector3F sun_light_color = r_level.level_worlds[0].world_parameters.lod_tint;
            r_shaders.voxelverse_shader.shaderSetVec3("u_natural_light_color", sun_light_color.x, sun_light_color.y, sun_light_color.z);

            Render::setWorldContext(r_world, r_player, r_data, r_shaders, r_textures);

            // Additional Context & Draw
            graphicsContextBeginTranslucentPass();
            if (r_world.world_parameters.atmosphere != WorldLOD::Procedural) {
                r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0f);
                r_shaders.voxelverse_shader.shaderSetBool("use_texture", true);
                r_textures.world_atlas.textureBind();
                r_shaders.voxelverse_shader.shaderSetFloat("u_alpha_cutoff", 0.0f);
            } else {
                r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 0.5f);
                r_shaders.voxelverse_shader.shaderSetBool("use_texture", false);
            }
            //if (!on_world_flag && !distance_flag) {
            float d  = r_world.world_state.world_distance_to_player;
            float d0 = 500000.0f;                                       // start compressing beyond this
            float d_compressed = (d > d0) ? d0 + (d - d0) * 0.1f : d;   // monotonic, so far worlds keep their order
            float s = d_compressed / d;
            r_shaders.voxelverse_shader.shaderSetMat4("u_model", Matrix4F::scaleMatrix({s, s, s}));
            if (!on_world_flag && !distance_flag) {
                /* if (!distance_flag_2) m_cubes_shader.shaderSetMat4("u_projection", player.getProjMatrix(m_aspect)); */  // Line removed by Claude Code. (Entry 17)
                drawMesh(r_world.world_meshes.atmosphere_lod_mesh, r_shaders.voxelverse_shader);
            }
            if (r_world.world_parameters.has_rings && !on_world_flag) {
                //if (on_world_flag) m_cubes_shader.shaderSetMat4("u_projection", player.getProjMatrix(m_aspect));  // Line removed by Claude Code. (Entry 17)
                r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0f);
                r_shaders.voxelverse_shader.shaderSetBool("use_texture", true);
                r_shaders.voxelverse_shader.shaderSetBool("u_fog_enabled", false);
                r_shaders.voxelverse_shader.shaderSetBool("u_sunlight_affects_opacity", false);
                Vector3F ring_tilt = Vector3F{0.1f, 1.0f, 0.0f}.vectorNormalized();
                r_shaders.voxelverse_shader.shaderSetVec3("a_normal", ring_tilt.x, ring_tilt.y, ring_tilt.z);
                r_shaders.voxelverse_shader.shaderSetFloat("a_initial_angle", 1.0f);
                r_textures.world_atlas.textureBind();
                r_shaders.voxelverse_shader.shaderSetFloat("u_alpha_cutoff", 0.0f);
                r_shaders.voxelverse_shader.shaderSetFloat("u_opacity", 1.0f);
                r_shaders.voxelverse_shader.shaderSetBool("use_texture", true);

                drawMesh(r_world.world_meshes.rings_lod_mesh, r_shaders.voxelverse_shader);
                r_shaders.voxelverse_shader.shaderSetVec3("a_normal", 1.0f, 1.0f, 1.0f);
                r_shaders.voxelverse_shader.shaderSetFloat("a_initial_angle", 0.0f);
            }
            r_shaders.voxelverse_shader.shaderSetMat4("u_model", Matrix4F::identityMatrix());   // reset
            
            r_shaders.voxelverse_shader.shaderSetFloat("a_rotation_speed", 0.0f);
            r_shaders.voxelverse_shader.shaderSetFloat("u_match_unlit_lod_to_sky_strength", 1.0f);
            r_shaders.voxelverse_shader.shaderSetBool("u_match_unlit_lod_to_sky", false);  // Line recommended by Claude Code, implemented by Michael. (Entry 19)
            r_shaders.voxelverse_shader.shaderSetBool("u_sunlight_affects_opacity", false);  // without this line, chunks render as black. this bug took me over an hour to find, even with help from Claude Code
            r_shaders.voxelverse_shader.shaderSetFloat("u_alpha_cutoff", 0.5f);
        }
    }

    void renderOverlay(Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationMenuManager& r_menu_manager, SimulationMenus& r_menus) {
        r_shaders.voxelverse_shader.shaderUse();
        if (r_data.show_debug) r_menus.debug_menu.draw();
        if (r_menu_manager.current_menu == MenuFlag::pause) r_menus.pause_menu.draw();

        // Survival UI
        if (r_player.player_state.game_mode == GameMode::Survival) r_menus.survival_hud_menu.draw();

        // Creative UI
        else {
            if (r_data.show_hotbar) r_menus.hud_menu.draw();
            if (r_menu_manager.current_menu == MenuFlag::inventory) r_menus.inventory_menu.draw();
        }
    }
}

void initializeLevelRendering(SimulationShaders& r_shaders, SimulationTextures& r_textures, Mesh& r_skybox_mesh) {
    Initialize::initializeShaders(r_shaders);
    Initialize::initializeTextures(r_shaders, r_textures);
    Initialize::initializeSkyBox(r_skybox_mesh);
}

void renderLevel(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures, SimulationMenuManager& r_menu_manager, SimulationMenus& r_menus, Mesh& r_skybox_mesh) {
    r_shaders.voxelverse_shader.shaderUse();
    r_shaders.voxelverse_shader.shaderSetBool("use_texture", true);
    r_shaders.voxelverse_shader.shaderSetBool("u_use_sunlight", true);
    r_shaders.voxelverse_shader.shaderSetVec3("fog_colour", r_data.sky_color.x, r_data.sky_color.y, r_data.sky_color.z);

    // Skybox
    drawClear(r_data.sky_color.x, r_data.sky_color.y, r_data.sky_color.z, 1.0f);
    // draw day-night terminal here?
    // renderSkyBoxPass()
    graphicsContextBeginTranslucentPass();
    Render::renderSkybox(r_data, r_skybox_mesh, r_textures, r_shaders, r_player, r_data.aspect);
    graphicsContextBeginOpaquePass();

    r_shaders.voxelverse_shader.shaderSetMat4("u_view", getViewMatrix_CameraRelative(r_player));

    // Worlds
    glDepthRange(0.5, 1.0);
    Render::renderWorlds_Color(r_level, r_player, r_data, r_shaders, r_textures);
    glDepthRange(0.0, 0.5);

    // Chunks
    Render::renderChunks_Opaque(r_level, r_player, r_data, r_shaders, r_textures);
    graphicsContextBeginTranslucentPassV2();
    Render::renderChunks_Translucent(r_level, r_player, r_data, r_shaders, r_textures);

    // Atmosphere Handling
    glDepthRange(0.5, 1.0);
    Render::renderWorlds_Depth(r_level, r_player, r_data, r_shaders, r_textures);
    Render::renderWorlds_Atmosphere(r_level, r_player, r_data, r_shaders, r_textures);
    glDepthRange(0.0, 1.0);

    graphicsContextBeginOverlayPass();
    Render::renderOverlay(r_player, r_data, r_shaders, r_menu_manager, r_menus);
}
