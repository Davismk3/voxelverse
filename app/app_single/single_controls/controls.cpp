#include "controls.hpp"

#include <algorithm>

void developerControls(Input& input, ScreenManager& screen_manager) {
    //if (input.inputMousePressed(MouseButton::left)) input.inputSetMouseCaptured(true);
    //if (input.inputKeyPressed(Key::Escape)) input.inputSetMouseCaptured(false);
    //if (input.inputKeyPressed(Key::A)) screen_manager.current_screen = ScreenType::Simulation;
    //if (input.inputKeyPressed(Key::S)) screen_manager.current_screen = ScreenType::Title;
}

void userControls(Input& input, ScreenManager& screen_manager, ControlsState& controls_state, Window& window) {
    if (input.inputMouseCaptured()) {
        controls_state.click_left_mouse = input.inputMousePressed(MouseButton::left);
    }

    // Simulation Screen
    if (controls_state.to_simulation_screen) {
        screen_manager.m_current_screen = ScreenType::Simulation;
        input.inputSetMouseCaptured(true);
        controls_state.to_simulation_screen = false;

    // Title Screen
    } else if (controls_state.to_title_screen) {
        screen_manager.m_current_screen = ScreenType::Title;
        input.inputSetMouseCaptured(false);
        controls_state.to_title_screen = false;
    }
    //if (controls_state.simulation_to_title) screen_manager.current_screen = ScreenType::Title;

    if (controls_state.press_exit) window.windowClose();

    controls_state.move_forwards = input.inputKeyDown(Key::W);
    controls_state.move_backwards = input.inputKeyDown(Key::S);
    controls_state.move_left = input.inputKeyDown(Key::A);
    controls_state.move_right = input.inputKeyDown(Key::D);

    controls_state.jump = input.inputKeyDown(Key::Space);
    controls_state.crouch = input.inputKeyDown(Key::LShift);

    controls_state.move_mouse_du = input.inputMouseDeltaU();
    controls_state.move_mouse_dv = input.inputMouseDeltaV();

    controls_state.press_escape = input.inputKeyPressed(Key::Escape);

    controls_state.toggle_flying = input.inputKeyPressed(Key::F);
    controls_state.toggle_speed = input.inputKeyPressed(Key::R);
    controls_state.toggle_inventory = input.inputKeyPressed(Key::E);

    const double SCROLL_STEP_THRESHOLD = 0.05;
    controls_state.scroll_remainder += input.getMouseScroll();
    controls_state.scroll_delta = static_cast<int>(controls_state.scroll_remainder / SCROLL_STEP_THRESHOLD);
    controls_state.scroll_remainder -= static_cast<double>(controls_state.scroll_delta) * SCROLL_STEP_THRESHOLD;
    controls_state.scroll_delta = std::clamp(controls_state.scroll_delta, -1, 1);
    if (controls_state.scroll_delta != 0) {
        int hotbar_index = controls_state.selected_hotbar == 0 ? 9 : controls_state.selected_hotbar - 1;
        hotbar_index -= controls_state.scroll_delta;
        hotbar_index %= 10;
        if (hotbar_index < 0) hotbar_index += 10;
        controls_state.selected_hotbar = hotbar_index == 9 ? 0 : static_cast<int8_t>(hotbar_index + 1);
    }

    // CAREFUL, use controls_state... = input... for new key additions, NOT CONDITIONALS LIKE BELOW

    if (input.inputKeyPressed(Key::One)) controls_state.selected_hotbar = 1;
    else if (input.inputKeyPressed(Key::Two)) controls_state.selected_hotbar = 2;
    else if (input.inputKeyPressed(Key::Three)) controls_state.selected_hotbar = 3;
    else if (input.inputKeyPressed(Key::Four)) controls_state.selected_hotbar = 4;
    else if (input.inputKeyPressed(Key::Five)) controls_state.selected_hotbar = 5;
    else if (input.inputKeyPressed(Key::Six)) controls_state.selected_hotbar = 6;
    else if (input.inputKeyPressed(Key::Seven)) controls_state.selected_hotbar = 7;
    else if (input.inputKeyPressed(Key::Eight)) controls_state.selected_hotbar = 8;
    else if (input.inputKeyPressed(Key::Nine)) controls_state.selected_hotbar = 9;
    else if (input.inputKeyPressed(Key::Zero)) controls_state.selected_hotbar = 0;
    // -1, = 9 if -1

    if (input.inputKeyDown(Key::SemiColon) && input.inputKeyDown(Key::Escape)) controls_state.to_title_screen = true;;
}
