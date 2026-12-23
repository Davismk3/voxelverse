#include "point_basic.hpp"

BasicFields getBasicFields(Vector3I point, World& r_world) {
    BasicFields basic_fields;

    basic_fields.height_field = (brownianNoise(point.x, point.y, point.z, r_world.world_parameters.seed, r_world.world_parameters.basic_terrain_parameters.basic_octaves, 0.5, 2.0, r_world.world_parameters.basic_terrain_parameters.basic_scale) + 1.0f) / 2.0f;
    
    return basic_fields;
}
