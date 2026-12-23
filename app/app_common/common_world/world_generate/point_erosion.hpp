#pragma once 

#include "point_height.hpp"
#include "point_climate.hpp"
#include "point_materials.hpp"
#include "point_random.hpp"

struct BlendedValues {
    float c = 0.0f;
    float s = 0.0f;
};

struct ErosionFields {
    float erosion_field = 0.0f;
    float slope_field = 0.0f;
};

enum class UV {
    XY,
    XZ,
    YZ,
};

struct SurfaceFields {
    PlateFields plate_fields;
    BasicFields basic_fields;
    ContinentFields continent_fields;
    float height_field = 0.0f;
    CraterFields crater_fields;
    RiverFields river_fields;
    MaterialFields material_fields;
    ClimateFields climate_fields;  // includes pre-erosion slope
    ErosionFields erosion_fields;
    RandomFields random_fields;
};

ErosionFields getErosionFields(Vector3I point, UV uv, SurfaceFields& r_surface_fields, SurfaceFields& r_surface_fields_u, SurfaceFields& r_surface_fields_v, World& r_world);
