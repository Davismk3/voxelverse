#include "plate_center.hpp"

/* PlateId -> PlateCenter:
// -
PlateCenter (Vector3F) is normalized to the plate scale, and is not in world coordinates.*/
Vector3F PlateId_To_PlateCenter(int plate_id, World& r_world) {
    float golden_angle = PI * (3.0f - std::sqrt(5.0f));
    float y = 1.0f - (2.0f * plate_id + 1.0f) / r_world.world_parameters.plate_parameters.plate_count;
    float r = std::sqrt(1.0f - y * y);
    float angle = golden_angle * plate_id;

    float dx = std::cos(angle) * r;
    float dy = y;
    float dz = std::sin(angle) * r;

    float t = (r_world.world_parameters.plate_parameters.plate_scale * r_world.world_parameters.mantle_radius_cubes) / std::max({std::abs(dx), std::abs(dy), std::abs(dz)});
    float rx = hash11(0, 0, 0, r_world.world_parameters.seed + 3101 + plate_id);
    float ry = hash11(0, 0, 0, r_world.world_parameters.seed + 3102 + plate_id);
    float rz = hash11(0, 0, 0, r_world.world_parameters.seed + 3103 + plate_id);

    float jitter_scale = r_world.world_parameters.plate_parameters.plate_scale * r_world.world_parameters.mantle_radius_cubes;
    return Vector3F{
        dx * t + rx * r_world.world_parameters.plate_parameters.plate_jitter * jitter_scale,
        dy * t + ry * r_world.world_parameters.plate_parameters.plate_jitter * jitter_scale,
        dz * t + rz * r_world.world_parameters.plate_parameters.plate_jitter * jitter_scale
    };
}

// This returns the full list of plate centers for a given world.
std::vector<Vector3F> getWorldPlateCentersList(World& r_world) {
    std::vector<Vector3F> world_plate_centers;
    for (int plate_id = 0; plate_id < r_world.world_parameters.plate_parameters.plate_count; ++plate_id) {
        Vector3F plate_center = PlateId_To_PlateCenter(plate_id, r_world);
        world_plate_centers.push_back(plate_center);
    }
    return world_plate_centers;
}
