#include "player_interact.hpp"

namespace {

    void pickCube(World& world, Vector3D position, Vector3D direction) {
        // EntityPositionInWorld position = EntityPositionInWorld{levelPositionToWorldPosition(player_state.player_position.value, world)};

        RayCastCube ray_cast = rayCastCube(world, position, direction, PLAYER_REACH, RAYCAST_STEP);
        if (ray_cast.cube_position && ray_cast.cube_id != CubeId::Air){
            CubeState air_cube_state; air_cube_state.cube_id = CubeId::Air;
            updateCubeInChunk(world, {*ray_cast.cube_position}, air_cube_state, true);  // Delete Cube

            // add to active cubes once that logic is implemented, 
            // ^ do it instead in changeCubeInChunk
        }
    }

    /* void placeCube(World& world, Vector3D position, Vector3D direction, CubeId cube_id, std::string player_looking) { */  // Line removed by Claude Code. (Entry 33)
    void placeCube(Player& r_player, World& world, Vector3D position, Vector3D direction, CubeId cube_id, std::string player_looking, bool place_half) {  // Line significantly edited by Claude Code. (Entry 33)
        // EntityPositionInWorld position = EntityPositionInWorld{levelPositionToWorldPosition(player_state.player_position.value, world)};

        RayCastCube ray_cast = rayCastCube(world, position, direction, PLAYER_REACH, RAYCAST_STEP);

        // Directonality
        AxisDirection cube_direction = AxisDirection::xPos;
        if (cube_id == CubeId::Spotlight || cube_id == CubeId::Spotlight_Red) {
            if (player_looking == "X-") cube_direction = AxisDirection::xNeg;
            else if (player_looking == "Y+") cube_direction = AxisDirection::yPos;
            else if (player_looking == "Y-") cube_direction = AxisDirection::yNeg;
            else if (player_looking == "Z+") cube_direction = AxisDirection::zPos;
            else if (player_looking == "Z-") cube_direction = AxisDirection::zNeg;
        } else {
            AxisDirection world_face = worldFace_From_PositionInWorld(Vector3I{ray_cast.last_empty_cube_position});
            if (world_face == AxisDirection::xNeg) cube_direction = AxisDirection::xNeg;
            else if (world_face == AxisDirection::yPos) cube_direction = AxisDirection::yPos;
            else if (world_face == AxisDirection::yNeg) cube_direction = AxisDirection::yNeg;
            else if (world_face == AxisDirection::zPos) cube_direction = AxisDirection::zPos;
            else if (world_face == AxisDirection::zNeg) cube_direction = AxisDirection::zNeg;
        }

        CubeState new_cube_state; new_cube_state.cube_id = cube_id; setDirection(new_cube_state, cube_direction);

        // Half Geometry: liquids become their half version, solids become a slope rising away from the player  // Line added by Claude Code. (Entry 33)
        const CubeParameters& cube_data_shared = cubeParameters_From_CubeId(cube_id);  // Line added by Claude Code. (Entry 33)
        /* bool is_spotlight = (cube_id == CubeId::Spotlight || cube_id == CubeId::Spotlight_Red); */  // Line removed by Claude Code. (Entry 37) (moved into cubeCanBeSloped)
        if (place_half && cube_data_shared.is_liquid && cube_data_shared.half_version_id != CubeId::Air) new_cube_state.cube_id = cube_data_shared.half_version_id;  // Line added by Claude Code. (Entry 33)
        /* else if (place_half && cube_data_shared.cube_group == CubeGroup::Solid && !is_spotlight) { */  // Line removed by Claude Code. (Entry 36)
        /* else if (place_half && (cube_data_shared.cube_group == CubeGroup::Solid || cube_data_shared.cube_group == CubeGroup::Loose) && !is_spotlight) { */  // Line removed by Claude Code. (Entry 37)
        else if (place_half && cubeCanBeSloped(cube_data_shared)) {  // Line slightly edited by Claude Code. (Entry 37) (same rule, now shared with the icons)
            AxisDirection up_direction = worldFace_From_PositionInWorld(Vector3I{ray_cast.last_empty_cube_position});  // Line added by Claude Code. (Entry 33)
            Vector3I up_offset = getVector3I_From_AxisDirection(up_direction);  // Line added by Claude Code. (Entry 33)
            Vector3D facing = direction;  // Line added by Claude Code. (Entry 33) (look direction with the world-face axis removed)
            if (up_offset.x != 0) facing.x = 0.0;  // Line added by Claude Code. (Entry 33)
            if (up_offset.y != 0) facing.y = 0.0;  // Line added by Claude Code. (Entry 33)
            if (up_offset.z != 0) facing.z = 0.0;  // Line added by Claude Code. (Entry 33)
            AxisDirection facing_direction = (facing.z > 0.0) ? AxisDirection::zPos : AxisDirection::zNeg;  // Line added by Claude Code. (Entry 33)
            if (std::abs(facing.x) >= std::abs(facing.y) && std::abs(facing.x) >= std::abs(facing.z)) facing_direction = (facing.x > 0.0) ? AxisDirection::xPos : AxisDirection::xNeg;  // Line added by Claude Code. (Entry 33)
            else if (std::abs(facing.y) >= std::abs(facing.z)) facing_direction = (facing.y > 0.0) ? AxisDirection::yPos : AxisDirection::yNeg;  // Line added by Claude Code. (Entry 33)
            
            AxisDirection slope_direction;
            if (r_player.player_state.player_slope_placement_mode == SlopePlacementMode::Up) slope_direction = getOppositeAxisDirection(up_direction);
            else if (r_player.player_state.player_slope_placement_mode == SlopePlacementMode::Down) slope_direction = up_direction;
            else {
                /* switch (facing_direction){ */  // Line removed by Claude Code. (Entry 43) (a fixed x -> z -> y cycle can return the world face's own up axis, which makes a floor ramp instead of a side slope)
                /* case AxisDirection::xPos: slope_direction = AxisDirection::zPos; break; */  // Line removed by Claude Code. (Entry 43)
                /* case AxisDirection::xNeg: slope_direction = AxisDirection::zNeg; break; */  // Line removed by Claude Code. (Entry 43)
                /* case AxisDirection::yPos: slope_direction = AxisDirection::xPos; break; */  // Line removed by Claude Code. (Entry 43)
                /* case AxisDirection::yNeg: slope_direction = AxisDirection::xNeg; break; */  // Line removed by Claude Code. (Entry 43)
                /* case AxisDirection::zPos: slope_direction = AxisDirection::yPos; break; */  // Line removed by Claude Code. (Entry 43)
                /* default: slope_direction = AxisDirection::yNeg; break; */  // Line removed by Claude Code. (Entry 43)
                /* } */  // Line removed by Claude Code. (Entry 43)
                // Side: a vertical slope whose full faces are the far side and the side the player's look leans toward, on the one axis that is neither the world face's up axis nor the facing axis  // Line added by Claude Code. (Entry 43)
                Vector3I facing_offset = getVector3I_From_AxisDirection(facing_direction);  // Line added by Claude Code. (Entry 43)
                if (up_offset.x == 0 && facing_offset.x == 0) slope_direction = (facing.x >= 0.0) ? AxisDirection::xPos : AxisDirection::xNeg;  // Line added by Claude Code. (Entry 43)
                else if (up_offset.y == 0 && facing_offset.y == 0) slope_direction = (facing.y >= 0.0) ? AxisDirection::yPos : AxisDirection::yNeg;  // Line added by Claude Code. (Entry 43)
                else slope_direction = (facing.z >= 0.0) ? AxisDirection::zPos : AxisDirection::zNeg;  // Line added by Claude Code. (Entry 43)
            }
            
            setSlopeOrientation(new_cube_state, getSlopeOrientation_From_AxisDirections(slope_direction, facing_direction));  // Line added by Claude Code. (Entry 33) (full faces: below and the far side, same convention as terrain slopes)
        }  // Line added by Claude Code. (Entry 33)

        updateCubeInChunk(world, Vector3I{ray_cast.last_empty_cube_position}, new_cube_state, true);
    }
}

void playerProcessInput(Player& r_player, Input& r_input, ControlsState& g_controls_state) {
    r_player.controls_state = g_controls_state;
    
    // Creative
    if (r_player.player_state.game_mode == GameMode::Creative) {
        r_player.controls_state.place_cube = r_input.inputMouseDown(MouseButton::right) || r_input.inputKeyDown(Key::Command);  // place  // Line significantly edited by Claude Code. (Entry 13) (true while held; updateInteraction paces repeats)
        r_player.controls_state.pick_cube = r_input.inputMouseDown(MouseButton::left);  // pick up  // Line significantly edited by Claude Code. (Entry 13)

        if (r_player.controls_state.toggle_flying) {
            r_player.player_state.player_is_flying = !r_player.player_state.player_is_flying;
        }
        if (r_player.controls_state.toggle_speed) {
            int i = (int(r_player.player_state.player_slope_placement_mode) + 1) % 3;
            r_player.player_state.player_slope_placement_mode = static_cast<SlopePlacementMode>(i);
        }
    
    // Survival
    } else if (r_player.player_state.game_mode == GameMode::Survival) {
        

    }
}

void PlayerUpdateInteraction(Player& r_player, World& r_world, float m_time_elapsed) {
    // Held Button Pacing: act immediately on press, then wait an initial delay, then repeat  // Line added by Claude Code. (Entry 13)
    if (!r_player.controls_state.pick_cube && !r_player.controls_state.place_cube) {r_player.player_state.player_interaction_held = false; return; }  // Line added by Claude Code. (Entry 13) (released: the next press acts immediately)
    if (r_player.player_state.player_interaction_held && m_time_elapsed < r_player.player_state.player_next_interaction_time) return;  // Line added by Claude Code. (Entry 13)
    r_player.player_state.player_next_interaction_time = m_time_elapsed + (r_player.player_state.player_interaction_held ? CUBE_INTERACTION_REPEAT_DELAY : CUBE_INTERACTION_INITIAL_DELAY);  // Line added by Claude Code. (Entry 13)
    r_player.player_state.player_interaction_held = true;  // Line added by Claude Code. (Entry 13)

    if (r_player.controls_state.pick_cube) {
        Vector3D position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);
        Vector3D direction = WorldDirection_From_LevelDirection(r_player.player_state.player_look, r_world);
        pickCube(r_world, position, direction);
    } else if (r_player.controls_state.place_cube) {
        Vector3D position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);
        Vector3D direction = WorldDirection_From_LevelDirection(r_player.player_state.player_look, r_world);

        CubeId cube_id = CubeId::Air;
        if (r_player.controls_state.selected_hotbar == 1) cube_id = r_player.player_state.m_player_hotbar_creative[0];
        else if (r_player.controls_state.selected_hotbar == 2) cube_id = r_player.player_state.m_player_hotbar_creative[1];
        else if (r_player.controls_state.selected_hotbar == 3) cube_id = r_player.player_state.m_player_hotbar_creative[2];
        else if (r_player.controls_state.selected_hotbar == 4) cube_id = r_player.player_state.m_player_hotbar_creative[3];
        else if (r_player.controls_state.selected_hotbar == 5) cube_id = r_player.player_state.m_player_hotbar_creative[4];
        else if (r_player.controls_state.selected_hotbar == 6) cube_id = r_player.player_state.m_player_hotbar_creative[5];
        else if (r_player.controls_state.selected_hotbar == 7) cube_id = r_player.player_state.m_player_hotbar_creative[6];
        else if (r_player.controls_state.selected_hotbar == 8) cube_id = r_player.player_state.m_player_hotbar_creative[7];
        else if (r_player.controls_state.selected_hotbar == 9) cube_id = r_player.player_state.m_player_hotbar_creative[8];
        else if (r_player.controls_state.selected_hotbar == 0) cube_id = r_player.player_state.m_player_hotbar_creative[9];

        std::string player_looking = levelDirectionString_From_LevelDirection(WorldDirection_From_LevelDirection(r_player.player_state.player_look, r_world));

        /* placeCube(r_world, position, direction, cube_id, player_looking); */  // Line removed by Claude Code. (Entry 33)
        placeCube(r_player, r_world, position, direction, cube_id, player_looking, r_player.player_state.player_place_half);  // Line significantly edited by Claude Code. (Entry 33)
    }
}
