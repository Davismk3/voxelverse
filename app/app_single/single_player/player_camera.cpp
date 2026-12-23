#include "player_camera.hpp"

Matrix4F getViewMatrix(Player& r_player) {
    Vector3F camera_position = {
        static_cast<float>(r_player.player_state.player_level_position.x),
        static_cast<float>(r_player.player_state.player_level_position.y),
        static_cast<float>(r_player.player_state.player_level_position.z)
    };
    Vector3F camera_forward = {
        static_cast<float>(r_player.player_state.player_look.x),
        static_cast<float>(r_player.player_state.player_look.y),
        static_cast<float>(r_player.player_state.player_look.z)
    };
    Vector3F camera_up = {
        static_cast<float>(r_player.player_state.player_up.x),
        static_cast<float>(r_player.player_state.player_up.y),
        static_cast<float>(r_player.player_state.player_up.z)
    };
    // input doubles into lookatmatrix, but still return float
    return Matrix4F::lookAtMatrix(camera_position, camera_position + camera_forward, camera_up);
}

Matrix4F getViewMatrix_CameraRelative(Player& r_player) {
    Vector3F camera_position = {0.0f, 0.0f, 0.0f};
    Vector3F camera_forward = {
        static_cast<float>(r_player.player_state.player_look.x),
        static_cast<float>(r_player.player_state.player_look.y),
        static_cast<float>(r_player.player_state.player_look.z)
    };
    Vector3F camera_up = {
        static_cast<float>(r_player.player_state.player_up.x),
        static_cast<float>(r_player.player_state.player_up.y),
        static_cast<float>(r_player.player_state.player_up.z)
    };
    // input doubles into lookatmatrix, but still return float
    return Matrix4F::lookAtMatrix(camera_position, camera_position + camera_forward, camera_up);
}

Matrix4F getProjMatrix(float aspect) {
    float fov_radians = 70.0f * PI / 180.0f;
    return Matrix4F::perspectiveMatrix(fov_radians, aspect, 0.1f, DRAW_DISTANCE);
}

Matrix4F getProjMatrix_Large(float aspect) {
    float fov_radians = 70.0f * PI / 180.0f;
    return Matrix4F::perspectiveMatrix(fov_radians, aspect, 20.0f, 2000000.0f);
}
