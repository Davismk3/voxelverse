#pragma once

#include "../world.hpp"

#include "../../../../engine/engine_utility/random.hpp"

struct RandomFields {
    float noise_1 = 0.0f;
    float noise_2 = 0.0f;
    float noise_3 = 0.0f;
    float point_hash = 0.0f;
    float plate_hash = 0.0f;  // set in point_plate.cpp
};

RandomFields getRandomFields(Point point, World& r_world);
