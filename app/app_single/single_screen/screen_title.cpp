#include "screen_title.hpp"

namespace {
    void initializeSelectionMenu(Menu& menu) {

        // Test panel
        /*Panel test_panel;
        test_panel.m_panel_config.pixel_size = 0.35f;
        test_panel.m_panel_config.height = 0.2;
        test_panel.m_panel_config.width = 0.5;
        test_panel.m_panel_config.follows_cursor = true;
        test_panel.m_panel_config.tint = {0.0f, 1.0f, 0.0f};
        menu.addPanel(test_panel);*/

        Vector2F buttons_positions = {0.0f, -0.2f};
        float size = 0.8f;
        float opacity = 0.75f;

        // Single Player Button
        TexturedButton single_player_button;
        Text single_player_text;
        // -
        single_player_button.m_type = TexturedButtonType::Large;
        single_player_button.m_position = {buttons_positions.u * size, (buttons_positions.v + 0.3f) * size};
        single_player_button.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = opacity,
        };
        // -
        single_player_text.m_start_position = single_player_button.m_position;
        single_player_text.m_config = {
            .size = 0.05f * size, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        single_player_text.m_string = "Single Player";
        // -
        menu.addTexturedButton(single_player_button);
        menu.addText(single_player_text);

        // Multiplayer Button
        TexturedButton multiplayer_button;
        Text multiplayer_text;
        // -
        multiplayer_button.m_type = TexturedButtonType::Large;
        multiplayer_button.m_position = {buttons_positions.u * size, (buttons_positions.v + 0.1f) * size};
        multiplayer_button.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .held_color = {0.5f, 0.0f, 0.0f},
            .hover_color = {0.5f, 0.0f, 0.0f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = opacity,
        };
        // -
        multiplayer_text.m_start_position = multiplayer_button.m_position;
        multiplayer_text.m_config = {
            .size = 0.05f * size, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        multiplayer_text.m_string = "Multiplayer";
        // -
        menu.addTexturedButton(multiplayer_button);
        menu.addText(multiplayer_text);

        // Settings Button
        TexturedButton settings_button;
        Text settings_text;
        // -
        settings_button.m_type = TexturedButtonType::Small;
        settings_button.m_position = {(buttons_positions.u - 0.075f * 5.0f - 0.01f) * size, (buttons_positions.v - 0.1f) * size};
        settings_button.m_config = {
            .height = 0.075f * size,
            .width = (0.075f * 5.0f - 0.01f) * size,
            .held_color = {0.5f, 0.0f, 0.0f},
            .hover_color = {0.5f, 0.0f, 0.0f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = opacity,
        };
        // -
        settings_text.m_start_position = settings_button.m_position;
        settings_text.m_config = {
            .size = 0.05f * size, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        settings_text.m_string = "Settings";
        // -
        menu.addTexturedButton(settings_button);
        menu.addText(settings_text);

        // Guide Button
        TexturedButton guide_button;
        Text guide_text;
        // -
        guide_button.m_type = TexturedButtonType::Small;
        guide_button.m_position = {(buttons_positions.u + 0.075f * 5.0f + 0.01f) * size, (buttons_positions.v - 0.1f) * size};
        guide_button.m_config = {
            .height = 0.075f * size,
            .width = (0.075f * 5.0f - 0.01f) * size,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = opacity,
        };
        // -
        guide_text.m_start_position = guide_button.m_position;
        guide_text.m_config = {
            .size = 0.05f * size, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        guide_text.m_string = "Guide";
        // -
        menu.addTexturedButton(guide_button);
        menu.addText(guide_text);

        // Quit Button
        TexturedButton quit_button;
        Text quit_text;
        // -
        quit_button.m_type = TexturedButtonType::Large;
        quit_button.m_position = {buttons_positions.u * size, (buttons_positions.v - 0.3f) * size};
        quit_button.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = opacity,
        };
        // -
        quit_text.m_start_position = quit_button.m_position;
        quit_text.m_config = {
            .size = 0.05f * size, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        quit_text.m_string = "Quit Game";
        // -
        menu.addTexturedButton(quit_button);
        menu.addText(quit_text);

        // Sub-Title Text
        Text title_text;
        // -
        title_text.m_start_position = {0.0f, -0.88f};
        title_text.m_config = {
            .size = 0.05f, 
            .color = {0.0f, 0.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .shadow_color = {0.1f, 0.1f, 0.1f},
            .has_shadow = true
        };
        title_text.m_string = "Test Build";
        // -
        menu.addText(title_text);

        // Title Text
        Text subtitle_text;
        // -
        subtitle_text.m_start_position = {0.0f, 0.6f};
        subtitle_text.m_config = {
            .size = 0.2f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .shadow_color = {0.2f, 0.2f, 0.2f},
            .has_shadow = true
        };
        subtitle_text.m_string = "Voxelverse";
        // -
        menu.addText(subtitle_text);

        // Version Text
        Text version_text;
        // -
        version_text.m_start_position = {0.0f, -0.95f};
        version_text.m_config = {
            .size = 0.05f, 
            .color = {0.0f, 0.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .shadow_color = {0.1f, 0.1f, 0.1f},
            .has_shadow = true
        };
        version_text.m_string = "pre-alpha " + GAME_VERSION;
        // -
        menu.addText(version_text);

        menu.initialize();
        menu.buildMesh();
    }

    void initializeShader(Shader& shader) {
        shader.shaderInitialize("engine/engine_assets/shaders/basic.vert", "engine/engine_assets/shaders/basic.frag");
        shader.shaderUse();
        shader.shaderSetBool("use_texture", true);
        shader.shaderSetFloat("u_light", 1.0f);
        shader.shaderSetFloat("u_opacity", 1.0f);
        shader.shaderSetFloat("u_alpha_cutoff", 0.0f);
        shader.shaderSetFloat("a_initial_angle", 0.0f);
    }

    void loadTextures(Texture& galaxy_texture, Texture& special_galaxy_texture, Texture& red_star_texture, Texture& white_star_texture, Texture& blue_star_texture) {
        galaxy_texture.textureLoad("app/app_assets/textures/objects/galaxy.png");
        special_galaxy_texture.textureLoad("app/app_assets/textures/objects/special_galaxy.png");
        red_star_texture.textureLoad("app/app_assets/textures/objects/red_star.png");
        white_star_texture.textureLoad("app/app_assets/textures/objects/white_star.png");
        blue_star_texture.textureLoad("app/app_assets/textures/objects/blue_star.png");
    }

    void buildGalaxyMeshes(std::vector<Galaxy>& galaxy_data, std::vector<Mesh>& galaxy_meshes, int& galaxy_count) {
        galaxy_data.resize(galaxy_count);

        galaxy_meshes.clear();
        galaxy_meshes.reserve(galaxy_count);

        for (int i = 0; i < galaxy_count; i++) {

            float phi;
            float theta;
            if (i == 0) {
                phi = 1.2f;
                theta = 1.57f;
                galaxy_data[i].size = 3.0f;
                galaxy_data[i].rotation_speed = 0.05f;
                galaxy_data[i].position = {0.0f, -0.2f, 0.0f};
            } else {
                phi = randomFloat(3.1416f, 0.0f);
                theta = randomFloat(3.1416f, 0.0f);
                galaxy_data[i].size = randomFloat(0.2f, 0.001f);
                galaxy_data[i].rotation_speed = randomFloat(0.5f, 0.0f);
                galaxy_data[i].position = {randomFloat(1.0f, -1.0f), randomFloat(1.0f, -1.0f), -10.0f};
            }

            float sin_phi = std::sin(phi);
            float cos_phi = std::cos(phi);
            float sin_theta = std::sin(theta);
            float cos_theta = std::cos(theta);

            galaxy_data[i].normal = {sin_phi * cos_theta, sin_phi * sin_theta, cos_phi};  // spherical to cartesian
            
            Vector3F perp1 = crossProduct({-sin_phi * cos_theta, -sin_phi * sin_theta, cos_phi}, galaxy_data[i].normal).vectorNormalized();  // just matters that it's perpendicular 
            Vector3F perp2 = crossProduct(perp1, galaxy_data[i].normal);
            
            float half_size = galaxy_data[i].size * 0.5f;
            Vector3F right_offset = perp1 * half_size;
            Vector3F up_offset = perp2 * half_size;

            Vector3F vertex1 = galaxy_data[i].position + right_offset + up_offset;
            Vector3F vertex2 = galaxy_data[i].position + right_offset - up_offset;
            Vector3F vertex3 = galaxy_data[i].position - right_offset - up_offset;
            Vector3F vertex4 = galaxy_data[i].position - right_offset + up_offset;

            galaxy_meshes.emplace_back();
            Mesh& galaxy_mesh = galaxy_meshes.back();
        
            galaxy_mesh.meshAppendPrimitives(quadrilateralPrimitive(
                {vertex1.x, vertex1.y, vertex1.z, 1.0, 1.0},
                {vertex2.x, vertex2.y, vertex2.z, 1.0, 0.0},
                {vertex3.x, vertex3.y, vertex3.z, 0.0, 0.0},
                {vertex4.x, vertex4.y, vertex4.z, 0.0, 1.0}
            ));
            galaxy_mesh.meshUpload();
            //galaxy_meshes.push_back(galaxy_mesh);
        }
    }

    void buildStarMeshes(std::vector<Star>& star_data, std::vector<Mesh>& star_meshes, int& star_count) {
        star_data.resize(star_count);

        star_meshes.clear();
        star_meshes.reserve(star_count);

        for (int i = 0; i < star_count; i++) {
            star_data[i].position = {randomFloat(1.0f, -1.0f), randomFloat(1.0f, -1.0f), 0.0f};
            star_data[i].size = randomFloat(0.05f, 0.01f);
            star_data[i].twinkle_offset = randomFloat(100.0f, 0.0f);

            star_meshes.emplace_back();
            Mesh& star_mesh = star_meshes.back();

            star_mesh.meshAppendPrimitives(quadrilateralPrimitive(
                {star_data[i].position.x + 0.5f * star_data[i].size, star_data[i].position.y + 0.5f * star_data[i].size, star_data[i].position.z + 0.0f, 1.0, 1.0},
                {star_data[i].position.x + 0.5f * star_data[i].size, star_data[i].position.y - 0.5f * star_data[i].size, star_data[i].position.z + 0.0f, 1.0, 0.0},
                {star_data[i].position.x - 0.5f * star_data[i].size, star_data[i].position.y - 0.5f * star_data[i].size, star_data[i].position.z + 0.0f, 0.0, 0.0},
                {star_data[i].position.x - 0.5f * star_data[i].size, star_data[i].position.y + 0.5f * star_data[i].size, star_data[i].position.z + 0.0f, 0.0, 1.0}
            ));
            star_mesh.meshUpload();
        }
    }

    void drawGalaxies(int& galaxy_count, std::vector<Mesh>& galaxy_meshes, Shader& shader, std::vector<Galaxy>& galaxy_data, Texture& galaxy_texture, Texture& special_galaxy_texture, float& delta_time, float& aspect) {
        shader.shaderUse();

        shader.shaderSetFloat("u_opacity", 1.0f);  // reset shader from star use

        for (int step = 1; step < galaxy_count + 1; step++) {
            int i = step % galaxy_count;
            galaxy_data[i].rotation_angle -= galaxy_data[i].rotation_speed * delta_time;

            float aspect_position = aspect * galaxy_data[i].position.x;
            Matrix4F model = Matrix4F::translationMatrix({aspect_position, 0.0f, 0.0f});
        
            shader.shaderSetVec3("a_normal", galaxy_data[i].normal.x, galaxy_data[i].normal.y, galaxy_data[i].normal.z);
            shader.shaderSetVec3("a_center", galaxy_data[i].position.x, galaxy_data[i].position.y, galaxy_data[i].position.z);
            shader.shaderSetFloat("a_rotation_speed", galaxy_data[i].rotation_angle);
            shader.shaderSetMat4("u_model", model);
            if (i == 1 || i == 0) galaxy_texture.textureBind();
            if (i == galaxy_count - 1) special_galaxy_texture.textureBind();

            drawMesh(galaxy_meshes[i], shader);
        }
    }

    void drawStars(int& star_count, std::vector<Mesh>& star_meshes, Shader& shader, std::vector<Star>& star_data, Texture& red_star_texture, Texture& white_star_texture, Texture& blue_star_texture, float& delta_time, float& aspect) {
        shader.shaderUse();

        shader.shaderSetVec3("a_normal", 0.0f, 0.0f, 1.0f);  // reset shader from galaxy use
        shader.shaderSetVec3("a_center", 0.0f, 0.0f, 0.0f);
        shader.shaderSetFloat("a_rotation_speed", 0.0);

        for (int i = 0; i < star_count; i++) {
            star_data[i].twinkle_offset += delta_time;

            float aspect_position = aspect * star_data[i].position.x;
            Matrix4F model = Matrix4F::translationMatrix({aspect_position, 0.0f, 0.0f});

            shader.shaderSetFloat("u_opacity", std::abs(std::sin(star_data[i].twinkle_offset)));
            shader.shaderSetMat4("u_model", model);

            if (i == 0) red_star_texture.textureBind();
            else if (i == star_count / 3) white_star_texture.textureBind();
            else if (i == 2 * star_count / 3) blue_star_texture.textureBind();

            drawMesh(star_meshes[i], shader);
        }
    }

    // former create screen

    void initializeSelectionMenu(Menu& menu, std::vector<std::string>& m_saves_file_names, int& m_saves_file_count) {

        // Background 
        Panel background_panel;
        background_panel.m_panel_config.pixel_size = 1.0f;
        background_panel.m_panel_config.center_position = {0.0f, 0.0f};
        background_panel.m_panel_config.height = 0.6f;
        background_panel.m_panel_config.width = 0.8;
        background_panel.m_panel_config.follows_cursor = false;
        background_panel.m_panel_config.tint = {0.25f, 0.25f, 0.25f};
        background_panel.m_panel_config.opacity = 1.0f;
        menu.addPanel(background_panel);

        // Create New World Button
        TexturedButton new_world_button;
        Text new_world_text;
        // -
        new_world_button.m_type = TexturedButtonType::Large;
        new_world_button.m_position = {0.0f, -0.85f};
        new_world_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 0.75
        };
        // -
        new_world_text.m_start_position = new_world_button.m_position;
        new_world_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        // TEXT ADDED LATER IN THIS FUNCTION
        menu.addTexturedButton(new_world_button);

        // Loaded Worlds Pull
        ensureDirectoryExists();
        const std::filesystem::path saves_path = directory();
        // -
        if (std::filesystem::exists(saves_path) && std::filesystem::is_directory(saves_path)) {
            auto start = std::filesystem::directory_iterator(saves_path);
            auto end = std::filesystem::directory_iterator();
            
            // Number Of Saved Worlds
            std::size_t saves_count = std::distance(start, end);
            m_saves_file_count = saves_count;

            int save_index = 0;
            for (const auto& save : std::filesystem::directory_iterator(saves_path)) {
                if (save_index >= 5) continue;  // no more than 5

                if (save.is_regular_file()) {
                    std::string world_name = save.path().filename().string();
                    m_saves_file_names.push_back(world_name);
                    world_name.resize(world_name.size() - 4);  // remove '.dat'

                    // Load Saved World Button
                    TexturedButton load_world_button;
                    Text load_world_text;
                    // -
                    load_world_button.m_type = TexturedButtonType::Large;
                    load_world_button.m_position = {-0.075 * 0.75f, 0.5f - 0.2f * save_index};
                    load_world_button.m_config = {
                        .height = 0.075 * 0.75f,
                        .width = 0.075f * 10.0f * 0.75f,
                        .held_color = {0.0f, 0.0f, 1.0f},
                        .hover_color = {0.0f, 0.0f, 0.5f},
                        .idle_color = {0.5f, 0.5f, 0.5f},
                        .opacity = 1.0f
                    };
                    // -
                    load_world_text.m_start_position = load_world_button.m_position;
                    load_world_text.m_config = {
                        .size = 0.05f, 
                        .color = {1.0f, 1.0f, 1.0f}, 
                        .positioning = TextPositioning::Centered,
                        .has_shadow = true
                    };
                    load_world_text.m_string = world_name;
                    // -
                    menu.addText(load_world_text);
                    menu.addTexturedButton(load_world_button);

                    // Delete Saved World Button
                    TexturedButton delete_world_button;
                    Text delete_world_text;
                    // -
                    delete_world_button.m_type = TexturedButtonType::Square;
                    delete_world_button.m_position = {0.075f * 10.0f * 0.75f, 0.5f - 0.2f * save_index};
                    delete_world_button.m_config = {
                        .height = 0.075f * 0.75f,
                        .width = 0.075f * 0.75f,
                        .held_color = {1.0f, 0.0f, 0.0f},
                        .hover_color = {0.5f, 0.0f, 0.0f},
                        .idle_color = {0.25f, 0.0f, 0.0f},
                        .opacity = 1.0f
                    };
                    // -
                    delete_world_text.m_start_position = delete_world_button.m_position;
                    delete_world_text.m_config = {
                        .size = 0.05f, 
                        .color = {1.0f, 0.0f, 0.0f}, 
                        .positioning = TextPositioning::Centered,
                        .has_shadow = true
                    };
                    delete_world_text.m_string = "X";
                    // -
                    menu.addText(delete_world_text);
                    menu.addTexturedButton(delete_world_button);

                    ++save_index;

                } else {
                    std::cout << "Error! Irregular file type in `saves/` directory!\n";
                }
            }
        } else {
            std::cout << "Error! Cannot find `saves/` directory!\n";
        }

        // Select World Text
        Text select_text;
        // -
        select_text.m_start_position = {0.0f, 0.7f};
        select_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        select_text.m_string = "Select Saved Level:";
        // -
        menu.addText(select_text);

        // Create New Level Text
        if (m_saves_file_count < 5) new_world_text.m_string = "Create New Level";
        else {
            new_world_text.m_string = "Level Storage Full!";
            new_world_text.m_config.color = {1.0f, 0.0f, 0.0f};
        }
        // -
        menu.addText(new_world_text);

        menu.initialize();
        menu.buildMesh();
    }

    void initializeCreateMenu(Menu& menu, GlobalScreenData& g_screen_data) {

        Vector2F position = {0.0f, 0.4f};
        float size = 0.5f;
        float opacity = 0.75f;

        // Seed
        TextBox seed_textbox;
        Text seed_text;
        // -
        seed_textbox.m_position = {(position.u) * size, (position.v + 0.1f) * size};
        seed_textbox.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.5f, 0.5f, 0.5f},
            .opacity = 0.75f
        };
        seed_textbox.initializeDefault();
        int seed = randomInt_DifferentEveryRun(1000000, -1000000);
        seed_textbox.m_textbox_text.m_string = std::to_string(seed);  // overwrite previous line's default initialization
        // -
        menu.addTextBox(seed_textbox);
        seed_text.m_start_position = {(position.u - 0.075f * 10.0f) * size, (position.v + 0.05f) * size};
        seed_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::RightToLeft,
            .has_shadow = true
        };
        seed_text.m_string = "Seed:";
        // -

        // Name
        TextBox name_textbox;
        Text name_text;
        // -
        name_textbox.m_position = {(position.u) * size, (position.v + 0.3f) * size};
        name_textbox.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.5f, 0.5f, 0.5f},
            .opacity = 0.75f
        };
        name_textbox.initializeDefault();
        name_textbox.m_textbox_text.allows_special_characters = true;
        name_textbox.m_textbox_text.m_special_init = '/';
        name_textbox.m_textbox_text.m_string = "New Level";  // overwrite previous line's default initialization
        // -
        menu.addTextBox(name_textbox);
        name_text.m_start_position = {(position.u - 0.075f * 10.0f) * size, (position.v + 0.25f) * size};
        name_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::RightToLeft,
            .has_shadow = true
        };
        name_text.m_string = "Level Name:";
        // -
        

        // Create New World Button
        TexturedButton new_world_button;
        Text new_world_text;
        // -
        new_world_button.m_type = TexturedButtonType::Large;
        new_world_button.m_position = {0.0f, -0.85f};
        new_world_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 0.75
        };
        // -
        new_world_text.m_start_position = new_world_button.m_position;
        new_world_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        new_world_text.m_string = "Create New Level";
        // -

        // Preset Button
        TexturedButton preset_button;
        Text preset__button_text;
        Text preset_text;
        
        // -
        preset_button.m_type = TexturedButtonType::Large;
        preset_button.m_position = {(position.u) * size, (position.v - 0.1f) * size};
        preset_button.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 0.75
        };
        // -
        preset__button_text.m_start_position = preset_button.m_position;
        preset__button_text.m_config = {
            .size = 0.05f * size * 1.5f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        preset_text.m_start_position = {(position.u - 0.075f * 10.0f) * size, (position.v - 0.15f) * size};
        preset_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::RightToLeft,
            .has_shadow = true
        };
        preset_text.m_string = "Preset:";

        std::string level_preset_string = "Sel System (Default)";
        if (g_screen_data.level_preset == LevelPreset::SelSystem) level_preset_string = "Sel System (Default)";
        else if (g_screen_data.level_preset == LevelPreset::RigelSystem) level_preset_string = "Rigel System";
        else if (g_screen_data.level_preset == LevelPreset::Custom) level_preset_string = "Custom Level";  // Line added by Claude Code. (Entry 48)
        preset__button_text.m_string = level_preset_string;

        // LOD Quality
        TexturedButton spawn_button;
        Text spawn_button_test;
        Text spawn_text;
        Text quality_description_text;
        
        // -
        spawn_button.m_type = TexturedButtonType::Large;
        spawn_button.m_position = {(position.u) * size, (position.v - 0.3f) * size};
        spawn_button.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 0.75
        };
        // -
        spawn_button_test.m_start_position = spawn_button.m_position;
        spawn_button_test.m_config = {
            .size = 0.05f * size * 1.5f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        spawn_text.m_start_position = {(position.u - 0.075f * 10.0f) * size, (position.v - 0.35f) * size};
        spawn_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::RightToLeft,
            .has_shadow = true
        };
        spawn_text.m_string = "Spawn Type:";

        std::string spawn_type = "Equatorial";
        if (g_screen_data.spawn_type == SpawnType::Equatorial) spawn_type = "Equatorial";
        else if (g_screen_data.spawn_type == SpawnType::Polar) spawn_type = "Polar";
        spawn_button_test.m_string = spawn_type;

        // Game mode
        TexturedButton mode_button;
        Text mode_button_text;
        Text mode_text;
        
        // -
        mode_button.m_type = TexturedButtonType::Large;
        mode_button.m_position = {(position.u) * size, (position.v - 0.5f) * size};
        mode_button.m_config = {
            .height = 0.075f * size,
            .width = 0.075f * 10.0f * size,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 0.75
        };
        // -
        mode_button_text.m_start_position = mode_button.m_position;
        mode_button_text.m_config = {
            .size = 0.05f * size * 1.5f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        mode_text.m_start_position = {(position.u - 0.075f * 10.0f) * size, (position.v - 0.55f) * size};
        mode_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::RightToLeft,
            .has_shadow = true
        };
        mode_text.m_string = "Use Sloped Blocks:";

        std::string mode_string = "True";
        if (g_screen_data.generate_slopes) spawn_type = "True";
        else spawn_type = "False";
        mode_button_text.m_string = spawn_type;

        menu.addText(seed_text);
        menu.addText(name_text);

        menu.addText(new_world_text);
        menu.addTexturedButton(new_world_button);

        menu.addText(preset_text);
        menu.addText(preset__button_text);
        menu.addTexturedButton(preset_button);

        menu.addText(spawn_text);
        menu.addText(spawn_button_test);
        menu.addTexturedButton(spawn_button);

        menu.addText(mode_text);
        menu.addText(mode_button_text);
        menu.addTexturedButton(mode_button);

        menu.initialize();
        menu.buildMesh();
    }

    void initializeGuideMenu(Menu& menu) {

        /*std::vector<std::string> GuideStrings = {
            "Developer Note:",
            "This is a proof-of-concept test build. Future updates will be released for a paid version that is not yet available.",
            "Minor bug fixes may be expected for this version.",
            " ",
            "Controls:",
            "walk -> W, A, S, D",
            "jump -> space",
            "down -> shift",
            "toggle flying -> F",
            "toggle inventory -> E",
            "toggle pause -> escape",
            "place block -> right click / right command",
            "destroy block -> left click",
            " ",
            "About:",
            "In many ways, this voxel game is very similar to the many clones of you-know-what. But in other ways, it differs dramatically.",
            "-", 
            "When you create a new level, you will see a familiar world generate around you---one with mountains, rivers, and trees, ",
            "but there is more than one world to this voxelverse. Look at your sky. Depending on your time and location, you may catch",
            "a glimps of one of your world's two moons. If its phase is full, you will see clearly that it is a cube, and not a flat square. ",
            "-",
            "Your world, too, is a cube! Climates, biomes, and the sky itself are all latitudinally dependent, which should make exploration ",
            "feel more deliberate than for a flat, infinite world. That said, chunks still generate procedurally, so make your world as ",
            "large as you would like, practically infinite if you dare! This has NO effect on performance, even for the rivers that may span",
            "hundreds of chunks! See my GitHub below for how this works.",
            "-",
            "Exploration is not limited to your world alone. Go visit your moons! They aren't a skybox. And in the future, other planets as well! ",
            "-",
            "On another note, play around with the unique block and liquid physics. Things fall if unsupported, including trees.",
            "Bridges require supports, houses need walls, and boats must be made from something that floats. In the future, ",
            "expect sloped roofs to be practical, as otherwise rain water may pool and seep through your wooden ceiling!",
            " ",
            "Media:",
            "YouTube: https://youtu.be/4Ai_13znvgg",
            "Discord: https://discord.com/invite/fPAwD7x4va",
            "GitHub: https://github.com/Davismk3/plate-local-river-generation"
        };*/

        std::vector<std::string> GuideStrings = {
            "Developer Note:",
            "This is a proof-of-concept test build. Future updates will be released for a paid version that is not yet available.",
            "Minor bug fixes may be expected for this version.",
            " ",
            "Controls:",
            "walk -> W, A, S, D",
            "jump -> space",
            "down -> shift",
            "toggle flying -> F",
            "toggle inventory -> E",
            "toggle pause -> escape",
            "place block -> right click / right command",
            "destroy block -> left click",
            " ",
            "Media:",
            "YouTube: https://youtu.be/4Ai_13znvgg",
            "Discord: https://discord.com/invite/fPAwD7x4va",
            "GitHub: https://github.com/Davismk3/plate-local-river-generation"
        };

        // Single Player Button
        TexturedButton back_button;
        Text back_text;
        // -
        back_button.m_type = TexturedButtonType::Large;
        back_button.m_position = {0.0f, -0.85f};
        back_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 1.0f,
        };
        // -
        back_text.m_start_position = back_button.m_position;
        back_text.m_config = {
            .size = 0.05f * 0.75f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        back_text.m_string = "Go Back";
        // -
        menu.addTexturedButton(back_button);
        menu.addText(back_text);

        for (int i = 0; i < GuideStrings.size(); ++i) {
            Vector2F position = {-1.0f, 0.8f - float(i) * 0.04f};
            std::string string = GuideStrings[i];
            Text text;
            // -
            Vector3F color = {1.0f, 1.0f, 1.0f};
            Vector3F background_color = {0.2f, 0.2f, 0.2f};
            if (i == 0 || i == 4 || i == 14 || i == 32) {
                color = {0.0f, 0.0f, 1.0f};
                background_color = {0.0f, 0.0f, 0.1f};
            }
            text.m_start_position = position;
            text.m_config = {
                .size = 0.025f, 
                .color = color, 
                .positioning = TextPositioning::LeftToRight,
                .shadow_color = background_color,
                .has_shadow = true
            };
            text.m_string = string;
            // -
            menu.addText(text);
        }

        menu.initialize();
        menu.buildMesh();

    }

    void initializeSettingsMenu(Menu& menu, GlobalScreenData& g_screen_global_data) {

        /*
        mouse sensitivity, 
        fog distance, 
        render distance, 
        FOV, 
        key-bind
        */

        TexturedButton back_button;
        Text back_text;
        // -
        back_button.m_type = TexturedButtonType::Large;
        back_button.m_position = {0.0f, -0.85f};
        back_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 1.0f,
        };
        // -
        back_text.m_start_position = back_button.m_position;
        back_text.m_config = {
            .size = 0.05f * 0.75f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        back_text.m_string = "Go Back";
        // -
        menu.addTexturedButton(back_button);
        menu.addText(back_text);

        TexturedButton fog_button;
        Text fog_text;
        // -
        fog_button.m_type = TexturedButtonType::Large;
        fog_button.m_position = {0.0f, 0.0f};
        fog_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 1.0f,
        };
        // -
        fog_text.m_start_position = fog_button.m_position;
        fog_text.m_config = {
            .size = 0.05f * 0.75f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        fog_text.m_string = "Fog Distance:";
        int local1 = g_screen_global_data.fog_start;
        if (local1 == 1) fog_text.m_string = "Fog Distance: 100 blocks";
        else if (local1 == 0) fog_text.m_string = "Fog Distance: 0 blocks";
        else if (local1 == 2) fog_text.m_string = "Fog Distance: 500 blocks";
        else if (local1 == 3) fog_text.m_string = "Fog Distance: 1000 blocks";
        // -
        menu.addTexturedButton(fog_button);
        menu.addText(fog_text);

        TexturedButton render_button;
        Text render_text;
        // -
        render_button.m_type = TexturedButtonType::Large;
        render_button.m_position = {0.0f, -0.2f}; 
        render_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 1.0f,
        };
        // -
        render_text.m_start_position = render_button.m_position;
        render_text.m_config = {
            .size = 0.05f * 0.75f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        render_text.m_string = "Render Distance:";
        int local2 = g_screen_global_data.render_distance;
        if (local2 == 1) render_text.m_string = "Render Distance: 200 blocks";
        else if (local2 == 0) render_text.m_string = "Render Distance: 100 blocks";
        else if (local2 == 2) render_text.m_string = "Render Distance: 300 blocks";
        // -
        menu.addTexturedButton(render_button);
        menu.addText(render_text);

        menu.initialize();
        menu.buildMesh();

    }

    void resetSelectionMenu(Menu& menu, int& m_saves_file_count) {
        const std::size_t save_count = (menu.m_texture_buttons.size() - 1) / 2;

        int last_index = menu.m_texts.size() - 1;

        if (m_saves_file_count < 5) {
            menu.m_texts[last_index].m_string = "Create New Level";
            menu.m_texts[last_index].m_config.color = {1.0f, 1.0f, 1.0f};
        }
        else {
            menu.m_texts[last_index].m_string = "Level Storage Full!";
            menu.m_texts[last_index].m_config.color = {1.0f, 0.0f, 0.0f};
        }

        for (std::size_t save_index = 0; save_index < save_count; ++save_index) {
            const std::size_t load_index = 1 + save_index * 2;
            const std::size_t delete_index = load_index + 1;

            const std::size_t load_text_index = save_index * 2;
            const std::size_t delete_text_index = load_text_index + 1;

            const float y = 0.5f - 0.2f * static_cast<float>(save_index);

            menu.m_texture_buttons[load_index].m_position.v = y;
            menu.m_texture_buttons[delete_index].m_position.v = y;

            menu.m_texts[load_text_index].m_start_position.v = y;
            menu.m_texts[delete_text_index].m_start_position.v = y;
        }

        menu.m_mesh_dirty = true;
    }

    void manageMenus(GlobalScreenData& g_screen_data, Input& input, CreateMenuManager& menu_manager, ControlsState& controls_state, Menu& selection_menu, Menu& create_new_menu, Menu& m_guide_menu, Menu& m_settings_menu, Menu& m_title_menu, float aspect, std::vector<std::string>& m_saves_file_names, int& m_saves_file_count, int& m_preset_index, int& m_lod_index, bool& m_switching_menus) {

        // Selection Menu Input
        if (menu_manager.current_menu == TitleMenus::title) {
            m_title_menu.processInput(input); 
    
            if (m_title_menu.m_texture_buttons[0].isReleased(input, aspect) && !m_switching_menus) {
                //std::cout << "to create screen\n";
                menu_manager.current_menu = TitleMenus::selection;
                m_switching_menus = true;
            } else if (m_title_menu.m_texture_buttons[2].isReleased(input, aspect) && !m_switching_menus) {
                //controls_state.to_create_screen = true;
                //menu_manager.current_menu = TitleMenus::settings;
                //m_switching_menus = true;
            } else if (m_title_menu.m_texture_buttons[3].isReleased(input, aspect) && !m_switching_menus) {
                controls_state.to_create_screen = true;
                menu_manager.current_menu = TitleMenus::guide;
                m_switching_menus = true;
            } else if (m_title_menu.m_texture_buttons[4].isReleased(input, aspect) && !m_switching_menus) {
                controls_state.press_exit = true;
                m_switching_menus = true;
            }
        }
        if (menu_manager.current_menu == TitleMenus::selection) {
            selection_menu.processInput(input);

            // Go To Create New World Creation Screen
            if (selection_menu.m_texture_buttons[0].isReleased(input, aspect) && (m_saves_file_count < 5) && !m_switching_menus) {
                menu_manager.current_menu = TitleMenus::create_new;
                m_switching_menus = true;
            } 

            // Iterate Over Saved World Buttons 
            //int available_saves = int((selection_menu.m_buttons.size() - 1) / 2);
            for (int i = 1; i < selection_menu.m_texture_buttons.size(); ++i) {
                int load_button_index = i;
                int delete_button_index = i + 1;
                
                int load_text_index = i - 1;
                int delete_text_index = i;

                // Load This World
                if (selection_menu.m_texture_buttons[load_button_index].isReleased(input, aspect) && !m_switching_menus) {

                    g_screen_data.request_load_level = true;
                    g_screen_data.simulation_seed = 0;
                    g_screen_data.level_name = selection_menu.m_texts[load_text_index].m_string;

                    controls_state.to_simulation_screen = true;
                    m_switching_menus = true;
                } 
                
                // Delete This World
                else if (selection_menu.m_texture_buttons[delete_button_index].isReleased(input, aspect) && !m_switching_menus) {
                    int save_file_name_index = int((delete_button_index - 1) / 2);
                    std::string file_name = m_saves_file_names[save_file_name_index];
                    std::filesystem::remove(directory() / file_name);

                    selection_menu.m_texture_buttons.erase(selection_menu.m_texture_buttons.begin() + delete_button_index);
                    selection_menu.m_texture_buttons.erase(selection_menu.m_texture_buttons.begin() + load_button_index);

                    selection_menu.m_texts.erase(selection_menu.m_texts.begin() + delete_text_index);
                    selection_menu.m_texts.erase(selection_menu.m_texts.begin() + load_text_index);

                    --m_saves_file_count;
                    resetSelectionMenu(selection_menu, m_saves_file_count);
                    m_switching_menus = true;
                    break;
                }

                i = i + 1;
            }

            // Escape
            if (controls_state.press_escape) {
                menu_manager.current_menu = TitleMenus::title;;
            }

        // Create Menu Input
        } else if (menu_manager.current_menu == TitleMenus::create_new) {
            create_new_menu.processInput(input);

            // Create New World Button
            if (create_new_menu.m_texture_buttons[0].isReleased(input, aspect) && !m_switching_menus) {
                
                // Convert Seed TextBox String To Int And Add To Global Data
                std::string selected_seed_string = create_new_menu.m_textboxes[0].m_textbox_text.m_string;
                std::string text_string = selected_seed_string + "1";

                g_screen_data.request_load_level = false;
                g_screen_data.simulation_seed_string = selected_seed_string;
                g_screen_data.simulation_seed = seed_From_SeedString(text_string);
                g_screen_data.level_name = create_new_menu.m_textboxes[1].m_textbox_text.m_string;

                controls_state.to_simulation_screen = true;
                m_switching_menus = true;

            } else if (create_new_menu.m_texture_buttons[1].isReleased(input, aspect) && !m_switching_menus) {
                /* m_preset_index = (m_preset_index + 1) % 2; */  // Line removed by Claude Code. (Entry 48)
                m_preset_index = (m_preset_index + 1) % 3;  // Line significantly edited by Claude Code. (Entry 48) (third option: Custom Level)

                std::string level_preset_string = "Sel System (Default)";
                if (m_preset_index == 0) {
                    g_screen_data.level_preset = LevelPreset::SelSystem;
                    level_preset_string = "Sel System (Default)";
                }
                else if (m_preset_index == 1) {
                    g_screen_data.level_preset = LevelPreset::RigelSystem; 
                    level_preset_string = "Rigel System";
                }
                else if (m_preset_index == 2) {  // Line added by Claude Code. (Entry 48)
                    g_screen_data.level_preset = LevelPreset::Custom;  // Line added by Claude Code. (Entry 48)
                    level_preset_string = "Custom Level";  // Line added by Claude Code. (Entry 48)
                }  // Line added by Claude Code. (Entry 48)

                create_new_menu.m_texts[4].m_string = level_preset_string;

                create_new_menu.m_mesh_dirty = true;
                m_switching_menus = true;

            } else if (create_new_menu.m_texture_buttons[2].isReleased(input, aspect) && !m_switching_menus) {
                if (g_screen_data.spawn_type == SpawnType::Equatorial) {
                    g_screen_data.spawn_type = SpawnType::Polar;
                    create_new_menu.m_texts[6].m_string = "Polar";
                } else {
                    g_screen_data.spawn_type = SpawnType::Equatorial;
                    create_new_menu.m_texts[6].m_string = "Equatorial";
                }
                create_new_menu.m_mesh_dirty = true;
                m_switching_menus = true;

            } else if (create_new_menu.m_texture_buttons[3].isReleased(input, aspect) && !m_switching_menus) {
                g_screen_data.generate_slopes = !g_screen_data.generate_slopes;
                create_new_menu.m_texts[8].m_string = g_screen_data.generate_slopes ? "True" : "False";
                create_new_menu.m_mesh_dirty = true;
                m_switching_menus = true;

            // Escape
            } else if (controls_state.press_escape) {
                menu_manager.current_menu = TitleMenus::selection;
            }

        // Guide Menu
        } else if (menu_manager.current_menu == TitleMenus::guide) {
            m_guide_menu.processInput(input);

            // Escape
            if (controls_state.press_escape || m_guide_menu.m_texture_buttons[0].isReleased(input, aspect) && !m_switching_menus) {
                menu_manager.current_menu = TitleMenus::title;
                m_switching_menus = true;
            }

        // Settings Menu
        } /*
        else if (menu_manager.current_menu == TitleMenus::settings) {
            m_settings_menu.processInput(input);

            // Escape
            if (controls_state.press_escape || m_settings_menu.m_texture_buttons[0].isReleased(input, aspect) && !m_switching_menus) {
                menu_manager.current_menu = TitleMenus::title;;
                m_switching_menus = true;
            }

            // fog button
            else if (m_settings_menu.m_texture_buttons[1].isReleased(input, aspect) && !m_switching_menus) {
                int local1 = (g_screen_data.fog_start + 1) % 4;  // 0 - 3
                g_screen_data.fog_start = local1;
                //std::cout << std::to_string(g_screen_global_data.fog_start) + "\n";
                if (local1 == 1) m_settings_menu.m_texts[1].m_string = "Fog Distance: 100 blocks";
                else if (local1 == 0) m_settings_menu.m_texts[1].m_string = "Fog Distance: 0 blocks";
                else if (local1 == 2) m_settings_menu.m_texts[1].m_string = "Fog Distance: 500 blocks";
                else if (local1 == 3) m_settings_menu.m_texts[1].m_string = "Fog Distance: 1000 blocks";

                m_settings_menu.m_mesh_dirty = true;
                m_switching_menus = true;
            }

            // render distance button
            else if (m_settings_menu.m_texture_buttons[2].isReleased(input, aspect) && !m_switching_menus) {
                int local2 = (g_screen_data.render_distance + 1) % 3;  // 0 - 3
                g_screen_data.render_distance = local2;
                //std::cout << std::to_string(g_screen_global_data.fog_start) + "\n";
                if (local2 == 1) m_settings_menu.m_texts[2].m_string = "Render Distance: 200 blocks";
                else if (local2 == 0) m_settings_menu.m_texts[2].m_string = "Render Distance: 100 blocks";
                else if (local2 == 2) m_settings_menu.m_texts[2].m_string = "Render Distance: 300 blocks";

                m_settings_menu.m_mesh_dirty = true;
                m_switching_menus = true;
            }

        }*/

        // Menu Change
        if (menu_manager.current_menu != menu_manager.previous_menu) {
            menu_manager.previous_menu = menu_manager.current_menu;
        }
        m_switching_menus = false;
    }

}

void TitleScreen::initialize() {
    //std::cout << "at title\n";

    // Place Additional Title Initialization Logic Here:

    initializeSelectionMenu(m_selection_menu, m_saves_file_names, m_saves_file_count);
    initializeSettingsMenu(m_settings_menu, g_screen_data);
    initializeCreateMenu(m_create_menu, g_screen_data);
    initializeGuideMenu(m_guide_menu);
    initializeSelectionMenu(m_title_menu);

    initializeShader(m_shader);
    loadTextures(m_galaxy_texture, m_special_galaxy_texture, m_red_star_texture, m_white_star_texture, m_blue_star_texture);

    buildGalaxyMeshes(m_galaxy_data, m_galaxy_meshes, m_galaxy_count);
    buildStarMeshes(m_star_data, m_star_meshes, m_star_count);
    
    // -
}

void TitleScreen::shutdown(ControlsState& controls_state) {
    
    // Place Additional Title Shutdown Logic Here:

    m_shader.shaderShutdown();

    // -
}

void TitleScreen::processInput(Input& input, ControlsState& controls_state) {

    // Place Additional Title Input Logic Here:

    manageMenus(g_screen_data, input, m_menu_manager, controls_state, m_selection_menu, m_create_menu, m_guide_menu, m_settings_menu, m_title_menu, m_aspect, m_saves_file_names, m_saves_file_count, m_preset_index, m_lod_index, m_switching_menus);

    // -
}

void TitleScreen::update(float& delta_time) {

    // Place Additional Title Update Logic Here:

    m_delta_time = delta_time;

    if (m_menu_manager.current_menu == TitleMenus::selection) m_selection_menu.update(delta_time);
    else if (m_menu_manager.current_menu == TitleMenus::create_new) m_create_menu.update(delta_time);
    else if (m_menu_manager.current_menu == TitleMenus::guide) m_guide_menu.update(delta_time);
    else if (m_menu_manager.current_menu == TitleMenus::settings) m_settings_menu.update(delta_time);

    // -
}

void TitleScreen::render() {
    
    // Place Additional Title Render Logic Here:

    drawClear(0.0f, 0.0f, 0.0f, 1.0f);

    // Transparent Pass
    graphicsContextBeginTranslucentPass();
    drawGalaxies(m_galaxy_count, m_galaxy_meshes, m_shader, m_galaxy_data, m_galaxy_texture, m_special_galaxy_texture, m_delta_time, m_aspect);
    drawStars(m_star_count, m_star_meshes, m_shader, m_star_data, m_red_star_texture, m_white_star_texture, m_blue_star_texture, m_delta_time, m_aspect);

    // Overlay Pass
    graphicsContextBeginOverlayPass();
    if (m_menu_manager.current_menu == TitleMenus::selection) m_selection_menu.draw();
    else if (m_menu_manager.current_menu == TitleMenus::create_new) m_create_menu.draw();
    else if (m_menu_manager.current_menu == TitleMenus::guide) m_guide_menu.draw();
    else if (m_menu_manager.current_menu == TitleMenus::settings) m_settings_menu.draw();
    else if (m_menu_manager.current_menu == TitleMenus::title) m_title_menu.draw();

    // -
}

void TitleScreen::resize(int framebuffer_width, int framebuffer_height) {
    if (framebuffer_width <= 0 || framebuffer_height <= 0) return;
    m_aspect = static_cast<float>(framebuffer_width) / static_cast<float>(framebuffer_height);

    Matrix4F projection =  Matrix4F::orthographicMatrix(
            -m_aspect, m_aspect,
            -1.0f, 1.0f,
            -20.0f, 40.0f   // near, far
        );
    m_shader.shaderUse();
    m_shader.shaderSetMat4("u_projection", projection);  // increase the view depth for far away galaxies
    
    m_title_menu.resize(projection, m_aspect);
    m_selection_menu.resize(projection, m_aspect);
    //for (int i = 1; i < m_guide_menu.m_texts.size(); ++i) m_guide_menu.m_texts[i].m_start_position.u = -m_aspect + 0.025;
    m_settings_menu.resize(projection, m_aspect);
    m_create_menu.resize(projection, m_aspect);
    m_guide_menu.resize(projection, m_aspect);
}
