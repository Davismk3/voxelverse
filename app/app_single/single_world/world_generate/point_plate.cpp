#include "point_plate.hpp"

namespace {

    // Determine Plate Type 
    PlateType getPlateType(int plate_id, World& world) {
        float plate_value = (hash11(plate_id, 0, 0, world.world_parameters.seed + 2001) + 1.0f) * 0.5f;
        if (plate_value > world.world_parameters.continent_parameters.continents_fraction) return PlateType::Type1;
        return PlateType::Type2;
    }
    
    // Determine Distance To Plate Border Of PlateType 'target_plate_type'
    float getBorderDistance(const std::array<PlateType, 127>& plate_type_array, const std::array<float, 127>& plate_center_dist_array, PlateType target_plate_type, World& r_world) {
        float border_distance = 1e18f;
        for (int i = 1; i < r_world.world_parameters.plate_parameters.plate_count; ++i) {
            PlateType plate_type = plate_type_array[i];
            if (plate_type == target_plate_type) {
                border_distance = plate_center_dist_array[i] - plate_center_dist_array[0];
                return border_distance;
            }
            else continue;
        }
        return border_distance;
    }

}

PlateFields getPlateFields(Vector3I point, World& r_world) {
     float plate_border_shape = r_world.world_parameters.plate_parameters.plate_border_shape * r_world.world_parameters.plate_parameters.plate_scale / r_world.world_parameters.plate_parameters.plate_reference_scale;

    float warp_x = brownianNoise(
        point.x, point.y, point.z,
        r_world.world_parameters.seed + 1,
        r_world.world_parameters.plate_parameters.plate_roughness,
        0.5f,
        2.0f,
        plate_border_shape
    ) * r_world.world_parameters.plate_parameters.plate_stretching;
    float warp_y = brownianNoise(
        point.x, point.y, point.z,
        r_world.world_parameters.seed + 2,
        r_world.world_parameters.plate_parameters.plate_roughness,
        0.5f,
        2.0f,
        plate_border_shape
    ) * r_world.world_parameters.plate_parameters.plate_stretching;
    float warp_z = brownianNoise(
        point.x, point.y, point.z,
        r_world.world_parameters.seed + 3,
        r_world.world_parameters.plate_parameters.plate_roughness,
        0.5f,
        2.0f,
        plate_border_shape
    ) * r_world.world_parameters.plate_parameters.plate_stretching;

    float plate_x_unwarped = point.x * r_world.world_parameters.plate_parameters.plate_scale;
    float plate_y_unwarped = point.y * r_world.world_parameters.plate_parameters.plate_scale;
    float plate_z_unwarped = point.z * r_world.world_parameters.plate_parameters.plate_scale;

    float plate_x = plate_x_unwarped + warp_x;
    float plate_y = plate_y_unwarped + warp_y;
    float plate_z = plate_z_unwarped + warp_z;

    Vector3F scaled_point = {plate_x, plate_y, plate_z};

    int plate_ix = int(std::floor(plate_x));
    int plate_iy = int(std::floor(plate_y));
    int plate_iz = int(std::floor(plate_z));
    
    Vector3F owner_plate_center = {0.0f, 0.0f, 0.0f};

    std::array<float, 127> plate_center_dist_array; plate_center_dist_array.fill(1e18f);
    std::array<PlateType, 127> plate_type_array; plate_type_array.fill(PlateType::Type1);
    std::array<int, 127> plate_id_array; plate_id_array.fill(0);

    for (int plate_id = 0; plate_id < r_world.world_parameters.plate_parameters.plate_count; ++plate_id) {
        //Vector3F plate_center = PlateId_To_PlateCenter(plate_id, r_world);
        Vector3F plate_center = r_world.world_state.plate_centers_list[plate_id];

        float dx = plate_x - plate_center.x;
        float dy = plate_y - plate_center.y;
        float dz = plate_z - plate_center.z;

        float plate_center_dist = std::sqrt(dx * dx + dy * dy + dz * dz);

        if (plate_center_dist < plate_center_dist_array[plate_id]) {
            int i = r_world.world_parameters.plate_parameters.plate_count - 1;

            while (i > 0 && plate_center_dist < plate_center_dist_array[i - 1]) {
                plate_center_dist_array[i] = plate_center_dist_array[i - 1];
                plate_type_array[i] = plate_type_array[i - 1];
                plate_id_array[i] = plate_id_array[i - 1];
                i -= 1;
            }

            plate_center_dist_array[i] = plate_center_dist;
            plate_type_array[i] = getPlateType(plate_id, r_world);
            plate_id_array[i] = plate_id;

            if (i == 0) {
                owner_plate_center.x = plate_center.x;
                owner_plate_center.y = plate_center.y;
                owner_plate_center.z = plate_center.z;
            }
        }
    }

    float plate_relative_x = plate_x - owner_plate_center.x;
    float plate_relative_y = plate_y - owner_plate_center.y;
    float plate_relative_z = plate_z - owner_plate_center.z;

    float type2_border_distance = getBorderDistance(plate_type_array, plate_center_dist_array, PlateType::Type2, r_world);
    float type1_border_distance = getBorderDistance(plate_type_array, plate_center_dist_array, PlateType::Type1, r_world);
    float any_border_distance = std::min(type2_border_distance, type1_border_distance);

    return PlateFields{
        .plate_ids = plate_id_array,
        .plate_types = plate_type_array,
        .plate_center_distances = plate_center_dist_array,
        .any_border_distance = any_border_distance,
        .type1_border_distance = type1_border_distance,
        .type2_border_distance = type2_border_distance,
        .point_plate_relative = {plate_relative_x, plate_relative_y, plate_relative_z},
        .point_plate_unwarped = {plate_x_unwarped, plate_y_unwarped, plate_z_unwarped},
        .point_plate_scaled = scaled_point,
        .owner_plate_center = owner_plate_center,
    };
}