#pragma once

#include "../world.hpp"

#include "point_plate.hpp"

#include "../../../../engine/engine_utility/vector.hpp"
#include "../../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)

struct ContinentFields {

    // Core Fields
    float crust_field = 0.0f;
    float islands_field = 0.0f;
    float land_field = 0.0f;
    float mountains_field = 0.0f;
    float plateau_field = 0.0f;
    float hotspot_field = 0.0f;
    float valley_field = 0.0f;
    float peak_field = 0.0f;
    float noise_field = 0.0f;
    
    // Rain Shadows
    float shadow_border_field = 1.0f;
    float shadow_interior_field = 0.0f;
    
    // Teconic Plate Drift
    float drift_scalar_field = 0.0f;
    Vector3F drift_vector_field = {0.0f, 0.0f, 0.0f};
    
    // Plate Identification
    int plate_id = 0;
    PlateType plate_type = PlateType::Type2;
    float true_border_distance = 0.0f;
};

ContinentFields getContinentFields(Vector3I point, PlateFields& r_plate_fields, World& r_world);
