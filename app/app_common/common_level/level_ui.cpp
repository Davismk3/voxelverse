#include "level_ui.hpp"

#include <algorithm>  // Line added by Claude Code. (Entry 39) (std::remove)

namespace {  // Line added by Claude Code. (Entry 37)

    // Icon Texture Face: the cube texture an icon shows: the front side, or the grass top for a grass soil drawn as a slope (no dirt)  // Line added by Claude Code. (Entry 38)
    int iconTextureFace(const CubeParameters& cube_parameters, bool place_half) {  // Line added by Claude Code. (Entry 38)
        return (place_half && cube_parameters.overlay == Overlay::GrassSide && cubeCanBeSloped(cube_parameters)) ? 0 : 2;  // Line added by Claude Code. (Entry 38) (0 = top, 2 = front)
    }  // Line added by Claude Code. (Entry 38)

    /* // Grass Icon Overlay: puts the grass side overlay over a full grass soil icon quad (top left, bottom left, bottom right, top right); overlay atlas cell u 0-1, v 14-15, grass along v = 15 */  // Line removed by Claude Code. (Entry 39)
    // Icon Overlay: puts the grass side overlay (cell u 0-1, grass along v = 15) or the spotlight bulb (cell u 3-4) over a full icon quad (top left, bottom left, bottom right, top right); overlay atlas row v 14-15  // Line significantly edited by Claude Code. (Entry 39)
    void setGrassOverlayIcon(Primitive& r_icon, const CubeParameters& cube_parameters, bool place_half) {  // Line added by Claude Code. (Entry 38)
        /* if (cube_parameters.overlay != Overlay::GrassSide || iconTextureFace(cube_parameters, place_half) == 0 || r_icon.vertices.size() != 4) return; */  // Line removed by Claude Code. (Entry 39)
        int cell_u = (cube_parameters.overlay == Overlay::GrassSide) ? 0 : (cube_parameters.overlay == Overlay::SpotlightBulb) ? 3 : -1;  // Line added by Claude Code. (Entry 39) (logs keep no overlay: their rings are only on the top and bottom)
        if (cell_u < 0 || iconTextureFace(cube_parameters, place_half) == 0 || r_icon.vertices.size() != 4) return;  // Line significantly edited by Claude Code. (Entry 39)
        /* setVertex_OverlayUVsIndices(r_icon.vertices[0], 0, 15); */  // Line removed by Claude Code. (Entry 39)
        setVertex_OverlayUVsIndices(r_icon.vertices[0], cell_u, 15);  // Line significantly edited by Claude Code. (Entry 39)
        /* setVertex_OverlayUVsIndices(r_icon.vertices[1], 0, 14); */  // Line removed by Claude Code. (Entry 39)
        setVertex_OverlayUVsIndices(r_icon.vertices[1], cell_u, 14);  // Line significantly edited by Claude Code. (Entry 39)
        /* setVertex_OverlayUVsIndices(r_icon.vertices[2], 1, 14); */  // Line removed by Claude Code. (Entry 39)
        setVertex_OverlayUVsIndices(r_icon.vertices[2], cell_u + 1, 14);  // Line significantly edited by Claude Code. (Entry 39)
        /* setVertex_OverlayUVsIndices(r_icon.vertices[3], 1, 15); */  // Line removed by Claude Code. (Entry 39)
        setVertex_OverlayUVsIndices(r_icon.vertices[3], cell_u + 1, 15);  // Line significantly edited by Claude Code. (Entry 39)
    }  // Line added by Claude Code. (Entry 38)

    // Half Icon: turns a cube icon quad (top left, bottom left, bottom right, top right) into a triangle for cubes placed as slopes, or into its bottom half for liquids placed as their half version  // Line added by Claude Code. (Entry 37)
    void setHalfIcon(Primitive& r_icon, const CubeParameters& cube_parameters, bool place_half) {  // Line added by Claude Code. (Entry 37)
        if (!place_half || r_icon.vertices.size() != 4) return;  // Line added by Claude Code. (Entry 37)
        if (cubeCanBeSloped(cube_parameters)) r_icon = trianglePrimitive(r_icon.vertices[1], r_icon.vertices[2], r_icon.vertices[3]);  // Line added by Claude Code. (Entry 37) (right angle at the bottom right, counter-clockwise like the quad)
        else if (cube_parameters.is_liquid && cube_parameters.half_version_id != CubeId::Air) {  // Line added by Claude Code. (Entry 37)
            for (int top_i : {0, 3}) {  // Line added by Claude Code. (Entry 37) (move each top corner halfway down to the bottom corner below it, texture included)
                const Vertex& bottom = r_icon.vertices[(top_i == 0) ? 1 : 2];  // Line added by Claude Code. (Entry 37)
                Vertex& r_top = r_icon.vertices[top_i];  // Line added by Claude Code. (Entry 37)
                r_top = Vertex(r_top.x, (r_top.y + bottom.y) * 0.5f, r_top.z, float(r_top.u), (float(r_top.v) + float(bottom.v)) * 0.5f);  // Line added by Claude Code. (Entry 37)
            }  // Line added by Claude Code. (Entry 37)
        }  // Line added by Claude Code. (Entry 37)
    }  // Line added by Claude Code. (Entry 37)

    // Hotbar Icon: the creative HUD's icon for hotbar slot i (slot positions match initializeHudMenu_Creative)  // Line added by Claude Code. (Entry 37)
    Primitive hotbarIconPrimitive(CubeId cube_id, int i, bool place_half) {  // Line added by Claude Code. (Entry 37)
        const CubeParameters& cube_data_shared = cubeParameters_From_CubeId(cube_id);  // Line added by Claude Code. (Entry 37)
        /* AtlasPositionUV cube_uv = getAtlasTextureUVs(*cube_data_shared.cube_texture[2]); */  // Line removed by Claude Code. (Entry 38)
        AtlasPositionUV cube_uv = getAtlasTextureUVs(*cube_data_shared.cube_texture[iconTextureFace(cube_data_shared, place_half)]);  // Line significantly edited by Claude Code. (Entry 38)
        float u0 = cube_uv.u * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);  // Line added by Claude Code. (Entry 37)
        float v0 = 1.0f - cube_uv.v * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);  // Line added by Claude Code. (Entry 37)
        float u1 = (cube_uv.u + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);  // Line added by Claude Code. (Entry 37)
        float v1 = 1.0f - (cube_uv.v + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);  // Line added by Claude Code. (Entry 37)
        Vector2F center = {-0.5f + i * 0.1f, -0.8f};  // Line added by Claude Code. (Entry 37)
        float size = 0.04f;  // Line added by Claude Code. (Entry 37)
        Primitive icon = quadrilateralPrimitive(  // Line added by Claude Code. (Entry 37)
            {center.u - size, center.v + size, 0, u0, v0},  // Line added by Claude Code. (Entry 37)
            {center.u - size, center.v - size, 0, u0, v1},  // Line added by Claude Code. (Entry 37)
            {center.u + size, center.v - size, 0, u1, v1},  // Line added by Claude Code. (Entry 37)
            {center.u + size, center.v + size, 0, u1, v0}  // Line added by Claude Code. (Entry 37)
        );  // Line added by Claude Code. (Entry 37)
        setGrassOverlayIcon(icon, cube_data_shared, place_half);  // Line added by Claude Code. (Entry 38)
        setHalfIcon(icon, cube_data_shared, place_half);  // Line added by Claude Code. (Entry 37)
        /* if (cube_data_shared.overlay == Overlay::NONE) setPrimitive_VoxelverseTint(icon, cube_data_shared.tint); */  // Line removed by Claude Code. (Entry 38)
        /* if (cube_data_shared.overlay == Overlay::NONE || cube_data_shared.overlay == Overlay::GrassSide) setPrimitive_VoxelverseTint(icon, cube_data_shared.tint); */  // Line removed by Claude Code. (Entry 39)
        if (cube_data_shared.overlay == Overlay::NONE || cube_data_shared.overlay == Overlay::GrassSide || cube_data_shared.overlay == Overlay::SpotlightBulb) setPrimitive_VoxelverseTint(icon, cube_data_shared.tint);  // Line significantly edited by Claude Code. (Entry 39) (with an overlay the shader tints only the overlay: the grass, or the spotlight bulb)
        return icon;  // Line added by Claude Code. (Entry 37)
    }  // Line added by Claude Code. (Entry 37)
}  // Line added by Claude Code. (Entry 37)

namespace Initialize {

    void initializeHudMenu_Survival(SimulationData& r_data, SimulationMenus& r_menus, SimulationShaders& r_shaders, SimulationTextures& r_textures) {

        // Five Item Slots
        Panel item_slot_panel;
        item_slot_panel.m_panel_config.height = 0.05f;
        item_slot_panel.m_panel_config.width = 0.05f;
        Vector2F item_square_pos = {-0.9f, -0.9f};
        item_slot_panel.m_panel_config.pixel_size = 150.0f;
        item_slot_panel.m_panel_config.center_position = item_square_pos;
        item_slot_panel.m_panel_config.follows_cursor = false;
        item_slot_panel.m_panel_config.tint = {UI_BRIGHTNESS, UI_BRIGHTNESS, UI_BRIGHTNESS};
        item_slot_panel.m_panel_config.opacity = 0.5f;

        for (int i = 0; i < 5; ++i) {
            // position updated in resize
            r_menus.survival_hud_menu.addPanel(item_slot_panel);

        }

        Text items_text;
        items_text.m_start_position = {0.0f, -0.9f + 0.1f};
        items_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::LeftToRight,
            .has_shadow = true 
        };
        items_text.m_string = "Item Slots:";
        r_menus.survival_hud_menu.addText(items_text);

        // Two Block Slots
        Vector2F block_square_pos = {r_data.aspect - item_slot_panel.m_panel_config.width * 4.0f, -0.9f};
        
        Panel block_slot_panel;
        block_slot_panel.m_panel_config.pixel_size = 150.0f;
        block_slot_panel.m_panel_config.center_position = block_square_pos;
        block_slot_panel.m_panel_config.height = 0.05f;
        block_slot_panel.m_panel_config.width = 0.05f;
        block_slot_panel.m_panel_config.follows_cursor = false;
        block_slot_panel.m_panel_config.tint = {UI_BRIGHTNESS, UI_BRIGHTNESS, UI_BRIGHTNESS};
        block_slot_panel.m_panel_config.opacity = 0.5f;

        for (int i = 0; i < 2; ++i) {
            block_slot_panel.m_panel_config.center_position.u = item_square_pos.u + i;
            r_menus.survival_hud_menu.addPanel(block_slot_panel);
        }

        Text blocks_text;
        blocks_text.m_start_position = {0.0f, -0.9f + 0.1f};
        blocks_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::RightToLeft,
            .has_shadow = true
        };
        blocks_text.m_string = "Block Slots:";
        r_menus.survival_hud_menu.addText(blocks_text);

        // Crosshair
        float crosshair_half_size = 0.005;
        Primitive crosshair_primitive = quadrilateralPrimitive(
            {0.0f - crosshair_half_size, 0.0f + crosshair_half_size, 0.0f, 1.0f, 1.0f},
            {0.0f - crosshair_half_size, 0.0f - crosshair_half_size, 0.0f, 0.0f, 0.0f},
            {0.0f + crosshair_half_size, 0.0f - crosshair_half_size, 0.0f, 1.0f, 0.0f},
            {0.0f + crosshair_half_size, 0.0f + crosshair_half_size, 0, 0.0f, 1.0f}
        );
        setPrimitive_VoxelverseTint(crosshair_primitive, TintName::White);

        r_menus.survival_hud_menu.addBasicQuad({ .quad_primitive = crosshair_primitive, .opacity = 0.75f });
        
        r_menus.survival_hud_menu.initialize(&r_textures.block_atlas, "app/app_assets/shaders/voxelverse.vert", "app/app_assets/shaders/voxelverse.frag");
        r_menus.survival_hud_menu.buildMesh();

        
    }

    // Initialize Inventory
    /* void initializeInventoryMenu_Creative(SimulationData& r_data, SimulationMenus& r_menus, SimulationShaders& r_shaders, SimulationTextures& r_textures, bool rebuild) { */  // Line removed by Claude Code. (Entry 36)
    void initializeInventoryMenu_Creative(SimulationData& r_data, SimulationMenus& r_menus, SimulationShaders& r_shaders, SimulationTextures& r_textures, bool rebuild, bool place_half) {  // Line significantly edited by Claude Code. (Entry 36) (place_half: draw half icons and the Half label)
        std::vector<CubeId> inventory;
        if (r_data.inventory_tab == 0) inventory = PlayerInventoryCubeIds0;
        else inventory = PlayerInventoryCubeIds1;

        int available_cubes_count = inventory.size();

        float half_size = 0.035f;
        int row = 0;
        int row_length = 20;
        // Row Layout: INVENTORY_ROW_BREAK starts a new row; the rows widen to fit the longest one instead of wrapping it  // Line added by Claude Code. (Entry 39)
        int inventory_rows = 0;  // Line added by Claude Code. (Entry 39)
        int longest_row = 0;  // Line added by Claude Code. (Entry 39)
        int current_row = 0;  // Line added by Claude Code. (Entry 39)
        for (CubeId inventory_cube_id : inventory) {  // Line added by Claude Code. (Entry 39)
            if (inventory_cube_id == INVENTORY_ROW_BREAK) { current_row = 0; continue; }  // Line added by Claude Code. (Entry 39)
            if (current_row == 0) ++inventory_rows;  // Line added by Claude Code. (Entry 39)
            longest_row = std::max(longest_row, ++current_row);  // Line added by Claude Code. (Entry 39)
        }  // Line added by Claude Code. (Entry 39)
        row_length = std::max(row_length, longest_row);  // Line added by Claude Code. (Entry 39) (21 for the soil row; the colors tab stays at 20)
        float step = 0.09f;
        float row_start = -(row_length + 1) * step * 0.5f;
        float column_start = 0.5f;
        Vector2F inventory_square_pos = {row_start, column_start};

        // Background 
        Panel background_panel;
        background_panel.m_panel_config.pixel_size = 1.0f;
        /* background_panel.m_panel_config.center_position = {0.0f, 0.0f}; */  // Line removed by Claude Code. (Entry 35)
        /* background_panel.m_panel_config.height = 0.5f; */  // Line removed by Claude Code. (Entry 35)
        /* int inventory_rows = (available_cubes_count + row_length - 1) / row_length; */  // Line removed by Claude Code. (Entry 39) (counted in the row layout pass above)
        float background_top = column_start + 0.09f;  // Line added by Claude Code. (Entry 35) (leaves a header strip above the first row for the buttons)
        float background_bottom = column_start - (inventory_rows + 1) * step;  // Line added by Claude Code. (Entry 35) (fits the rows instead of a fixed height)
        background_panel.m_panel_config.center_position = {0.0f, (background_top + background_bottom) * 0.5f};  // Line significantly edited by Claude Code. (Entry 35)
        background_panel.m_panel_config.height = (background_top - background_bottom) * 0.5f;  // Line significantly edited by Claude Code. (Entry 35)
        background_panel.m_panel_config.width = std::abs(row_start);
        background_panel.m_panel_config.follows_cursor = false;
        background_panel.m_panel_config.tint = {UI_BRIGHTNESS, UI_BRIGHTNESS, UI_BRIGHTNESS};
        background_panel.m_panel_config.opacity = 0.5f;
        r_menus.inventory_menu.addPanel(background_panel);

        // Cursor Text Cube Name
        Text cube_name_text;
        cube_name_text.m_start_position = {0.0f, 0.035f};
        cube_name_text.m_config = {
            .size = 0.025f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::LeftToRight,
            .shadow_color = {0.0f, 0.0f, 0.0f},
            .has_shadow = true,
            .has_background = true,
            .background_color = {0.0f, 0.0f, 0.0f},
            .background_opacity = 0.5f,
        };
        cube_name_text.m_string = "";  // initially nothing
        cube_name_text.follows_cursor = true;
        r_menus.inventory_menu.addText(cube_name_text);

        // Cursor Text Cube Description
        Text cube_desc_text;
        cube_desc_text.m_start_position = {0.0f, 0.005f};
        cube_desc_text.m_config = {
            .size = 0.025f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::LeftToRight,
            .shadow_color = {0.0f, 0.0f, 0.0f},
            .has_shadow = true,
            .has_background = false,
            .background_color = {0.0f, 0.0f, 0.0f},
            .background_opacity = 0.5f,
        };
        cube_desc_text.m_string = "";  // initially nothing
        cube_desc_text.follows_cursor = true;
        r_menus.inventory_menu.addText(cube_desc_text);

        // Background
        float background_size = 0.6f;
        Vector2F hotbar_square_pos = {0.0, column_start - background_size};
        Primitive background_quad_primiitve = quadrilateralPrimitive(
            {hotbar_square_pos.u - row_start, hotbar_square_pos.v + background_size, 0, 1.0f, 1.0f},
            {hotbar_square_pos.u - row_start, hotbar_square_pos.v - background_size, 0, 0.0f, 0.0f},
            {hotbar_square_pos.u + row_start, hotbar_square_pos.v - background_size, 0, 1.0f, 0.0f},
            {hotbar_square_pos.u + row_start, hotbar_square_pos.v + background_size, 0, 0.0f, 1.0f}
        );
        setPrimitive_ArtificialLight(background_quad_primiitve, 4, 4, 4);

        r_menus.inventory_menu.addBasicQuad({
            .quad_primitive = background_quad_primiitve,
            .opacity = 0.0f
        });

        // Cubes In Inventory
        int column = row_length;  // Line added by Claude Code. (Entry 39) (forces a new row on the first cube)
        for (int i = 0; i < available_cubes_count; ++i) {

            // Shift Position
            if (inventory[i] == INVENTORY_ROW_BREAK) { column = row_length; continue; }  // Line added by Claude Code. (Entry 39) (the next cube starts a new row; no button is added, so buttons still match the break-free list in menusInputProcess)
            /* if (i % row_length == 0) { */  // Line removed by Claude Code. (Entry 39)
            if (column == row_length) {  // Line significantly edited by Claude Code. (Entry 39)
                ++row;
                inventory_square_pos.u = row_start;
                column = 0;  // Line added by Claude Code. (Entry 39)
            } else {
                inventory_square_pos.u += step;
            }
            ++column;  // Line added by Claude Code. (Entry 39)
            inventory_square_pos.v = column_start - row * step;

            // Pull Data
            CubeId cube_id = inventory[i];
            const CubeParameters& cube_data_shared = cubeParameters_From_CubeId(cube_id);
            /* CubeTexture cube_texture = *(cube_data_shared.cube_texture[2]); */  // Line removed by Claude Code. (Entry 38)
            CubeTexture cube_texture = *(cube_data_shared.cube_texture[iconTextureFace(cube_data_shared, place_half)]);  // Line significantly edited by Claude Code. (Entry 38)
            AtlasPositionUV cube_uv = getAtlasTextureUVs(cube_texture);

            // Texture UVs
            float u0 = cube_uv.u * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
            float v0 = 1.0f - cube_uv.v * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
            float u1 = (cube_uv.u + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
            float v1 = 1.0f - (cube_uv.v + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);

            // Texture Cube
            Primitive cube_quad_primiitve = quadrilateralPrimitive(
                {inventory_square_pos.u - half_size + step, inventory_square_pos.v + half_size, 0, u0, v0},
                {inventory_square_pos.u - half_size + step, inventory_square_pos.v - half_size, 0, u0, v1},
                {inventory_square_pos.u + half_size + step, inventory_square_pos.v - half_size, 0, u1, v1},
                {inventory_square_pos.u + half_size + step, inventory_square_pos.v + half_size, 0, u1, v0}
            );

            /* // Half Geometry Icon: a triangle for cubes placed as slopes, the bottom half for liquids placed as their half version (same rules as placeCube) */  // Line removed by Claude Code. (Entry 37) (replaced by setHalfIcon, which uses the same rule as placeCube)
            /* bool icon_is_slope = place_half && (cube_data_shared.cube_group == CubeGroup::Solid || cube_data_shared.cube_group == CubeGroup::Loose) && cube_id != CubeId::Spotlight && cube_id != CubeId::Spotlight_Red; */  // Line removed by Claude Code. (Entry 37)
            /* bool icon_is_slab = place_half && cube_data_shared.is_liquid && cube_data_shared.half_version_id != CubeId::Air; */  // Line removed by Claude Code. (Entry 37)
            /* if (icon_is_slope) cube_quad_primiitve = trianglePrimitive( */  // Line removed by Claude Code. (Entry 37)
            /*     {inventory_square_pos.u - half_size + step, inventory_square_pos.v - half_size, 0, u0, v1}, */  // Line removed by Claude Code. (Entry 37)
            /*     {inventory_square_pos.u + half_size + step, inventory_square_pos.v - half_size, 0, u1, v1}, */  // Line removed by Claude Code. (Entry 37)
            /*     {inventory_square_pos.u + half_size + step, inventory_square_pos.v + half_size, 0, u1, v0} */  // Line removed by Claude Code. (Entry 37)
            /* ); */  // Line removed by Claude Code. (Entry 37)
            /* else if (icon_is_slab) cube_quad_primiitve = quadrilateralPrimitive( */  // Line removed by Claude Code. (Entry 37)
            /*     {inventory_square_pos.u - half_size + step, inventory_square_pos.v, 0, u0, (v0 + v1) * 0.5f}, */  // Line removed by Claude Code. (Entry 37)
            /*     {inventory_square_pos.u - half_size + step, inventory_square_pos.v - half_size, 0, u0, v1}, */  // Line removed by Claude Code. (Entry 37)
            /*     {inventory_square_pos.u + half_size + step, inventory_square_pos.v - half_size, 0, u1, v1}, */  // Line removed by Claude Code. (Entry 37)
            /*     {inventory_square_pos.u + half_size + step, inventory_square_pos.v, 0, u1, (v0 + v1) * 0.5f} */  // Line removed by Claude Code. (Entry 37)
            /* ); */  // Line removed by Claude Code. (Entry 37)
            setGrassOverlayIcon(cube_quad_primiitve, cube_data_shared, place_half);  // Line added by Claude Code. (Entry 38)
            setHalfIcon(cube_quad_primiitve, cube_data_shared, place_half);  // Line added by Claude Code. (Entry 37)

            if (cube_data_shared.emission_black_level > 0) setPrimitive_ArtificialLight(
                cube_quad_primiitve,
                BLACK_LIGHT_CUBES_COLOR.x,
                BLACK_LIGHT_CUBES_COLOR.y,
                BLACK_LIGHT_CUBES_COLOR.z
            );
            setPrimitive_NaturalLight_AffectedBy(cube_quad_primiitve, false);
            /* if (cube_data_shared.overlay == Overlay::NONE) setPrimitive_VoxelverseTint(cube_quad_primiitve, cube_data_shared.tint); */  // Line removed by Claude Code. (Entry 38)
            /* if (cube_data_shared.overlay == Overlay::NONE || cube_data_shared.overlay == Overlay::GrassSide) setPrimitive_VoxelverseTint(cube_quad_primiitve, cube_data_shared.tint); */  // Line removed by Claude Code. (Entry 39)
            if (cube_data_shared.overlay == Overlay::NONE || cube_data_shared.overlay == Overlay::GrassSide || cube_data_shared.overlay == Overlay::SpotlightBulb) setPrimitive_VoxelverseTint(cube_quad_primiitve, cube_data_shared.tint);  // Line significantly edited by Claude Code. (Entry 39) (with an overlay the shader tints only the overlay: the grass, or the spotlight bulb)
            r_menus.inventory_menu.addTextureQuad({.quad_primitive = cube_quad_primiitve, .opacity = 1.0f});
            
            // Cube Button
            Button cube_button;
            cube_button.m_position = {inventory_square_pos.u + step, inventory_square_pos.v};
            cube_button.m_config = {
                .height = half_size,
                .width = half_size,
                .held_color = {0.5f, 0.5f, 0.5f},
                .hover_color = {0.0f, 0.0f, 0.0f},
                .idle_color = {0.4f, 0.4f, 0.4f},
                .opacity = 0.0f
            };
            r_menus.inventory_menu.addButton(cube_button);

            Panel cube_panel;
            cube_panel.m_panel_config.pixel_size = 150.0f;
            cube_panel.m_panel_config.center_position = {inventory_square_pos.u + step, inventory_square_pos.v};
            cube_panel.m_panel_config.height = half_size * 0.9f;
            cube_panel.m_panel_config.width = half_size * 0.9f;
            cube_panel.m_panel_config.follows_cursor = false;
            cube_panel.m_panel_config.tint = {UI_BRIGHTNESS, UI_BRIGHTNESS, UI_BRIGHTNESS};
            cube_panel.m_panel_config.opacity = 0.5f;
            cube_panel.m_panel_config.inverted = true;
            r_menus.inventory_menu.addPanel(cube_panel);
        }

        // Geometry Button
        TexturedButton geometry_button;
        Text geometry_text;
        // -
        /* geometry_button.m_type = TexturedButtonType::Large; */  // Line removed by Claude Code. (Entry 35)
        /* geometry_button.m_position = {0.0f, 0.85f}; */  // Line removed by Claude Code. (Entry 35)
        geometry_button.m_type = TexturedButtonType::Small;  // Line significantly edited by Claude Code. (Entry 35) (58x12 texture, sized below to match)
        geometry_button.m_position = {row_start + step + 0.15f, column_start + 0.01f};  // Line significantly edited by Claude Code. (Entry 35) (header strip, left-aligned with the first column)
        geometry_button.m_config = {
            /* .height = 0.075 * 0.75f, */  // Line removed by Claude Code. (Entry 35)
            /* .width = 0.075f * 10.0f * 0.75f, */  // Line removed by Claude Code. (Entry 35)
            .height = 0.04f,  // Line significantly edited by Claude Code. (Entry 35)
            .width = 0.04f * 58.0f / 12.0f,  // Line significantly edited by Claude Code. (Entry 35) (keeps the Small texture's aspect ratio)
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.75f, 0.75f, 0.75f},
            .opacity = 1.0f,
        };
        geometry_text.m_start_position = geometry_button.m_position;
        geometry_text.m_config = {
            /* .size = 0.05f * 0.75f, */  // Line removed by Claude Code. (Entry 35)
            .size = 0.03f,  // Line significantly edited by Claude Code. (Entry 35) ("Geometry: Cube" fits inside the smaller button)
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true,
        };
        /* geometry_text.m_string = "Geometry: Cube"; */  // Line removed by Claude Code. (Entry 36)
        geometry_text.m_string = (place_half) ? "Geometry: Half (R to rotate)" : "Geometry: Cube";  // Line significantly edited by Claude Code. (Entry 36)

        r_menus.inventory_menu.addTexturedButton(geometry_button);
        r_menus.inventory_menu.addText(geometry_text);

        // Next Tab Button  // Line added by Claude Code. (Entry 33)
        TexturedButton next_button;  // Line added by Claude Code. (Entry 33) (m_texture_buttons[1]; a plain Button would shift the cube button indices)
        Text next_text;  // Line added by Claude Code. (Entry 33)
        // -  // Line added by Claude Code. (Entry 33)
        next_button.m_type = TexturedButtonType::Large;  // Line added by Claude Code. (Entry 33)
        /* next_button.m_position = {0.0f, -0.85f}; */  // Line removed by Claude Code. (Entry 35)
        next_button.m_position = {-geometry_button.m_position.u, geometry_button.m_position.v};  // Line significantly edited by Claude Code. (Entry 35) (header strip, mirrored to the right side)
        next_button.m_config = geometry_button.m_config;  // Line added by Claude Code. (Entry 33)
        next_text.m_start_position = next_button.m_position;  // Line added by Claude Code. (Entry 33)
        next_text.m_config = geometry_text.m_config;  // Line added by Claude Code. (Entry 33)
        /* next_text.m_string = "Next"; */  // Line removed by Claude Code. (Entry 35)
        next_text.m_string = "Next Tab";  // Line slightly edited by Claude Code. (Entry 35)

        r_menus.inventory_menu.addTexturedButton(next_button);  // Line added by Claude Code. (Entry 33)
        r_menus.inventory_menu.addText(next_text);  // Line added by Claude Code. (Entry 33)

        // Tab Label  // Line added by Claude Code. (Entry 35)
        Text tab_text;  // Line added by Claude Code. (Entry 35) (m_texts[4], centered between the two buttons)
        tab_text.m_start_position = {0.0f, geometry_button.m_position.v};  // Line added by Claude Code. (Entry 35)
        tab_text.m_config = geometry_text.m_config;  // Line added by Claude Code. (Entry 35)
        tab_text.m_string = "Tab " + std::to_string(r_data.inventory_tab + 1) + " / 2";  // Line added by Claude Code. (Entry 35)
        r_menus.inventory_menu.addText(tab_text);  // Line added by Claude Code. (Entry 35)

        if (!rebuild) r_menus.inventory_menu.initialize(&r_textures.block_atlas, "app/app_assets/shaders/voxelverse.vert", "app/app_assets/shaders/voxelverse.frag");
        if (!rebuild) r_menus.inventory_menu.setTextureUnit("u_texture_3", 2);  // Line added by Claude Code. (Entry 38) (overlay atlas, bound to unit 2 in level_render.cpp)
        r_menus.inventory_menu.buildMesh();
    }

    // HUD Initialize
    void initializeHudMenu_Creative(Player& r_player, Menu& r_hud_menu, Shader& r_hud_shader, Texture& r_texture_atlas) {
        
        // Hotbar Squares
        Vector2F hotbar_square_pos = {-0.5f, -0.8f};
        float half_size = 0.05f;
        /* for (int i = 0; i < 10; ++i) { */  // Line removed by Claude Code. (Entry 33)
            /* float step = 0.1f; */  // Line removed by Claude Code. (Entry 33)
            /* Primitive basic_quad_primiitve = quadrilateralPrimitive( */  // Line removed by Claude Code. (Entry 33)
                /* {hotbar_square_pos.u - half_size + i * step, hotbar_square_pos.v + half_size, 0, 1.0f, 1.0f}, */  // Line removed by Claude Code. (Entry 33)
                /* {hotbar_square_pos.u - half_size + i * step, hotbar_square_pos.v - half_size, 0, 0.0f, 0.0f}, */  // Line removed by Claude Code. (Entry 33)
                /* {hotbar_square_pos.u + half_size + i * step, hotbar_square_pos.v - half_size, 0, 1.0f, 0.0f}, */  // Line removed by Claude Code. (Entry 33)
                /* {hotbar_square_pos.u + half_size + i * step, hotbar_square_pos.v + half_size, 0, 0.0f, 1.0f} */  // Line removed by Claude Code. (Entry 33)
            /* ); */  // Line removed by Claude Code. (Entry 33)
            /* setPrimitive_VoxelverseTint(basic_quad_primiitve, TintName::DarkGray); */  // Line removed by Claude Code. (Entry 33)

            /* r_hud_menu.addBasicQuad({ .quad_primitive = basic_quad_primiitve, .opacity = 0.5f }); */  // Line removed by Claude Code. (Entry 33)
        /* } */  // Line removed by Claude Code. (Entry 33)
        Panel hotbar_slot_panel;  // Line added by Claude Code. (Entry 33)
        hotbar_slot_panel.m_panel_config.pixel_size = 150.0f;  // Line added by Claude Code. (Entry 33)
        /* hotbar_slot_panel.m_panel_config.height = half_size; */  // Line removed by Claude Code. (Entry 35)
        /* hotbar_slot_panel.m_panel_config.width = half_size; */  // Line removed by Claude Code. (Entry 35)
        hotbar_slot_panel.m_panel_config.height = half_size * 0.67f;  // Line significantly edited by Claude Code. (Entry 35) (the border adds width * height * pixel_size / 12 per side: 0.0335 + 0.014 = 0.0475, under half the 0.1 step)
        hotbar_slot_panel.m_panel_config.width = half_size * 0.67f;  // Line significantly edited by Claude Code. (Entry 35)
        hotbar_slot_panel.m_panel_config.follows_cursor = false;  // Line added by Claude Code. (Entry 33)
        hotbar_slot_panel.m_panel_config.tint = {UI_BRIGHTNESS, UI_BRIGHTNESS, UI_BRIGHTNESS};  // Line added by Claude Code. (Entry 33)
        hotbar_slot_panel.m_panel_config.opacity = 0.5f;  // Line added by Claude Code. (Entry 33)
        for (int i = 0; i < 10; ++i) {  // Line added by Claude Code. (Entry 33)
            hotbar_slot_panel.m_panel_config.center_position = {hotbar_square_pos.u + i * 0.1f, hotbar_square_pos.v};  // Line added by Claude Code. (Entry 33) (same 0.1 step as the cube icons)
            r_hud_menu.addPanel(hotbar_slot_panel);  // Line added by Claude Code. (Entry 33)
        }  // Line added by Claude Code. (Entry 33)

        /* Vector2F cube_selection_pos = {-0.5f, -0.8f}; */  // Line removed by Claude Code. (Entry 37)
        /* float cube_selection_size = 0.04f; */  // Line removed by Claude Code. (Entry 37)
        for (int i = 0; i < 10; ++i) {
            /* AtlasPositionUV cube_uv = getAtlasTextureUVs(*cubeParameters_From_CubeId(r_player.player_state.m_player_hotbar_creative[i]).cube_texture[2]);  // visualized texture is the front side of the cube */  // Line removed by Claude Code. (Entry 37) (moved into hotbarIconPrimitive, shared with the hotbar update and the Geometry toggle)
            /* float u0 = cube_uv.u * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
            /* float v0 = 1.0f - cube_uv.v * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
            /* float u1 = (cube_uv.u + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
            /* float v1 = 1.0f - (cube_uv.v + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
            /* float step = 0.1f; */  // Line removed by Claude Code. (Entry 37)
            /* Primitive cube_selection_primiitve = quadrilateralPrimitive( */  // Line removed by Claude Code. (Entry 37)
            /*     {cube_selection_pos.u - cube_selection_size + i * step, cube_selection_pos.v + cube_selection_size, 0, u0, v0}, */  // Line removed by Claude Code. (Entry 37)
            /*     {cube_selection_pos.u - cube_selection_size + i * step, cube_selection_pos.v - cube_selection_size, 0, u0, v1}, */  // Line removed by Claude Code. (Entry 37)
            /*     {cube_selection_pos.u + cube_selection_size + i * step, cube_selection_pos.v - cube_selection_size, 0, u1, v1}, */  // Line removed by Claude Code. (Entry 37)
            /*     {cube_selection_pos.u + cube_selection_size + i * step, cube_selection_pos.v + cube_selection_size, 0, u1, v0} */  // Line removed by Claude Code. (Entry 37)
            /* ); */  // Line removed by Claude Code. (Entry 37)
            /* CubeId cube_id = r_player.player_state.m_player_hotbar_creative[i]; */  // Line removed by Claude Code. (Entry 37)
            /* const CubeParameters& cube_data_shared = cubeParameters_From_CubeId(cube_id); */  // Line removed by Claude Code. (Entry 37)
            /* if (cube_data_shared.overlay == Overlay::NONE) setPrimitive_VoxelverseTint(cube_selection_primiitve, cube_data_shared.tint); */  // Line removed by Claude Code. (Entry 37)
            /* r_hud_menu.addTextureQuad({ .quad_primitive = cube_selection_primiitve, .opacity = 1.0f }); */  // Line removed by Claude Code. (Entry 37)
            r_hud_menu.addTextureQuad({ .quad_primitive = hotbarIconPrimitive(r_player.player_state.m_player_hotbar_creative[i], i, r_player.player_state.player_place_half), .opacity = 1.0f });  // Line significantly edited by Claude Code. (Entry 37)
        }

        // Crosshair
        float crosshair_half_size = 0.005;
        Primitive crosshair_primitive = quadrilateralPrimitive(
            {0.0f - crosshair_half_size, 0.0f + crosshair_half_size, 0.0f, 1.0f, 1.0f},
            {0.0f - crosshair_half_size, 0.0f - crosshair_half_size, 0.0f, 0.0f, 0.0f},
            {0.0f + crosshair_half_size, 0.0f - crosshair_half_size, 0.0f, 1.0f, 0.0f},
            {0.0f + crosshair_half_size, 0.0f + crosshair_half_size, 0, 0.0f, 1.0f}
        );
        setPrimitive_VoxelverseTint(crosshair_primitive, TintName::White);

        r_hud_menu.addBasicQuad({ .quad_primitive = crosshair_primitive, .opacity = 0.75f });

        r_hud_menu.initialize(&r_texture_atlas, "app/app_assets/shaders/voxelverse.vert", "app/app_assets/shaders/voxelverse.frag");
        r_hud_menu.setTextureUnit("u_texture_3", 2);  // Line added by Claude Code. (Entry 38) (overlay atlas, bound to unit 2 in level_render.cpp)
        r_hud_menu.buildMesh();
    }

    // Pause Menu Init.
    void initializePauseMenu(Menu& r_pause_menu, Player& r_player) {

        // Controls
        Text controls1;
        controls1.m_start_position = {0.0f, 0.9f};
        controls1.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        controls1.m_string = "Controls:";
        r_pause_menu.addText(controls1);
        // -
        Text controls2;
        controls2.m_start_position = {0.0f, 0.8f};
        controls2.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        controls2.m_string = "[Move] Horizontally: WASD, Up: Space, Down: Shift";
        r_pause_menu.addText(controls2);
        // -
        Text controls3;
        controls3.m_start_position = {0.0f, 0.7f};
        controls3.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        controls3.m_string = "[Toggle] Fly: F, Fly Speed: R, Pause: Escape, Debug: Q, Hotbar: I, Inventory: E";
        r_pause_menu.addText(controls3);
        // -
        Text controls4;
        controls4.m_start_position = {0.0f, 0.6f};
        controls4.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        controls4.m_string = "[Block] Destroy: Left Click, Place: Right Click / Right Command";
        r_pause_menu.addText(controls4);

        // Resume
        TexturedButton resume_button;
        Text resume_text;
        // -
        resume_button.m_type = TexturedButtonType::Large;
        resume_button.m_position = {0.0f, 0.0f};
        resume_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.5f, 0.5f, 0.5f},
            .opacity = 0.75f,
        };
        // -
        resume_text.m_start_position = resume_button.m_position;
        resume_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        resume_text.m_string = "Resume";
        // -
        r_pause_menu.addTexturedButton(resume_button);
        r_pause_menu.addText(resume_text);

        // Exit
        TexturedButton exit_button;
        Text exit_text;
        // -
        exit_button.m_type = TexturedButtonType::Large;
        exit_button.m_position = {0.0f, -0.2f};
        exit_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.5f, 0.5f, 0.5f},
            .opacity = 0.75f,
        };
        // -
        exit_text.m_start_position = exit_button.m_position;
        exit_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        exit_text.m_string = "Save & Exit";
        // -
        r_pause_menu.addTexturedButton(exit_button);
        r_pause_menu.addText(exit_text);

        // Game Mode
        TexturedButton mode_button;
        Text mode_text;
        // -
        mode_button.m_type = TexturedButtonType::Large;
        mode_button.m_position = {0.0f, -0.4f};
        mode_button.m_config = {
            .height = 0.075 * 0.75f,
            .width = 0.075f * 10.0f * 0.75f,
            .held_color = {0.0f, 0.0f, 1.0f},
            .hover_color = {0.0f, 0.0f, 0.5f},
            .idle_color = {0.5f, 0.5f, 0.5f},
            .opacity = 0.75f,
        };
        // -
        mode_text.m_start_position = mode_button.m_position;
        mode_text.m_config = {
            .size = 0.05f, 
            .color = {1.0f, 1.0f, 1.0f}, 
            .positioning = TextPositioning::Centered,
            .has_shadow = true
        };
        mode_text.m_string = "Game Mode: Creative";
        if (r_player.player_state.game_mode == GameMode::Creative) mode_text.m_string = "Game Mode: Creative";
        else if (r_player.player_state.game_mode == GameMode::Survival) mode_text.m_string = "Game Mode: Survival";
        // -
        r_pause_menu.addTexturedButton(mode_button);
        r_pause_menu.addText(mode_text);

        r_pause_menu.initialize();
        r_pause_menu.buildMesh();
    }

    // Debug Menu Init.
    void initializeDebugMenu(Menu& r_debug_menu, int debug_menu_lines, float aspect) {
        float screen_x = -1.0f;
        float screen_y = 0.95f;

        // Add Each Line
        for (int i = 0; i < debug_menu_lines; i++) {
            Text text_line;
            text_line.m_start_position = {screen_x, screen_y - float(i) * 0.035f};

            bool has_background = true;
            if (i == 1 || i == 9 || i == 16) has_background = false;

            text_line.m_config = {
                .size = 0.025f, 
                .color = {1.0f, 1.0f, 1.0f}, 
                .positioning = TextPositioning::LeftToRight,
                .shadow_color = {0.0f, 0.0f, 0.0f},
                .has_shadow = true,
                .has_background = has_background,
                .background_color = {0.0f, 0.0f, 0.0f},
                .background_opacity = 0.5f,
            };
            text_line.m_string = "";  // initially nothing
            r_debug_menu.addText(text_line);
        }
        r_debug_menu.initialize();
        r_debug_menu.buildMesh();
    }
}

namespace Update {

    // Debug Menu Update
    void updateDebugMenu(Level& r_level, Player& r_player, SimulationData& r_data, Menu& m_debug_menu, GlobalScreenData& g_screen_data, float& g_delta_time) {
        if (r_data.time_menu_update_elapsed > 0.1f) {
            Vector3D world_position;
            Vector3I world_position_projected;
            float polar_coord;
            std::ostringstream polar_stream;
            ChunkId chunk_id;
            SurfaceFields surface_fields;
            Climate climate;
            SeasonInNorth season;
            int continent_id;
            CubeParameters cube_data_shared;
            CubeState cube_data_unique;

            // Initialize Strings
            std::string world_name_str = "N/A";
            std::string world_face_str = "";
            std::string world_face_name_str = "N/A";
            std::string world_position_str = "N/A";
            std::string world_chunk_str = "N/A";
            std::string latitude_str = "N/A";
            std::string climate_str = "N/A";
            std::string season_str = "N/A";
            std::string continent_id_str = "N/A";
            std::string plate_type_string = "N/A";
            std::ostringstream stream_wetness;
            std::string wetness_string = "N/A";
            std::ostringstream stream_land;
            std::string land_string = "N/A";
            std::ostringstream stream_mountains;
            std::string mountain_string = "N/A";
            std::ostringstream stream_island;
            std::string island_string = "N/A";
            std::ostringstream stream_plateau;
            std::string plateau_string = "N/A";
            std::string rivers_generated_string = "N/A";
            std::ostringstream stream_rivers_distance;
            std::string rivers_distance_string = "N/A";
            std::string cube_exposure_str = "1";
            std::string cube_artificial_str = "(r0,g0,b0,b0)";
            std::string cube_natural_str = "(+x0,-x0,+y0,-y0,+z0,-z0)";
            std::string plate_cache_size_string = "N/A";
            std::string seed_string = g_screen_data.simulation_seed_string;
            std::ostringstream nearest_crater_os;
            std::string nearest_crater_string = "N/A";
            std::string crater_count_string = "0";
            std::ostringstream cave_string_stream;
            std::string cave_string = "0.0";
            
            // FPS
            float fps = g_delta_time > 0.0f ? 1.0f / g_delta_time : 0.0f;
            r_data.fps = int(fps);

            // Helper
            auto getClimateString = [](Climate climate) -> std::string {
                if (climate == Climate::TropicalSavannah) return "Tropical Savannah";
                if (climate == Climate::TropicalMonsoon) return "Tropical Monsoon";
                if (climate == Climate::TropicalRainforest) return "Tropical Rainforest";

                if (climate == Climate::HotAridDesert) return "Hot Arid Desert";
                if (climate == Climate::HotAridSteppe) return "Hot Arid Steppe";
                if (climate == Climate::HotMediterranean) return "Hot Mediterranean";
                if (climate == Climate::HotDryTemperate) return "Hot Dry Temperate";
                if (climate == Climate::HotWetTemperate) return "Hot Wet Temperate";
                if (climate == Climate::HotDryContinental) return "Hot Dry Continental";
                if (climate == Climate::HotWetContinental) return "Hot Wet Continental";

                if (climate == Climate::ColdAridDesert) return "Cold Arid Desert";
                if (climate == Climate::ColdAridSteppe) return "Cold Arid Steppe";
                if (climate == Climate::ColdMediterranean) return "Cold Mediterranean";
                if (climate == Climate::ColdDryTemperate) return "Cold Dry Temperate";
                if (climate == Climate::ColdWetTemperate) return "Cold Wet Temperate";
                if (climate == Climate::ColdDryContinental) return "Cold Dry Continental";
                if (climate == Climate::ColdWetContinental) return "Cold Wet Continental";

                if (climate == Climate::PolarDesert) return "Polar Desert";
                if (climate == Climate::PolarIceCap) return "Polar Ice Cap";
                if (climate == Climate::PolarTundra) return "Polar Tundra";

                return "?";
            };

            // Helper
            auto getSeason = [](SeasonInNorth season, float polar_coord) {
                if (season == SeasonInNorth::Winter) {
                    if (polar_coord > 0.0f) return "Winter";
                    else return "Summer";
                } else if (season == SeasonInNorth::Spring) {
                    if (polar_coord > 0.0f) return "Spring";
                    else return "Fall";
                } else if (season == SeasonInNorth::Summer) {
                    if (polar_coord > 0.0f) return "Summer";
                    else return "Winter";
                } else {
                    if (polar_coord > 0.0f) return "Fall";
                    else return "Spring";
                }
            };

            // Helper
            auto getPlateTypeString = [](PlateType plate_type) {
                if (plate_type == PlateType::Type2) return "Continental";
                else return "Oceanic";
            };

            // String Updates When Player In A World
            for (World& r_world : r_level.level_worlds) {
                if (r_player.player_state.p_current_world == nullptr) continue;
                if (worldPositionIsInWorld(worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world), r_world)) {
                    world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);
                    world_position_projected = mantleProjectedPositionInWorld_From_PositionInWorld(world_position, r_world);
                    polar_coord = 90.0f * polarPositionInWorld_From_PositionInWorld(world_position);
                    polar_stream << std::fixed << std::setprecision(0) << polar_coord;
                    chunk_id = *r_world.world_state.current_anchor_chunk;
                    SurfaceFields surface_fields;
                    generateSurface(world_position_projected, surface_fields, r_world);
                    climate = surface_fields.climate_fields.climate_field;
                    season = r_world.world_state.current_world_season;
                    if (!surface_fields.plate_fields.plate_ids.empty()) continent_id = surface_fields.plate_fields.plate_ids[0];
                    
                    latitude_str = polar_stream.str() + "\\o";
                    world_name_str = r_world.world_parameters.name;
                    world_face_str = worldDirectionString_From_WorldDirection(world_position, r_world);
                    world_chunk_str = "(" + std::to_string(chunk_id.value.x) + "," + std::to_string(chunk_id.value.y) + "," + std::to_string(chunk_id.value.z) + ")";
                    world_position_str = "(" + std::to_string(int(world_position.x)) + "," + std::to_string(int(world_position.y)) + "," + std::to_string(int(world_position.z)) + ")";
                    if (world_face_str == "Y+") world_face_name_str = "Northern";
                    else if (world_face_str == "Y-") world_face_name_str = "Southern";
                    else if (world_face_str == "X+") world_face_name_str = "Main";
                    else if (world_face_str == "X-") world_face_name_str = "Antipodean";
                    else if (world_face_str == "Z+") world_face_name_str = "Western";
                    else world_face_name_str = "Eastern";
                    world_face_str = " (" + world_face_str + ")";
                    climate_str = getClimateString(climate);
                    season_str = getSeason(season, polar_coord);
                    continent_id_str = std::to_string(continent_id);
                    if (!surface_fields.plate_fields.plate_types.empty()) plate_type_string = getPlateTypeString(surface_fields.plate_fields.plate_types[0]);

                    stream_wetness << std::fixed << std::setprecision(2) << (1.0f - surface_fields.climate_fields.dryness_field);
                    wetness_string = stream_wetness.str();
                    stream_land << std::fixed << std::setprecision(2) << (surface_fields.continent_fields.land_field);
                    land_string = stream_land.str();
                    stream_mountains << std::fixed << std::setprecision(2) << (surface_fields.continent_fields.mountains_field);
                    mountain_string = stream_mountains.str();
                    stream_island << std::fixed << std::setprecision(2) << (surface_fields.continent_fields.islands_field);
                    island_string = stream_island.str();
                    stream_plateau << std::fixed << std::setprecision(2) << (surface_fields.continent_fields.plateau_field);
                    plateau_string = stream_plateau.str();

                    //std::cout << "issue is here, 12 \n";
                    if (r_world.world_state.PlateId_To_RiverCache_Map.find(surface_fields.plate_fields.plate_ids[0]) != r_world.world_state.PlateId_To_RiverCache_Map.end()) {
                        rivers_generated_string = std::to_string(r_world.world_state.PlateId_To_RiverCache_Map.at(surface_fields.plate_fields.plate_ids[0]).size());
                    }
                    stream_rivers_distance << std::fixed << std::setprecision(2) << (surface_fields.river_fields.river_distance_field);
                    rivers_distance_string = stream_rivers_distance.str();
                    plate_cache_size_string = std::to_string(r_world.world_state.PlateId_To_RiverCache_Map.size()) + "of" + std::to_string(r_world.world_parameters.plate_parameters.plate_count);

                    if (r_world.world_state.PlateId_To_CraterCache_Map.find(surface_fields.plate_fields.plate_ids[0]) != r_world.world_state.PlateId_To_CraterCache_Map.end()) {
                        crater_count_string = std::to_string(r_world.world_state.PlateId_To_CraterCache_Map.at(surface_fields.plate_fields.plate_ids[0]).size());
                    }
                    nearest_crater_os << std::fixed << std::setprecision(2) << (surface_fields.river_fields.river_distance_field);
                    nearest_crater_string = nearest_crater_os.str();

                    plate_cache_size_string = std::to_string(std::max(r_world.world_state.PlateId_To_RiverCache_Map.size(), r_world.world_state.PlateId_To_CraterCache_Map.size())) + "of" + std::to_string(r_world.world_parameters.plate_parameters.plate_count);


                    Vector3I cube_world_position = cubePositionInWorld_From_PositionInWorld(world_position);
                    CubeState* p_cube_data_unique = p_cubeDataUnique_From_PositionInWorld(cube_world_position, r_world);
                    if (p_cube_data_unique != nullptr) {
                        cube_exposure_str = std::to_string(getExposure(*p_cube_data_unique));
                        cube_artificial_str = 
                        "(r" + std::to_string(getArtificialLight_Red(*p_cube_data_unique)) + 
                        ",g" + std::to_string(getArtificialLight_Green(*p_cube_data_unique)) + 
                        ",b" + std::to_string(getArtificialLight_Blue(*p_cube_data_unique)) + 
                        ",b" + std::to_string(getArtificialLight_Black(*p_cube_data_unique)) + ")";
                        std::uint8_t xpos_level = getNaturalLight(*p_cube_data_unique, AxisDirection::xPos);
                        std::uint8_t xneg_level = getNaturalLight(*p_cube_data_unique, AxisDirection::xNeg);
                        std::uint8_t ypos_level = getNaturalLight(*p_cube_data_unique, AxisDirection::yPos);
                        std::uint8_t yneg_level = getNaturalLight(*p_cube_data_unique, AxisDirection::yNeg);
                        std::uint8_t zpos_level = getNaturalLight(*p_cube_data_unique, AxisDirection::zPos);
                        std::uint8_t zneg_level = getNaturalLight(*p_cube_data_unique, AxisDirection::zNeg);
                        cube_natural_str = 
                        "(+x" + std::to_string(xpos_level) + 
                        ",-x" + std::to_string(xneg_level) + 
                        ",+y" + std::to_string(ypos_level) + 
                        ",-y" + std::to_string(yneg_level) + 
                        ",+z" + std::to_string(zpos_level) + 
                        ",-z" + std::to_string(zneg_level) + ")";
                    }

                    cave_string_stream << std::fixed << std::setprecision(2) << (generateCave(cube_world_position, r_world));
                    cave_string = cave_string_stream.str();
                }
            }

            // Title And Version
            m_debug_menu.m_texts[0].m_string = "Voxelverse " + GAME_VERSION;
            
            // Generation And Performance
            m_debug_menu.m_texts[1].m_string = " ";
            // -
            m_debug_menu.m_texts[2].m_string = "Physical Memory: " + 
            std::to_string(int(getPhysicalMemoryMiB())) + " MiB, Resident Memory: " +
            std::to_string(int(getCurrentResidentMiB())) + " MiB, Peak Memory: " +
            std::to_string(int(getPeakMemoryMiB())) + " MiB, FPS: " +
            std::to_string(r_data.fps);
            // -
            if (r_player.player_state.p_current_world != nullptr) {
                m_debug_menu.m_texts[3].m_string = "[Chunks] Active: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.active_chunks.size()) +", Generated: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.ChunkId_To_ChunkAllCubeStates_Map.size()) + ", Meshed: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.ChunkId_To_Mesh_Map.size()) + ", Has Exposed Cubes: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.ChunkId_To_ExposedCubePositionsInChunk_Map.size()) + ", Lit: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.chunk_natural_lit.size()) + ", Decorated: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.decorated_chunks_set.size());
                // -
                m_debug_menu.m_texts[4].m_string = "[Chunks Pending] Generation: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.active_chunks_pending_generation_set.size()) + ", Meshing: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.active_chunks_pending_meshing_set.size()) + ", Decoration: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.active_chunks_pending_decoration_set.size()) + ", Lighting: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.active_chunks_pending_lighting_set.size());
                // -
                m_debug_menu.m_texts[5].m_string = "[Chunks Dirty] Lighting: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.dirty_lighting_chunks.size()) + ", Geometry: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.dirty_geometry_chunks.size());
                // -

                int flooding_cubes = 0;
                for (const auto& [key, value] : (*r_player.player_state.p_current_world).world_state.CubePositionInWorld_To_FloodFillElement_Map) {
                    flooding_cubes += value.element_visited_world_position_setset.size();
                }

                m_debug_menu.m_texts[6].m_string = "[Cubes] Active: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.active_cube_world_positions.size()) + ", Moving: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.CubePositionInWorld_To_Moving_Map.size()) + ", w/ Cooldown: "  + 
                std::to_string((*r_player.player_state.p_current_world).world_state.CubePositionInWorld_To_Cooldown_Map.size()) + ", Flood Seeds: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.CubePositionInWorld_To_FloodFillElement_Map.size()) + ", Flood: " + 
                std::to_string(flooding_cubes);
                // -
                m_debug_menu.m_texts[7].m_string = "[Cubes Light Queue] AL: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.pending_artificial_lighting.size()) + ", NL: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.pending_natural_lighting.size()) + ", AD: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.pending_artificial_darkening.size()) + ", ND: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.pending_natural_darkening.size());
                // -
                m_debug_menu.m_texts[8].m_string = "[Cubes Darkening Processed] A: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.processed_artificial_dark_levels.size()) + ", N: " + 
                std::to_string((*r_player.player_state.p_current_world).world_state.processed_natural_dark_levels.size()) + "; Temporary Light Store: " +
                std::to_string((*r_player.player_state.p_current_world).world_state.CubePositionInWorld_To_TemporaryArtificialLightStore_Map.size());
            }

            // Level And World
            m_debug_menu.m_texts[9].m_string = " ";
            // -
            m_debug_menu.m_texts[10].m_string = "[Sun] Degrees: N/A, Proximity: 1.0 AU";
            // -
            m_debug_menu.m_texts[11].allows_special_characters = true;
            m_debug_menu.m_texts[11].m_special_init = '\\';
            m_debug_menu.m_texts[11].m_string = "[Level] Seed: " + seed_string + ", Position: (" +
            std::to_string(int(r_player.player_state.player_level_position.x)) + "," + 
            std::to_string(int(r_player.player_state.player_level_position.y)) + "," + 
            std::to_string(int(r_player.player_state.player_level_position.z)) + "), Looking: " +
            levelDirectionString_From_LevelDirection(r_player.player_state.player_look);
            // -
            m_debug_menu.m_texts[12].m_string = "[World] Position: " + world_position_str + ", Chunk: " + world_chunk_str;
            // -
            m_debug_menu.m_texts[13].allows_special_characters = true;
            m_debug_menu.m_texts[13].m_special_init = '\\';
            m_debug_menu.m_texts[13].m_string = "[World] Name: " + world_name_str + ", Face: "
            + world_face_name_str + world_face_str + ", Latitude: " + latitude_str + ", Season: " +
            season_str + ", Climate: " + climate_str;
            // -
            m_debug_menu.m_texts[14].m_string = "[World] Plate ID: " + 
            continent_id_str + ", Plate Type: " + 
            plate_type_string + ", Moisture: " + 
            wetness_string + ", Land: " + 
            land_string + ", Island: " + 
            island_string + ", Mountain: " + 
            mountain_string + ", Plateau: " + 
            plateau_string;
            // -
            m_debug_menu.m_texts[15].m_string = "[World] Rivers: " +
            rivers_generated_string + ", Nearest River: " + 
            rivers_distance_string + ", Craters: " +
            crater_count_string + ", Nearest Crater: " + 
            nearest_crater_string + ", Plate Cache Size: " +
            plate_cache_size_string + ", Cave: " + 
            cave_string;

            // Cube Info (At Feet)
            m_debug_menu.m_texts[16].m_string = " ";
            // -
            m_debug_menu.m_texts[17].m_string = "[Cube] Exposure: " + 
            cube_exposure_str + ", AL: " + cube_artificial_str + ", NL: " + cube_natural_str;

            // Finalize
            m_debug_menu.m_mesh_dirty = true;
            r_data.time_menu_update_elapsed = 0.0f;
        }
    }
}

namespace InputProcess {

    // Hotbar Input Process
    void hotbarInputProcess(ControlsState& r_controls_state, SimulationMenus& r_menus, SimulationData& r_data) {
        // Hotbar Selection
        r_data.hotbar_selection = r_controls_state.selected_hotbar;
        if (r_data.previous_hotbar_selection != r_data.hotbar_selection) {
            r_data.previous_hotbar_selection = r_data.hotbar_selection;
            for (int i = 0; i < 10; ++i) {
                /* setPrimitive_VoxelverseTint(r_menus.hud_menu.m_basic_quads[i].quad_primitive, TintName::DarkGray); */  // Line removed by Claude Code. (Entry 33)
                r_menus.hud_menu.m_panels[i].m_panel_config.tint = {UI_BRIGHTNESS, UI_BRIGHTNESS, UI_BRIGHTNESS};  // Line significantly edited by Claude Code. (Entry 33) (hotbar slots are panels now; m_basic_quads only holds the crosshair)
            }
            if (r_data.hotbar_selection == 0) r_data.hotbar_selection = 10;
            /* setPrimitive_VoxelverseTint(r_menus.hud_menu.m_basic_quads[r_data.hotbar_selection - 1].quad_primitive, TintName::White); */  // Line removed by Claude Code. (Entry 33)
            r_menus.hud_menu.m_panels[r_data.hotbar_selection - 1].m_panel_config.tint = {1.0f, 1.0f, 1.0f};  // Line significantly edited by Claude Code. (Entry 33) (selected slot drawn at full brightness)
            r_menus.hud_menu.m_mesh_dirty = true;
        }
    }

    // Manage Menus
    void menusInputProcess(Input& r_input, ControlsState& r_controls_state, Level& r_level, Player& r_player, SimulationMenuManager& r_menu_manager, SimulationMenus& r_menus, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures, GlobalScreenData& g_screen_data) {

        // Menu Input
        r_menu_manager.was_just_paused = false;

        // Paused
        if (r_menu_manager.current_menu == MenuFlag::pause) {
            r_menus.pause_menu.processInput(r_input);

            // Resume Button
            if (r_menus.pause_menu.m_texture_buttons[0].isReleased(r_input, r_data.aspect) || r_controls_state.press_escape) {
                r_menu_manager.current_menu = MenuFlag::playing;
                r_menu_manager.was_just_paused = true;

            // Save & Exit Button
            } else if (r_menus.pause_menu.m_texture_buttons[1].isReleased(r_input, r_data.aspect)) {
                r_controls_state.to_title_screen = true;
                saveLevel(r_level, r_player, g_screen_data);

            // Game Mode Button
            } else if (r_menus.pause_menu.m_texture_buttons[2].isReleased(r_input, r_data.aspect)) {
                if (r_player.player_state.game_mode == GameMode::Survival) {
                    r_player.player_state.game_mode = GameMode::Creative; 
                    r_menus.pause_menu.m_texts[6].m_string = "Game Mode: Creative";
                } else if (r_player.player_state.game_mode == GameMode::Creative) {
                    r_player.player_state.game_mode = GameMode::Survival; 
                    r_menus.pause_menu.m_texts[6].m_string = "Game Mode: Survival";
                    r_player.player_state.player_is_flying = false;
                }
                r_menus.pause_menu.m_mesh_dirty = true;
            }

        // Playing 
        } else if (r_menu_manager.current_menu == MenuFlag::playing) {
            r_menus.debug_menu.processInput(r_input);
            if (r_controls_state.press_escape) r_menu_manager.current_menu = MenuFlag::pause;
            else if (r_controls_state.toggle_inventory) r_menu_manager.current_menu = MenuFlag::inventory;
        
        // Inventory 
        } else if (r_menu_manager.current_menu == MenuFlag::inventory) {
            r_menus.inventory_menu.processInput(r_input);
            if (r_controls_state.press_escape || r_controls_state.toggle_inventory) r_menu_manager.current_menu = MenuFlag::playing;

            /* if (r_input.inputKeyReleased(Key::N)) { */  // Line removed by Claude Code. (Entry 33)
            /* if (r_input.inputKeyReleased(Key::N) || r_menus.inventory_menu.m_texture_buttons[1].isReleased(r_input, r_data.aspect)) { */  // Line removed by Claude Code. (Entry 36)
            bool next_tab = r_input.inputKeyReleased(Key::N) || r_menus.inventory_menu.m_texture_buttons[1].isReleased(r_input, r_data.aspect);  // Line added by Claude Code. (Entry 36)
            bool toggle_geometry = r_menus.inventory_menu.m_texture_buttons[0].isReleased(r_input, r_data.aspect);  // Line added by Claude Code. (Entry 36)
            if (next_tab || toggle_geometry) {  // Line significantly edited by Claude Code. (Entry 36) (both rebuild the menu, so the icons and label follow the geometry)
                /* r_data.inventory_tab = (r_data.inventory_tab + 1) % 2; */  // Line removed by Claude Code. (Entry 36)
                if (next_tab) r_data.inventory_tab = (r_data.inventory_tab + 1) % 2;  // Line significantly edited by Claude Code. (Entry 36)
                else r_player.player_state.player_place_half = !r_player.player_state.player_place_half;  // Line added by Claude Code. (Entry 36)
                r_menus.inventory_menu.m_buttons.clear();
                r_menus.inventory_menu.m_texture_buttons.clear();
                r_menus.inventory_menu.m_texts.clear();
                r_menus.inventory_menu.m_textboxes.clear();
                r_menus.inventory_menu.m_basic_quads.clear();
                r_menus.inventory_menu.m_texture_quads.clear();
                r_menus.inventory_menu.m_panels.clear();
                /* Initialize::initializeInventoryMenu_Creative(r_data, r_menus, r_shaders, r_textures, true); */  // Line removed by Claude Code. (Entry 36)
                Initialize::initializeInventoryMenu_Creative(r_data, r_menus, r_shaders, r_textures, true, r_player.player_state.player_place_half);  // Line significantly edited by Claude Code. (Entry 36)
                /* if (r_player.player_state.player_place_half) r_menus.inventory_menu.m_texts[2].m_string = "Geometry: Half"; */  // Line removed by Claude Code. (Entry 36) (the label now comes from place_half in the init)

                r_menus.inventory_menu.m_mesh_dirty = true;

                // HUD Icons Follow The Geometry  // Line added by Claude Code. (Entry 37)
                if (toggle_geometry) {  // Line added by Claude Code. (Entry 37)
                    for (int i = 0; i < 10; ++i) r_menus.hud_menu.m_texture_quads[i].quad_primitive = hotbarIconPrimitive(r_player.player_state.m_player_hotbar_creative[i], i, r_player.player_state.player_place_half);  // Line added by Claude Code. (Entry 37)
                    r_menus.hud_menu.m_mesh_dirty = true;  // Line added by Claude Code. (Entry 37)
                }  // Line added by Claude Code. (Entry 37)
            }

            /* // Geometry Button */  // Line removed by Claude Code. (Entry 36) (merged into the rebuild above)
            /* else if (r_menus.inventory_menu.m_texture_buttons[0].isReleased(r_input, r_data.aspect)) { */  // Line removed by Claude Code. (Entry 36)
                /* r_player.player_state.player_place_half = !r_player.player_state.player_place_half; */  // Line removed by Claude Code. (Entry 36)
                /* r_menus.inventory_menu.m_texts[2].m_string = (r_player.player_state.player_place_half) ? "Geometry: Half" : "Geometry: Cube"; */  // Line removed by Claude Code. (Entry 36)
                /* r_menus.inventory_menu.m_mesh_dirty = true; */  // Line removed by Claude Code. (Entry 36)
            /* } */  // Line removed by Claude Code. (Entry 36)

            std::vector<CubeId> inventory; 
            if (r_data.inventory_tab == 0) inventory = PlayerInventoryCubeIds0;
            else inventory = PlayerInventoryCubeIds1;
            inventory.erase(std::remove(inventory.begin(), inventory.end(), INVENTORY_ROW_BREAK), inventory.end());  // Line added by Claude Code. (Entry 39) (m_buttons[i] has one button per cube, no buttons for row breaks)

            // Iterate Inventory Buttons/Cubes
            bool hovering_over_cube = false;
            for (int i = 0; i < r_menus.inventory_menu.m_buttons.size(); ++i) {

                // Update Cursor Text
                if (r_menus.inventory_menu.m_buttons[i].isHover(r_input, r_data.aspect)) {
                    hovering_over_cube = true;
                    r_data.inventory_hover = inventory[i];
                    if (r_data.previous_inventory_hover != r_data.inventory_hover) {
                        const CubeParameters& cube_data_shared = cubeParameters_From_CubeId(inventory[i]);
                        r_menus.inventory_menu.m_texts[0].m_string = cube_data_shared.cube_name;
                        r_menus.inventory_menu.m_texts[1].m_string = ""; //cube_data_shared.cube_description;

                        // last quad in the inventory menu 
                        //inventory_menu.m_basic_quads[PlayerInventoryCubeIds.size()];

                        r_menus.inventory_menu.m_mesh_dirty = true;
                        r_data.previous_inventory_hover = r_data.inventory_hover;
                    }
                }

                // Update Hotbar
                if (r_menus.inventory_menu.m_buttons[i].isReleased(r_input, r_data.aspect)) {
                    /* float cube_selection_size = 0.04f; */  // Line removed by Claude Code. (Entry 37)
                    /* float step = 0.1f; */  // Line removed by Claude Code. (Entry 37)
                    /* Vector2F cube_selection_pos = {-0.5f, -0.8f}; */  // Line removed by Claude Code. (Entry 37)

                    int hotbar_index = r_controls_state.selected_hotbar - 1;
                    if (hotbar_index == -1) hotbar_index = 9; 
                    r_player.player_state.m_player_hotbar_creative[hotbar_index] = inventory[i];
                    //hud_menu.m_texture_quads[hotbar_index]

                    /* const CubeParameters& cube_data_shared = cubeParameters_From_CubeId(inventory[i]); */  // Line removed by Claude Code. (Entry 37) (moved into hotbarIconPrimitive)
                    /* CubeTexture cube_texture = *(cube_data_shared.cube_texture[2]); */  // Line removed by Claude Code. (Entry 37)
                    /* AtlasPositionUV cube_uv = getAtlasTextureUVs(cube_texture); */  // Line removed by Claude Code. (Entry 37)
                    /* // Texture UVs */  // Line removed by Claude Code. (Entry 37)
                    /* float u0 = cube_uv.u * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
                    /* float v0 = 1.0f - cube_uv.v * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
                    /* float u1 = (cube_uv.u + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
                    /* float v1 = 1.0f - (cube_uv.v + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION); */  // Line removed by Claude Code. (Entry 37)
                    /* // Texture Cube */  // Line removed by Claude Code. (Entry 37)
                    /* Primitive cube_quad_primiitve = quadrilateralPrimitive( */  // Line removed by Claude Code. (Entry 37)
                    /*     {cube_selection_pos.u - cube_selection_size + hotbar_index * step, cube_selection_pos.v + cube_selection_size, 0, u0, v0}, */  // Line removed by Claude Code. (Entry 37)
                    /*     {cube_selection_pos.u - cube_selection_size + hotbar_index * step, cube_selection_pos.v - cube_selection_size, 0, u0, v1}, */  // Line removed by Claude Code. (Entry 37)
                    /*     {cube_selection_pos.u + cube_selection_size + hotbar_index * step, cube_selection_pos.v - cube_selection_size, 0, u1, v1}, */  // Line removed by Claude Code. (Entry 37)
                    /*     {cube_selection_pos.u + cube_selection_size + hotbar_index * step, cube_selection_pos.v + cube_selection_size, 0, u1, v0} */  // Line removed by Claude Code. (Entry 37)
                    /* ); */  // Line removed by Claude Code. (Entry 37)
                    /* setPrimitive_VoxelverseTint(cube_quad_primiitve, cube_data_shared.tint); */  // Line removed by Claude Code. (Entry 37)
                    /* r_menus.hud_menu.m_texture_quads[hotbar_index].quad_primitive = cube_quad_primiitve; */  // Line removed by Claude Code. (Entry 37)
                    r_menus.hud_menu.m_texture_quads[hotbar_index].quad_primitive = hotbarIconPrimitive(inventory[i], hotbar_index, r_player.player_state.player_place_half);  // Line significantly edited by Claude Code. (Entry 37)
                    r_menus.hud_menu.m_mesh_dirty = true;
                }
            }

            // Remove Cursor Text If Needed
            if (!hovering_over_cube) {
                r_data.inventory_hover = CubeId::Air;
                if (r_data.previous_inventory_hover != r_data.inventory_hover) {
                    r_menus.inventory_menu.m_texts[0].m_string = "";
                    r_menus.inventory_menu.m_texts[1].m_string = "";
                    r_menus.inventory_menu.m_mesh_dirty = true;
                    r_data.previous_inventory_hover = r_data.inventory_hover;
                }
            }
        }

        // Menu Change
        if (r_menu_manager.current_menu != r_menu_manager.previous_menu) {
            if (r_menu_manager.current_menu == MenuFlag::pause || r_menu_manager.current_menu == MenuFlag::inventory) {
                r_input.inputSetMouseCaptured(false);
            } else if (r_menu_manager.current_menu == MenuFlag::playing) {
                r_input.inputSetMouseCaptured(true);
            }
            r_menu_manager.previous_menu = r_menu_manager.current_menu;
        }
    }
}

void initializeLevelUI(Level& r_level, Player& r_player, SimulationMenuManager& r_menu_manager, SimulationData& r_data, SimulationMenus& r_menus, SimulationShaders& r_shaders, SimulationTextures& r_textures, GlobalScreenData& g_screen_data) {
    /* Initialize::initializeInventoryMenu_Creative(r_data, r_menus, r_shaders, r_textures, false); */  // Line removed by Claude Code. (Entry 36)
    Initialize::initializeInventoryMenu_Creative(r_data, r_menus, r_shaders, r_textures, false, r_player.player_state.player_place_half);  // Line significantly edited by Claude Code. (Entry 36)
    Initialize::initializeHudMenu_Creative(r_player, r_menus.hud_menu, r_shaders.basic_shader, r_textures.block_atlas);
    Initialize::initializePauseMenu(r_menus.pause_menu, r_player);
    Initialize::initializeDebugMenu(r_menus.debug_menu, r_data.debug_menu_lines, r_data.aspect);

    Initialize::initializeHudMenu_Survival(r_data, r_menus, r_shaders, r_textures);
}

void updateLevelUI(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationMenus& r_menus, GlobalScreenData& g_screen_data, float& g_delta_time) {
    if (r_data.show_debug) {
        r_shaders.basic_shader.shaderUse();
        Update::updateDebugMenu(r_level, r_player, r_data, r_menus.debug_menu, g_screen_data, g_delta_time);
        r_shaders.voxelverse_shader.shaderUse();
    }
}

void inputProcessLevelUI(Input& r_input, ControlsState& r_controls_state, Level& r_level, Player& r_player, SimulationMenuManager& r_menu_manager, SimulationData& r_data, SimulationMenus& r_menus, SimulationShaders& r_shaders, SimulationTextures& r_textures, GlobalScreenData& g_screen_data) {
    InputProcess::hotbarInputProcess(r_controls_state, r_menus, r_data);
    InputProcess::menusInputProcess(r_input, r_controls_state, r_level, r_player, r_menu_manager, r_menus, r_data, r_shaders, r_textures, g_screen_data);
}
