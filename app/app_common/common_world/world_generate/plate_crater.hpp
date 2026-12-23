#pragma once

#include "plate_grid.hpp"

#include <vector>

std::vector<PlateCraterData> buildPlateCraters(std::vector<PlateGridPointData>& r_plate_grid_value_vector, std::vector<PlatePolygonData>& r_plate_polygons_data, World& r_world);
