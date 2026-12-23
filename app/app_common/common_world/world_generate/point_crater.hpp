#pragma once

#include "../world.hpp"
#include "point_plate.hpp"

struct CraterFields {
    float crater_distance_field = 1e9f;
    float crater_height_field = 0.0f;
    float normalized_distance = 1.0f;  // this is defined and set in point_height.cpp, not here
};

CraterFields getCraterFields(Vector3I point, World& r_world, PlateFields& r_plate_fields, bool get_height_too = true);
