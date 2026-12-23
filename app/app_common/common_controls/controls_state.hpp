#pragma once

#include <cstdint>

struct ControlsState {
    bool press_left_mouse = false;
    bool press_right_mouse = false;
    bool press_middle_mouse = false;

    bool click_left_mouse = false;

    bool pick_cube = false;
    bool place_cube = false;

    bool move_forwards = false;
    bool move_backwards = false;
    bool move_left = false;
    bool move_right = false;

    bool run = false;
    bool fly = false;
    bool toggle_inventory = false;
    bool drop = false;
    bool open_chat = false;
    bool jump = false;
    bool crouch = false;

    bool press_escape = false;
    bool press_exit = false;

    float move_mouse_du = 0.0f;
    float move_mouse_dv = 0.0f;  

    bool toggle_flying = false;
    bool toggle_speed = false;

    bool to_simulation_screen = false;
    bool to_title_screen = false;
    bool to_create_screen = false;

    float scroll_remainder = 0.0f;
    int scroll_delta = 0;

    std::int8_t selected_hotbar = 1;
};
