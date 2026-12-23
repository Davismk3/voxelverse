#pragma once

#include "plate_grid.hpp"

#include <vector>

struct PlateGridPointData_And_Validity {
    PlateGridPointData plate_grid_point_data;
    bool downstream_point_exists;
    bool reached_another_river;
};

std::vector<PlateRiverSegmentData> buildPlateRivers(std::vector<PlateGridPointData>& r_plate_grid_value_vector, std::vector<PlatePolygonData>& r_plate_polygons_data, World& r_world);
