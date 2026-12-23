#pragma once

#include "../world.hpp"
#include "point_plate.hpp"

struct RiverFields {
    float river_distance_field = 1e9f;
    float river_height_field = 0.0f;
    float normalized_distance = 1.0f;  // this is defined and set in point_height.cpp, not here
};

RiverFields getRiverFields(Vector3I point, World& r_world, PlateFields& r_plate_fields, bool get_height_too = true);
// get_height_too = false returns/sets only distance; this is useful in chunk generation for non interpolation
