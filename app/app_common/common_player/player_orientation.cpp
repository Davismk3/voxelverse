#include "player_orientation.hpp"

namespace {

    void updatePlayerRight(Player& r_player) {
        double eps = 1e-8; 
        r_player.player_state.player_x_ref = vectorRemoveComponents(r_player.player_state.player_x_ref, r_player.player_state.player_up).vectorNormalized();
        if (r_player.player_state.player_x_ref.vectorMagnitude() < eps) {
            Vector3D vector_fallback = {1.0, 0.0, 0.0};
            if (std::abs(dotProduct(r_player.player_state.player_x_ref, r_player.player_state.player_up)) > 0.99) {
                vector_fallback = {0.0, 0.0, 1.0};
            }
            r_player.player_state.player_x_ref = vectorRemoveComponents(vector_fallback, r_player.player_state.player_up).vectorNormalized();
        }
    }
}

void updateOrientation(Player& r_player, float delta_time) {
    r_player.player_state.player_yaw -= r_player.controls_state.move_mouse_du * MOUSE_SENSITIVITY;
    r_player.player_state.player_pitch -= r_player.controls_state.move_mouse_dv * MOUSE_SENSITIVITY;

    constexpr double max_pitch = 1.57;
    if (r_player.player_state.player_pitch > max_pitch) r_player.player_state.player_pitch = max_pitch;
    if (r_player.player_state.player_pitch < -max_pitch) r_player.player_state.player_pitch = -max_pitch;

    // Update X Reference
    updatePlayerRight(r_player);

    // Yaw Quaternion (Rotate Along Up Axis)
    QuaternionD yaw_rotation = QuaternionD::axisAngleQuaternion(r_player.player_state.player_up, r_player.player_state.player_yaw);

    Vector3D forward = yaw_rotation.quaternionRotateVector(r_player.player_state.player_x_ref);
    Vector3D right = crossProduct(forward, r_player.player_state.player_up).vectorNormalized();

    // Pitch Rotation (Rotate Along Right Axis)
    QuaternionD pitch_rotation = QuaternionD::axisAngleQuaternion(right, r_player.player_state.player_pitch);
    
    r_player.player_state.player_look = pitch_rotation.quaternionRotateVector(forward).vectorNormalized();
    r_player.player_state.player_forward = vectorRemoveComponents(r_player.player_state.player_look, r_player.player_state.player_up).vectorNormalized();
    r_player.player_state.player_right = crossProduct(r_player.player_state.player_up, r_player.player_state.player_forward).vectorNormalized();
}

void updateGravity_World(Player& r_player, World& r_world, float delta_time) {
    Vector3D world_position = worldPosition_From_LevelPosition(r_player.player_state.player_level_position, r_world);
    
    Vector3I gravity_direction = gravityDirection_From_PositionInWorld(world_position, r_world);
    Vector3D target = {
        static_cast<double>(gravity_direction.x),
        static_cast<double>(gravity_direction.y),
        static_cast<double>(gravity_direction.z)
    };
    QuaternionD rotation = getWorldRotationQuat(r_world);  // Line significantly edited by Claude Code. (Entry 22)
    target = rotation.quaternionRotateVector(target);
    target = target.vectorNormalized() * -1.0;
    float t = std::min(1.0f, GRAVITY_LERP_SPEED * delta_time);
    Vector3D blended = r_player.player_state.player_up * (1.0 - t) + target * (t); // Linear Interpolation

    r_player.player_state.player_up = blended.vectorNormalized();
}

void updateGravity_Space(Player& r_player, Vector3D gravity, float delta_time) {
    
    Vector3D target = gravity;
    QuaternionD rotation = QuaternionD::axisAngleQuaternion(Vector3D{0.0, 1.0, 0.0}, 0.0);
    target = rotation.quaternionRotateVector(target);
    target = target.vectorNormalized() * -1.0;
    float t = std::min(1.0f, GRAVITY_LERP_SPEED * delta_time);
    Vector3D blended = r_player.player_state.player_up * (1.0 - t) + target * (t); // Linear Interpolation

    r_player.player_state.player_up = blended.vectorNormalized();
}

// perhaps a setOrientation function? would possibly prevent jittering 