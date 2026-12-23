#include "player_position.hpp"

namespace {

    // much of this will later be moved to a generalized entity directory

    float getFlySpeed(PlayerState& m_player_state, ControlsState& m_controls_state) {
        float fly_modifier = 3.0f;
        float fly_speed = FLY_SPEED;
        /* if (!m_player_state.player_in_a_world) fly_speed = FLY_SPEED * 300.0f * fly_modifier; */  // Line removed by Claude Code. (Entry 6)
        float space_fly_speed = FLY_SPEED * 3000.0f * fly_modifier;  // Line added by Claude Code. (Entry 6)
        fly_speed = std::clamp(float(m_player_state.player_altitude) * FLY_SPEED_ALTITUDE_RATE, fly_speed, space_fly_speed);  // Line added by Claude Code. (Entry 6) (speed shrinks smoothly toward the surface speed as altitude drops)
        if (m_player_state.player_in_a_world) fly_speed = FLY_SPEED / 2.0f;
        if (m_player_state.player_fly_speed == 1) fly_speed *= 3.0f;
        return fly_speed;
    }

    Vector3D getCollisionUpWorld(Player& r_player, World& r_world) {
        Vector3D position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);

        const double ax = std::abs(position.x);
        const double ay = std::abs(position.y);
        const double az = std::abs(position.z);

        if (ax >= ay && ax >= az) return {position.x >= 0.0 ? 1.0 : -1.0, 0.0, 0.0};
        if (ay >= az) return {0.0, position.y >= 0.0 ? 1.0 : -1.0, 0.0};
        return {0.0, 0.0, position.z >= 0.0 ? 1.0 : -1.0};
    }

    // Get Vector Of Impassable Cube AABBs
    std::vector<AABB> getImpassableCubeAABBs(AABB& aabb, World& world, bool include_standable_tops = false, Vector3D collision_up = {0.0, 0.0, 0.0}, double feet_height = 0.0) {  // Line significantly edited by Claude Code. (Entry 2)
        std::vector<AABB> collision_aabbs;

        int world_min = -(world.world_parameters.mantle_radius_cubes + world.world_parameters.atmosphere_height_cubes);
        int world_max =  (world.world_parameters.mantle_radius_cubes + world.world_parameters.atmosphere_height_cubes) - 1;

        int raw_min_x = static_cast<int>(std::floor(aabb.p0.x + 0.5));
        int raw_min_y = static_cast<int>(std::floor(aabb.p0.y + 0.5));
        int raw_min_z = static_cast<int>(std::floor(aabb.p0.z + 0.5));

        int raw_max_x = static_cast<int>(std::floor(aabb.p1.x + 0.5));
        int raw_max_y = static_cast<int>(std::floor(aabb.p1.y + 0.5));
        int raw_max_z = static_cast<int>(std::floor(aabb.p1.z + 0.5));

        Vector3I i_min = {
            std::max(raw_min_x, world_min),
            std::max(raw_min_y, world_min),
            std::max(raw_min_z, world_min)
        };

        Vector3I i_max = {
            std::min(raw_max_x, world_max),
            std::min(raw_max_y, world_max),
            std::min(raw_max_z, world_max)
        };

        if (i_min.x > i_max.x || i_min.y > i_max.y || i_min.z > i_max.z) {
            return collision_aabbs;
        }

        for (int i_x = i_min.x; i_x <= i_max.x; ++i_x) {
            for (int i_y = i_min.y; i_y <= i_max.y; ++i_y) {
                for (int i_z = i_min.z; i_z <= i_max.z; ++i_z) {
                    Vector3I cube_world_position = {i_x, i_y, i_z};
                    CubeId cube_id = cubeId_From_PositionInWorld(cube_world_position, world);
                    
                    //if (cube_id == CubeId::Air) continue;
                    CubeMoveThroughType move_through_type = cubeParameters_From_CubeId(cube_id).cube_player_interaction.move_through_type;  // Line added by Claude Code. (Entry 2)
                    bool standable_top_below_feet = include_standable_tops && move_through_type == CubeMoveThroughType::climableAndStandable && dotProduct(Vector3D{static_cast<double>(i_x), static_cast<double>(i_y), static_cast<double>(i_z)}, collision_up) + 0.5 <= feet_height + 1e-3;  // Line added by Claude Code. (Entry 2) (solid only when the player is at or above its top face)
                    if (
                        move_through_type != CubeMoveThroughType::impassable && !standable_top_below_feet  // Line significantly edited by Claude Code. (Entry 2)
                    ) {
                        continue;
                    }

                    // Slope Stairs: a sloped cube collides as 4 stacked boxes (steps of 0.25) instead of one full box, so the step-up in playerCollisionSystem can walk up it  // Line added by Claude Code. (Entry 31)
                    CubeState* p_cube_state = p_cubeDataUnique_From_PositionInWorld(cube_world_position, world);  // Line added by Claude Code. (Entry 31)
                    if (p_cube_state != nullptr && getSlope(*p_cube_state)) {  // Line added by Claude Code. (Entry 31)
                        AxisDirections square_faces = getAxisDirections_From_SlopeOrientation(getSlopeOrientation(*p_cube_state));  // Line added by Claude Code. (Entry 31) (the slope's two full faces)
                        Vector3I d_a = getVector3I_From_AxisDirection(square_faces.first);  // Line added by Claude Code. (Entry 31)
                        Vector3I d_b = getVector3I_From_AxisDirection(square_faces.second);  // Line added by Claude Code. (Entry 31)
                        Vector3D slope_center = {static_cast<double>(i_x), static_cast<double>(i_y), static_cast<double>(i_z)};  // Line added by Claude Code. (Entry 31)
                        for (int step = 0; step < 4; ++step) {  // Line added by Claude Code. (Entry 31)
                            double v0 = -0.5 + 0.25 * step;  // Line added by Claude Code. (Entry 31) (slab along the second full face's axis, measured toward that face)
                            double v1 = v0 + 0.25;  // Line added by Claude Code. (Entry 31)
                            Vector3D lo = slope_center - 0.5;  // Line added by Claude Code. (Entry 31)
                            Vector3D hi = slope_center + 0.5;  // Line added by Claude Code. (Entry 31)
                            auto limitAlong = [&](Vector3I d, double t0, double t1) {  // Line added by Claude Code. (Entry 31) (limit the box to [t0, t1] measured toward direction d)
                                if (d.x != 0) { lo.x = slope_center.x + std::min(t0 * d.x, t1 * d.x); hi.x = slope_center.x + std::max(t0 * d.x, t1 * d.x); }  // Line added by Claude Code. (Entry 31)
                                if (d.y != 0) { lo.y = slope_center.y + std::min(t0 * d.y, t1 * d.y); hi.y = slope_center.y + std::max(t0 * d.y, t1 * d.y); }  // Line added by Claude Code. (Entry 31)
                                if (d.z != 0) { lo.z = slope_center.z + std::min(t0 * d.z, t1 * d.z); hi.z = slope_center.z + std::max(t0 * d.z, t1 * d.z); }  // Line added by Claude Code. (Entry 31)
                            };  // Line added by Claude Code. (Entry 31)
                            limitAlong(d_b, v0, v1);  // Line added by Claude Code. (Entry 31)
                            limitAlong(d_a, -v1, 0.5);  // Line added by Claude Code. (Entry 31) (solid where u + v >= 0; using -v1 puts each step's top on or above the visible slope)
                            collision_aabbs.emplace_back(lo, hi);  // Line added by Claude Code. (Entry 31)
                        }  // Line added by Claude Code. (Entry 31)
                        continue;  // Line added by Claude Code. (Entry 31)
                    }  // Line added by Claude Code. (Entry 31)

                    Vector3D voxel_min = {
                        static_cast<double>(i_x) - 0.5,
                        static_cast<double>(i_y) - 0.5,
                        static_cast<double>(i_z) - 0.5
                    };

                    Vector3D voxel_max = {
                        static_cast<double>(i_x) + 0.5,
                        static_cast<double>(i_y) + 0.5,
                        static_cast<double>(i_z) + 0.5
                    };

                    const Vector3D center = {
                        static_cast<double>(i_x),
                        static_cast<double>(i_y),
                        static_cast<double>(i_z)
                    };

                    collision_aabbs.emplace_back(
                        center - 0.5,
                        center + 0.5
                    );
                }
            }
        }
        return collision_aabbs;
    }

    // AABB Overlaps Impassable Cube
    bool aabbOverlapsImpassableCube(AABB& aabb, World& world, bool include_standable_tops = false, Vector3D collision_up = {0.0, 0.0, 0.0}, double feet_height = 0.0) {  // Line significantly edited by Claude Code. (Entry 2)
        const std::vector<AABB> obstacles = getImpassableCubeAABBs(aabb, world, include_standable_tops, collision_up, feet_height);  // Line significantly edited by Claude Code. (Entry 2)

        for (const AABB& obstacle : obstacles) {
            if (aabb.intersects(obstacle)) {
                return true;
            }
        }

        return false;
    }

    // Get CubesPlayerIsInside
    const CubesPlayerIsInside getCubesPlayerIsInside(Player& r_player, World& world) {
        Vector3D player_world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, world);

        Vector3D eye = player_world_position;
        Vector3D up = getCollisionUpWorld(r_player, world);

        Vector3D feet_point = eye - up * (PLAYER_EYE_HEIGHT - 0.05);
        Vector3D body_point = eye - up * (PLAYER_EYE_HEIGHT * 0.5);
        Vector3D head_point = eye + up * (PLAYER_TOTAL_HEIGHT - PLAYER_EYE_HEIGHT - 0.05);

        auto toCube = [](const Vector3D& p) {  // function recommended by Claude Code to avoid player movement bug
            return Vector3I{ int(std::floor(p.x + 0.5)), int(std::floor(p.y + 0.5)), int(std::floor(p.z + 0.5)) };
        };

        Vector3I feet_cube_world_position = toCube(feet_point);
        Vector3I body_cube_world_position = toCube(body_point);
        Vector3I head_cube_world_position = toCube(head_point);

        CubeParameters feet_cube_data_shared = cubeParameters_From_CubeId(cubeId_From_PositionInWorld(feet_cube_world_position, world));
        CubeParameters body_cube_data_shared = cubeParameters_From_CubeId(cubeId_From_PositionInWorld(body_cube_world_position, world));
        CubeParameters head_cube_data_shared = cubeParameters_From_CubeId(cubeId_From_PositionInWorld(head_cube_world_position, world));
    
        return CubesPlayerIsInside{
            .cube_data_shared_array = {feet_cube_data_shared, body_cube_data_shared, head_cube_data_shared},
            .cube_position_in_world_array = {feet_cube_world_position, body_cube_world_position, head_cube_world_position}
        };
    }

    // Determine Horizontal Speed
    float getHorizontalSpeed(const CubesPlayerIsInside& cubes_player_is_inside) {
        float horizontal_speed_modifier = 1.0f;
        for (int i = 0; i < cubes_player_is_inside.cube_data_shared_array.size(); ++i) {
            horizontal_speed_modifier = std::min(horizontal_speed_modifier, static_cast<float>(cubes_player_is_inside.cube_data_shared_array[i].cube_player_interaction.horizontal_speed_modifier));
        }
        return PLAYER_SPEED * horizontal_speed_modifier;
    }

    // Determine Vertical Speed
    float getVerticalSpeed(const CubesPlayerIsInside& cubes_player_is_inside) {
        float vertical_speed_modifier = 1.0f;
        for (int i = 0; i < cubes_player_is_inside.cube_data_shared_array.size(); ++i) {
            vertical_speed_modifier = std::min(vertical_speed_modifier, static_cast<float>(cubes_player_is_inside.cube_data_shared_array[i].cube_player_interaction.vertical_speed_modifier));
        }
        return PLAYER_GRAVITY * vertical_speed_modifier;
    }

    // Determine Sink/Float Speed
    float getSinkFloatSpeed(const CubesPlayerIsInside& cubes_player_is_inside) {
        float sink_float_rate = 0.0f;
        for (int i = 0; i < cubes_player_is_inside.cube_data_shared_array.size(); ++i) {
            sink_float_rate = std::min(sink_float_rate, static_cast<float>(cubes_player_is_inside.cube_data_shared_array[i].cube_player_interaction.sink_float_rate));
        }
        return sink_float_rate;
    }

    // Determine Jump Speed
    float getJumpSpeed() {
        return 1.0f * PLAYER_JUMP_SPEED;
    }

    // Determine Priority CubeMoveThroughType
    CubeMoveThroughType getPriorityCubeMoveThroughType(const CubesPlayerIsInside& cubes_player_is_inside) {
        for (std::size_t i = 0; i < cubes_player_is_inside.cube_data_shared_array.size(); ++i) {
            CubeMoveThroughType potential_move_mode = cubes_player_is_inside.cube_data_shared_array[i].cube_player_interaction.move_through_type;
            if (potential_move_mode == CubeMoveThroughType::impassable) {
                //std::cout << "impassable\n";
                return CubeMoveThroughType::impassable;
            }
            else if (potential_move_mode == CubeMoveThroughType::climable || potential_move_mode == CubeMoveThroughType::climableAndStandable) {  // Line significantly edited by Claude Code. (Entry 2)
                //std::cout << "climbable\n";
                return CubeMoveThroughType::climable;
            }
        }
        //std::cout << "passable\n";
        return CubeMoveThroughType::passable;
    }

    // Is Player On Ground
    bool playerIsOnGround(Player& r_player, World& world, bool crouching) {  // Line significantly edited by Claude Code. (Entry 2)
        // make an aabb at the player's feet, and determine if it overlaps with a solid cube's aabb
        const double ground_check_depth_eps = 0.05;
        
        const Vector3D collision_up = getCollisionUpWorld(r_player, world);
        const Vector3D feet_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, world) - collision_up * PLAYER_EYE_HEIGHT;
        const Vector3D center = feet_position - collision_up * (ground_check_depth_eps * 0.5);

        Vector3D p0_ = center - (collision_up * (ground_check_depth_eps * 0.5));
        Vector3D p1_ = center + (collision_up * (ground_check_depth_eps * 0.5));

        Vector3D p0 = Vector3D{
            std::min(p0_.x, p1_.x),
            std::min(p0_.y, p1_.y),
            std::min(p0_.z, p1_.z)
        } - ground_check_depth_eps;

        Vector3D p1 = Vector3D{
            std::max(p0_.x, p1_.x),
            std::max(p0_.y, p1_.y),
            std::max(p0_.z, p1_.z)
        } + ground_check_depth_eps;
        
        AABB feet_aabb = AABB(p0, p1);

        return aabbOverlapsImpassableCube(feet_aabb, world, !crouching, collision_up, dotProduct(feet_position, collision_up));  // Line significantly edited by Claude Code. (Entry 2)
    }

    // Determine Player AABB
    AABB getPlayerLevelAABB(PlayerState& m_player_state) {
        const double eyes_to_head_height = PLAYER_TOTAL_HEIGHT - PLAYER_EYE_HEIGHT;
        return AABB{
            {
                m_player_state.player_level_position.x - PLAYER_HALF_WIDTH,
                m_player_state.player_level_position.y - PLAYER_EYE_HEIGHT,
                m_player_state.player_level_position.z - PLAYER_HALF_WIDTH,
            }, 
            {
                m_player_state.player_level_position.x + PLAYER_HALF_WIDTH,
                m_player_state.player_level_position.y + eyes_to_head_height,
                m_player_state.player_level_position.z + PLAYER_HALF_WIDTH,
            }
        };
    }

    AABB getPlayerWorldAABB(Player& r_player, World& world) {
        Vector3D eye_world = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, world);
        Vector3D collision_up = getCollisionUpWorld(r_player, world);

        const double half_height = PLAYER_TOTAL_HEIGHT * 0.5;
        const double eye_to_center = half_height - PLAYER_EYE_HEIGHT;

        Vector3D center_world = eye_world + collision_up * eye_to_center;

        Vector3D half_extents = {
            PLAYER_HALF_WIDTH,
            PLAYER_HALF_WIDTH,
            PLAYER_HALF_WIDTH
        };

        if (collision_up.x != 0.0) half_extents.x = half_height;
        else if (collision_up.y != 0.0) half_extents.y = half_height;
        else half_extents.z = half_height;

        return AABB{
            center_world - half_extents,
            center_world + half_extents
        };
    }

    Vector3D resolveAABBMovement(AABB& player_aabb, Vector3D desired_world_delta, std::vector<AABB>& obstacles) {
        Vector3D resolved = desired_world_delta;

        for (AABB& obstacle : obstacles) resolved.y = obstacle.clipYCollide(player_aabb, resolved.y);
        player_aabb.move(0.0, resolved.y, 0.0);

        for (AABB& obstacle : obstacles) resolved.x = obstacle.clipXCollide(player_aabb, resolved.x);
        player_aabb.move(resolved.x, 0.0, 0.0);

        for (AABB& obstacle : obstacles) resolved.z = obstacle.clipZCollide(player_aabb, resolved.z);
        player_aabb.move(0.0, 0.0, resolved.z);

        return resolved;
    }

    // Player Collision System
    void playerCollisionSystem(Player& r_player, World& world, CubeMoveThroughType move_through_type, float delta_time, bool crouching) {  // Line significantly edited by Claude Code. (Entry 2)
        if (delta_time <= 0.0f) return;

        Vector3D desired_level_delta = r_player.player_state.player_velocity * delta_time;
        double movement_length = desired_level_delta.vectorMagnitude();
        Vector3D desired_world_delta{0.0, 0.0, 0.0};

        if (movement_length > 1e-8) {
            desired_world_delta = WorldDirection_From_LevelDirection(desired_level_delta, world) * movement_length;
        }

        Vector3D player_world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, world);
        Vector3D player_up_world = WorldDirection_From_LevelDirection(r_player.player_state.player_up, world);
    
        AABB player_aabb = getPlayerWorldAABB(r_player, world);

        // Push Out Of Cubes Already Overlapped (the sweep below ignores these; happens when the collision axis flips at world edges)  // Line added by Claude Code. (Entry 7)
        Vector3D push_up = getCollisionUpWorld(r_player, world);  // Line added by Claude Code. (Entry 7)
        double push_distance = 0.0;  // Line added by Claude Code. (Entry 7)
        for (AABB& overlapped : getImpassableCubeAABBs(player_aabb, world)) {  // Line added by Claude Code. (Entry 7)
            if (!player_aabb.intersects(overlapped)) continue;  // Line added by Claude Code. (Entry 7)
            double overlapped_top = std::max(dotProduct(overlapped.p0, push_up), dotProduct(overlapped.p1, push_up));  // Line added by Claude Code. (Entry 7)
            double player_bottom = std::min(dotProduct(player_aabb.p0, push_up), dotProduct(player_aabb.p1, push_up));  // Line added by Claude Code. (Entry 7)
            push_distance = std::max(push_distance, overlapped_top - player_bottom + player_aabb.eps);  // Line added by Claude Code. (Entry 7)
        }  // Line added by Claude Code. (Entry 7)
        if (push_distance > 0.0 && push_distance <= PLAYER_TOTAL_HEIGHT + player_aabb.eps) {  // Line significantly edited by Claude Code. (Entry 8) (an axis flip at a world edge can overlap up to ~1.65 deep; ceilings, which need more than the player's height, are still left alone)
            player_aabb.move(push_up.x * push_distance, push_up.y * push_distance, push_up.z * push_distance);  // Line added by Claude Code. (Entry 7)
            player_world_position = player_world_position + push_up * push_distance;  // Line added by Claude Code. (Entry 7)
            r_player.player_state.player_level_position = r_player.player_state.player_level_position + getWorldRotationQuat(world).quaternionRotateVector(push_up * push_distance);  // Line significantly edited by Claude Code. (Entry 22)
        }  // Line added by Claude Code. (Entry 7)

        AABB search_aabb = player_aabb;

        search_aabb.expand(
            desired_world_delta.x,
            desired_world_delta.y,
            desired_world_delta.z
        );

        Vector3D collision_up = getCollisionUpWorld(r_player, world);  // Line added by Claude Code. (Entry 2)
        double feet_height = dotProduct(player_world_position, collision_up) - PLAYER_EYE_HEIGHT;  // Line added by Claude Code. (Entry 2)
        std::vector<AABB> obstacles = getImpassableCubeAABBs(search_aabb, world, !crouching, collision_up, feet_height);  // Line significantly edited by Claude Code. (Entry 2)
        AABB start_aabb = player_aabb;  // Line added by Claude Code. (Entry 31) (resolveAABBMovement moves player_aabb, keep the start for the step-up retry)
        Vector3D resolved_world_delta = resolveAABBMovement(player_aabb, desired_world_delta, obstacles);

        // Step-Up: if grounded and blocked sideways, retry the move lifted by step_height (up, across, back down) and keep it if it gets further  // Line added by Claude Code. (Entry 31)
        const double step_height = 0.3;  // Line added by Claude Code. (Entry 31) (above the 0.25 slope steps, below 0.5 half blocks)
        bool stepped_up = false;  // Line added by Claude Code. (Entry 31)
        Vector3D desired_horizontal = desired_world_delta - collision_up * dotProduct(desired_world_delta, collision_up);  // Line added by Claude Code. (Entry 31)
        Vector3D resolved_horizontal = resolved_world_delta - collision_up * dotProduct(resolved_world_delta, collision_up);  // Line added by Claude Code. (Entry 31)
        if (r_player.player_state.player_is_grounded && resolved_horizontal.vectorMagnitude() + 1e-6 < desired_horizontal.vectorMagnitude()) {  // Line added by Claude Code. (Entry 31)
            AABB step_search_aabb = search_aabb;  // Line added by Claude Code. (Entry 31)
            step_search_aabb.expand(collision_up.x * step_height, collision_up.y * step_height, collision_up.z * step_height);  // Line added by Claude Code. (Entry 31)
            std::vector<AABB> step_obstacles = getImpassableCubeAABBs(step_search_aabb, world, !crouching, collision_up, feet_height);  // Line added by Claude Code. (Entry 31)
            AABB step_aabb = start_aabb;  // Line added by Claude Code. (Entry 31)
            Vector3D up_delta = resolveAABBMovement(step_aabb, collision_up * step_height, step_obstacles);  // Line added by Claude Code. (Entry 31)
            Vector3D across_delta = resolveAABBMovement(step_aabb, desired_horizontal, step_obstacles);  // Line added by Claude Code. (Entry 31)
            Vector3D down_delta = resolveAABBMovement(step_aabb, collision_up * -dotProduct(up_delta, collision_up), step_obstacles);  // Line added by Claude Code. (Entry 31)
            if (across_delta.vectorMagnitude() > resolved_horizontal.vectorMagnitude() + 1e-6) {  // Line added by Claude Code. (Entry 31)
                resolved_world_delta = up_delta + across_delta + down_delta;  // Line added by Claude Code. (Entry 31)
                stepped_up = true;  // Line added by Claude Code. (Entry 31)
            }  // Line added by Claude Code. (Entry 31)
        }  // Line added by Claude Code. (Entry 31)

        QuaternionD world_to_level = getWorldRotationQuat(world);  // Line significantly edited by Claude Code. (Entry 22)
        Vector3D resolved_level_delta = world_to_level.quaternionRotateVector(resolved_world_delta);
        r_player.player_state.player_level_position = r_player.player_state.player_level_position + resolved_level_delta;

        r_player.player_state.player_velocity = resolved_level_delta / delta_time;
        if (stepped_up) r_player.player_state.player_velocity = r_player.player_state.player_velocity - r_player.player_state.player_up * dotProduct(r_player.player_state.player_velocity, r_player.player_state.player_up);  // Line added by Claude Code. (Entry 31) (the lift is a teleport, not upward speed; otherwise the player launches)
    }
}

void updatePositionInSpace(Player& r_player, float delta_time) {
    Vector3D wish_movement_dir_horizontal = {0.0, 0.0, 0.0};
    Vector3D wish_movement_dir_vertical = {0.0, 0.0, 0.0};  // a vector because 'up' direction is relative

    if (r_player.controls_state.move_forwards) wish_movement_dir_horizontal = wish_movement_dir_horizontal + r_player.player_state.player_forward;
    if (r_player.controls_state.move_backwards) wish_movement_dir_horizontal = wish_movement_dir_horizontal - r_player.player_state.player_forward;
    if (r_player.controls_state.move_left) wish_movement_dir_horizontal = wish_movement_dir_horizontal + r_player.player_state.player_right;
    if (r_player.controls_state.move_right) wish_movement_dir_horizontal = wish_movement_dir_horizontal - r_player.player_state.player_right;

    wish_movement_dir_horizontal = wish_movement_dir_horizontal.vectorNormalized();  // normalize avoids faster diagonal travel bug

    if (r_player.controls_state.jump) wish_movement_dir_vertical = wish_movement_dir_vertical + r_player.player_state.player_up;
    if (r_player.controls_state.crouch) wish_movement_dir_vertical = wish_movement_dir_vertical - r_player.player_state.player_up;

    Vector3D movement_delta = (wish_movement_dir_horizontal + wish_movement_dir_vertical) * getFlySpeed(r_player.player_state, r_player.controls_state) * static_cast<double>(delta_time);
    r_player.player_state.player_level_position = r_player.player_state.player_level_position + movement_delta;
}

void updatePositionInWorld(Player& r_player, World& r_world, float delta_time) {
    Vector3D wish_movement_dir_horizontal = {0.0, 0.0, 0.0};
    Vector3D wish_movement_dir_vertical = {0.0, 0.0, 0.0};  // a vector because 'up' direction is relative
    if (r_player.player_state.player_jump_cooldown > 0) {
        r_player.player_state.player_jump_cooldown -= 1;
    }

    if (r_player.controls_state.move_forwards) wish_movement_dir_horizontal = wish_movement_dir_horizontal + r_player.player_state.player_forward;
    if (r_player.controls_state.move_backwards) wish_movement_dir_horizontal = wish_movement_dir_horizontal - r_player.player_state.player_forward;
    if (r_player.controls_state.move_left) wish_movement_dir_horizontal = wish_movement_dir_horizontal + r_player.player_state.player_right;
    if (r_player.controls_state.move_right) wish_movement_dir_horizontal = wish_movement_dir_horizontal - r_player.player_state.player_right;

    wish_movement_dir_horizontal = wish_movement_dir_horizontal.vectorNormalized();  // normalize avoids faster diagonal travel bug

    // Case 1: Flying
    if (r_player.player_state.player_is_flying) {
        if (r_player.controls_state.jump) wish_movement_dir_vertical = wish_movement_dir_vertical + r_player.player_state.player_up;
        if (r_player.controls_state.crouch) wish_movement_dir_vertical = wish_movement_dir_vertical - r_player.player_state.player_up;

        Vector3D movement_delta = (wish_movement_dir_horizontal + wish_movement_dir_vertical) * getFlySpeed(r_player.player_state, r_player.controls_state) * static_cast<double>(delta_time);
        r_player.player_state.player_level_position = r_player.player_state.player_level_position + movement_delta;
    }

    // Case 2: Is Not Flying
    else {

        // Pull Data
        const CubesPlayerIsInside cubes_player_is_inside = getCubesPlayerIsInside(r_player, r_world);
        float horizontal_speed = getHorizontalSpeed(cubes_player_is_inside);
        float vertical_speed = getVerticalSpeed(cubes_player_is_inside);
        float sink_float_speed = getSinkFloatSpeed(cubes_player_is_inside);
        float jump_speed = getJumpSpeed();
        CubeMoveThroughType move_through_type = getPriorityCubeMoveThroughType(cubes_player_is_inside);
        r_player.player_state.player_is_grounded = playerIsOnGround(r_player, r_world, r_player.controls_state.crouch);  // Line significantly edited by Claude Code. (Entry 2)
        //if (m_player_state.player_is_grounded) std::cout << "grounded\n";
        Vector3D player_velocity_vertical = r_player.player_state.player_up * dotProduct(r_player.player_state.player_velocity, r_player.player_state.player_up);
        Vector3D player_velocity_horizontal = r_player.player_state.player_velocity - player_velocity_vertical;  // more efficient to not use vectorRemoveComponents() in this case

        // Horizontal Movement (Walking)
        if (wish_movement_dir_horizontal.vectorMagnitude() > 1e-8) {
            double player_acceleration = PLAYER_AIR_ACCELERATION;
            if (r_player.player_state.player_is_grounded) player_acceleration = PLAYER_GROUND_ACCELERATION;

            Vector3D wish_movement_vel_horizontal = wish_movement_dir_horizontal * horizontal_speed;
            Vector3D add_velocity = wish_movement_vel_horizontal - player_velocity_horizontal;

            double add_velocity_magnitude = add_velocity.vectorMagnitude();

            add_velocity = (add_velocity / add_velocity_magnitude) * std::min(add_velocity_magnitude, player_acceleration * delta_time);
            player_velocity_horizontal = player_velocity_horizontal + add_velocity;
        } else {
            player_velocity_horizontal = player_velocity_horizontal * std::pow(PLAYER_FRICTION, delta_time / 0.05);
        }

        // Vertical Movement (Case 1: Climable Medium)
        if (move_through_type == CubeMoveThroughType::climable) {
            if (r_player.controls_state.jump) wish_movement_dir_vertical = wish_movement_dir_vertical + r_player.player_state.player_up;
            if (r_player.controls_state.crouch) wish_movement_dir_vertical = wish_movement_dir_vertical - r_player.player_state.player_up;
            // if plr_up_speed <= 0.0: plr_vel_vert = -plr_up_dir * speed_hori * sink_rate
            //Vector3D movement_delta = (wish_movement_dir_horizontal * horizontal_speed + wish_movement_dir_vertical * vertical_speed + m_player_state.player_up * sink_float_speed) * static_cast<double>(delta_time);
            
            player_velocity_horizontal = wish_movement_dir_horizontal * horizontal_speed;
            player_velocity_vertical = (wish_movement_dir_vertical * vertical_speed + r_player.player_state.player_up * sink_float_speed);
        }

        // Vertical Movement (Case 2: Falling)
        else if (move_through_type == CubeMoveThroughType::passable) {
            double player_speed_vertical = dotProduct(player_velocity_vertical, r_player.player_state.player_up);
            double player_maximum_fall_speed = PLAYER_MAX_FALL_SPEED * vertical_speed;
            if (player_speed_vertical < -player_maximum_fall_speed) {
                player_velocity_vertical = r_player.player_state.player_up * -1.0 * player_maximum_fall_speed;
            } else if (!r_player.player_state.player_is_grounded) {
                player_velocity_vertical = player_velocity_vertical - (r_player.player_state.player_up * vertical_speed * delta_time);
            }
        }

        // Vertical Movement (Case 3: Jumping)
        if (r_player.controls_state.jump && r_player.player_state.player_jump_cooldown == 0 && move_through_type != CubeMoveThroughType::climable) {
            if (r_player.player_state.player_is_grounded && r_player.player_state.player_was_grounded) {
                player_velocity_vertical = r_player.player_state.player_up * jump_speed;
                r_player.player_state.player_is_grounded = false;
                r_player.player_state.player_jump_cooldown = PLAYER_JUMP_COOLDOWN_FRAMES;
            }
        }

        // Recombine Velocity Components
        r_player.player_state.player_velocity = player_velocity_horizontal + player_velocity_vertical;

        // Collision System
        playerCollisionSystem(r_player, r_world, move_through_type, delta_time, r_player.controls_state.crouch);  // Line significantly edited by Claude Code. (Entry 2)

        // Update On Ground
        r_player.player_state.player_was_grounded = r_player.player_state.player_is_grounded;
        
    }
}
