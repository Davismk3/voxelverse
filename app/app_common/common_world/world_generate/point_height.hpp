#pragma once

#include "../world.hpp"

#include "point_continent.hpp"
#include "point_basic.hpp"

#include "point_river.hpp"
#include "point_crater.hpp"

float getHeightField_Raw(ContinentFields& r_continent_fields, BasicFields& r_basic_fields, World& r_world);
float getHeightField_Grid(ContinentFields& r_continent_fields, BasicFields& r_basic_fields, World& r_world);
float getHeightField_NoErosion(float& r_height_field, ContinentFields& r_continent_fields, BasicFields& r_basic_fields, RiverFields& r_river_fields, CraterFields& r_crater_fields, World& r_world);
float getHeightField_Erosion(float& r_height_field, RiverFields& r_river_fields, CraterFields& r_crater_fields, float& r_erosion_field, World& r_world);
