#pragma once

#include "player_state.hpp"
#include "player_parameters.hpp"

#include "../single_controls/controls_state.hpp"

struct Player {
    PlayerParameters player_parameters;
    PlayerState player_state;
    ControlsState controls_state{};  // every player owns a controls state, which is coppied from the simulation
};
