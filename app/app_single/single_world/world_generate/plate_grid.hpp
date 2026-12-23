#pragma once

#include "plate_center.hpp"
#include "plate_geometry.hpp"

#include "point_continent.hpp"
#include "point_height.hpp"
#include "point_climate.hpp"

struct PlateGridPointData {
    Point grid_point;
    AxisDirection world_face;
    float height_field;
    Climate climate_field;
    float true_border_distance;
};

// The Plate Grid, A Digital Frontier...
std::vector<PlateGridPointData> buildPlateGrid(std::vector<PlatePolygonData>& r_plate_polygons_data, World& r_world);
