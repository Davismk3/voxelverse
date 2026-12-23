#include "point_continent.hpp"

namespace {

    // Determine Plate Drift
    Vector3F getPlateDrift(int owner_plate_id, Vector3F owner_plate_center, World& world) {
        Vector3F random_vector = {
            hash11(owner_plate_id, 0, 0, world.world_parameters.seed + 3101),
            hash11(owner_plate_id, 0, 0, world.world_parameters.seed + 3102),
            hash11(owner_plate_id, 0, 0, world.world_parameters.seed + 3103)
        };
        Vector3F plate_drift = crossProduct(owner_plate_center, random_vector);
        return plate_drift.vectorNormalized();
    }

    // Determine Local Drift
    Vector3F getLocalDrift(Vector3F plate_drift, float plate_x_unwarped, float plate_y_unwarped, float plate_z_unwarped) {
        float eps = 1e-18f;
        Vector3F local_normal = {plate_x_unwarped, plate_y_unwarped, plate_z_unwarped};
        local_normal = local_normal.vectorNormalized();
        Vector3F local_drift = crossProduct(plate_drift, local_normal);
        return local_drift.vectorNormalized();
    }

    // Determine Mountain Peaks Weight Field: this creates the individual mountains with sharp, blocky features.
    float getPeakWeight(float x, float y, float z, World& world) {
        float cx_s = x * world.world_parameters.continent_parameters.peaks_cell_scale;
        float cy_s = y * world.world_parameters.continent_parameters.peaks_cell_scale;
        float cz_s = z * world.world_parameters.continent_parameters.peaks_cell_scale;

        int ix = int(std::floor(cx_s));
        int iy = int(std::floor(cy_s));
        int iz = int(std::floor(cz_s));

        float nearest_distance = 1e18f;
        float second_distance = 1e18f;

        for (int offset_z = -1; offset_z <= 1; ++offset_z) {
            for (int offset_y = -1; offset_y <= 1; ++offset_y) {
                for (int offset_x = -1; offset_x <= 1; ++offset_x) {
                    Vector3I offset = {offset_x, offset_y, offset_z};
                    int nix = ix + offset.x;
                    int niy = iy + offset.y;
                    int niz = iz + offset.z;

                    float ccx_s = nix + 0.5f + hash11(nix, niy, niz, world.world_parameters.seed + 801) * world.world_parameters.continent_parameters.peaks_cell_shape;
                    float ccy_s = niy + 0.5f + hash11(nix, niy, niz, world.world_parameters.seed + 802) * world.world_parameters.continent_parameters.peaks_cell_shape;
                    float ccz_s = niz + 0.5f + hash11(nix, niy, niz, world.world_parameters.seed + 803) * world.world_parameters.continent_parameters.peaks_cell_shape;

                    float distance_x = cx_s - ccx_s;
                    float distance_y = cy_s - ccy_s;
                    float distance_z = cz_s - ccz_s;

                    // try this without the sqrt and see if it still is functional
                    float distance = std::sqrt(distance_x * distance_x + distance_y * distance_y + distance_z * distance_z);

                    if (distance < nearest_distance) {
                        second_distance = nearest_distance;
                        nearest_distance = distance;
                    } else if (distance < second_distance) {
                        second_distance = distance;
                    }
                }
            }
        }

        float border_distance = 0.5f * (second_distance - nearest_distance);
        if (border_distance < 0.0f) border_distance = 0.0f;
        float norm = 0.5f * (second_distance + nearest_distance) + 1e-12f;
        float value = border_distance / norm;
        if (value > 1.0f) value = 1.0f;

        return value;
    }

    // Skew Coefficient For Field Creation
    float skewCoeff(float p, float q) {
        return 1.0f / (std::pow(p / (p + q), p) * std::pow(q / (p + q), q));
    }

    // Drift Coefficient For Field Creation
    float driftCoeff(float drift_scalar_field, float field_coverage) {
        float drift_coeff = (drift_scalar_field + 2.0f * field_coverage - 1.0f) / (2.0f * field_coverage + 1e-8);
        if (drift_coeff > 0.0f) return drift_coeff;
        return 0.0f;
    }

    // Plateau Weight
    float getPlateauWeight(World& world, std::array<int, 127>& plate_id_list, std::array<PlateType, 127>& plate_type_list, std::array<float, 127>& plate_dist_list, Vector3F scaled_point) {
        float pair_fade_width = world.world_parameters.continent_parameters.plateau_bridge_width;
        float ocean_fade_width = world.world_parameters.continent_parameters.plateau_bridge_width;
        float plateau_weight = 0.0;
        float ocean_distance = 1e18f;

        float nearest_distance = plate_dist_list[0];
        for (int plate_i = 0; plate_i < world.world_parameters.plate_parameters.plate_count; ++plate_i) {
            if (plate_type_list[plate_i] == PlateType::Type1) {
                float border_distance = plate_dist_list[plate_i] - nearest_distance;
                if (border_distance < ocean_distance) ocean_distance = border_distance;
            }
        }

        float ocean_weight = smoothStep(ocean_distance / (ocean_fade_width + 1e-8f));
        Vector3F n_vect = Vector3F{scaled_point.x, scaled_point.y, scaled_point.z}.vectorNormalized();

        for (int plate_i = 0; plate_i < world.world_parameters.plate_parameters.plate_count - 1; ++plate_i) {
            if (plate_type_list[plate_i] == PlateType::Type1) continue;

            float pair_distance = plate_dist_list[plate_i] - nearest_distance;
            float pair_near_weight = 1.0f - smoothStep(pair_distance / (pair_fade_width + 1e-8f));

            std::uint8_t plate_id = plate_id_list[plate_i];
            //Vector3F plate_center = PlateId_To_PlateCenter(plate_id, world);
            Vector3F plate_center = world.world_state.plate_centers_list[plate_id];
            Vector3F plate_drift = getPlateDrift(plate_id, plate_center, world);
            Vector3F local_drift = getLocalDrift(plate_drift, scaled_point.x, scaled_point.y, scaled_point.z);

            for (int neighbor_plate_i = plate_i + 1; neighbor_plate_i < world.world_parameters.plate_parameters.plate_count; ++neighbor_plate_i) {
                if (plate_type_list[neighbor_plate_i] == PlateType::Type1) continue;

                float border_distance = plate_dist_list[neighbor_plate_i] - plate_dist_list[plate_i];
                float border_weight = 1.0f - smoothStep(border_distance / (pair_fade_width + 1e-8f)); 

                std::uint8_t neighbor_plate_id = plate_id_list[neighbor_plate_i];
                //Vector3F neighbor_plate_center = PlateId_To_PlateCenter(neighbor_plate_id, world);
                Vector3F neighbor_plate_center = world.world_state.plate_centers_list[neighbor_plate_id];

                Vector3F position_raw = neighbor_plate_center - plate_center;
                float position_ref_norm = position_raw.vectorMagnitude();
                float dot_norm = dotProduct(position_raw, n_vect);
                Vector3F position_final = (position_raw - (n_vect * dot_norm)) / position_ref_norm;

                Vector3F neighbor_plate_drift = getPlateDrift(neighbor_plate_id, neighbor_plate_center, world);
                Vector3F neighbor_local_drift = getLocalDrift(neighbor_plate_drift, scaled_point.x, scaled_point.y, scaled_point.z);

                float plate_closing = dotProduct(local_drift, position_final);
                float neighbor_plate_closing = -dotProduct(neighbor_local_drift, position_final);

                if (plate_closing > 0.0f && neighbor_plate_closing > 0.0f) {
                    float plate_closing_weight = smoothStep(plate_closing / (world.world_parameters.continent_parameters.plateau_closing_fade_width + 1e-8f));
                    float neighbor_plate_closing_weight = smoothStep(neighbor_plate_closing / (world.world_parameters.continent_parameters.plateau_closing_fade_width + 1e-8f));

                    float pair_score = border_weight * pair_near_weight * plate_closing * neighbor_plate_closing * plate_closing_weight * neighbor_plate_closing_weight;
                    if (pair_score > plateau_weight) plateau_weight = pair_score;
                }
            }
        }
        plateau_weight *= ocean_weight;
        return plateau_weight;
    }

    // Determine Peak Distance
    float getPeakDistance(float width, float p, float q) {
        return width * (p / (p + q));
    }

    // Hotspot Weight
    float getHotspotWeight(float x, float y, float z, Vector3F local_drift, World& world) {
        float scale = 0.3f;
        int octaves = 1;
        float drift_speed = 300.0f;

        float n1 = brownianNoise(x * scale, y * scale, z * scale, world.world_parameters.seed, octaves, 0.5f, 2.0f, 0.005f);
        n1 = float(std::tanh(8.0 * std::pow(n1, 2.0) - 6.0) + 1.0);

        x += local_drift.x * drift_speed;
        y += local_drift.y * drift_speed;
        z += local_drift.z * drift_speed;

        float n2 = brownianNoise(x * scale, y * scale, z * scale, world.world_parameters.seed, octaves, 0.5f, 2.0f, 0.005f);
        n2 = float(std::tanh(8.0 * std::pow(n2, 2.0) - 6.0) + 1.0);

        x += local_drift.x * drift_speed;
        y += local_drift.y * drift_speed;
        z += local_drift.z * drift_speed;

        float n3 = brownianNoise(x * scale, y * scale, z * scale, world.world_parameters.seed, octaves, 0.5f, 2.0f, 0.005f);
        n3 = float(std::tanh(8.0 * std::pow(n3, 2.0) - 6.0) + 1.0);

        /*tanhHelper(value, a=1, b=3, c=1, d=0, e=1, f=1):
        # - 
        return a * (np.tanh(b * value**c - d)**e + f)*/

        return n1 + n2 + n3;
    }
} 

ContinentFields getContinentFields(Vector3I point, PlateFields& r_plate_fields, World& r_world) {
    float crust_field = 0.0f;
    float islands_field = 0.0f;
    float land_field = 0.0f;
    float mountains_field = 0.0f;
    float plateau_field = 0.0f;
    float hotspot_field = 0.0f;
    float valley_field = 0.0f;
    float peak_field = 0.0f;
    float shadow_border_field = 0.0f;
    float shadow_interior_field = 0.0f;
    float drift_scalar_field = 0.0f;
    Vector3F drift_vector_field = {0.0f, 0.0f, 0.0f};

    Vector3F plate_drift = getPlateDrift(r_plate_fields.plate_ids[0], r_plate_fields.owner_plate_center, r_world);
    Vector3F local_drift = getLocalDrift(plate_drift, r_plate_fields.point_plate_unwarped.x, r_plate_fields.point_plate_unwarped.y, r_plate_fields.point_plate_unwarped.z);

    drift_vector_field = local_drift;
    drift_scalar_field = drift_vector_field.x * r_plate_fields.point_plate_relative.x + drift_vector_field.y * r_plate_fields.point_plate_relative.y + drift_vector_field.z * r_plate_fields.point_plate_relative.z;

    float continental_border_distance = r_plate_fields.type2_border_distance;

    // Oceanic Plate Handling
    if (r_plate_fields.plate_types[0] == PlateType::Type1) {
        if (continental_border_distance < 1e17) {
            float blend = 1.0f - continental_border_distance / (r_world.world_parameters.continent_parameters.oceanic_blend_width);
            crust_field = r_world.world_parameters.continent_parameters.oceanic_height + 
            (r_world.world_parameters.continent_parameters.continental_height - r_world.world_parameters.continent_parameters.oceanic_height) * 
            std::pow((1.0f - continental_border_distance / (r_world.world_parameters.continent_parameters.oceanic_blend_width)), r_world.world_parameters.continent_parameters.oceanic_blend_exponent);
        }

        // Hotspot Field ∈ [0, Amplitude]
        hotspot_field = 1.0f * r_plate_fields.any_border_distance / (r_world.world_parameters.continent_parameters.oceanic_blend_width + 1e-8) * getHotspotWeight(point.x, point.y, point.z, local_drift, r_world);
        
        shadow_interior_field = 0.0f;
    }

    // Continental Plate Handling
    else if (r_plate_fields.plate_types[0] == PlateType::Type2) {

        // Main Fields ∈ [0, Amplitude]
        crust_field = r_world.world_parameters.continent_parameters.continental_height;
        if (r_plate_fields.any_border_distance <= r_world.world_parameters.continent_parameters.land_width) {
            land_field = 
            r_world.world_parameters.continent_parameters.land_amplitude * 
            skewCoeff(r_world.world_parameters.continent_parameters.land_interior_skew, r_world.world_parameters.continent_parameters.land_border_skew) *
            driftCoeff(drift_scalar_field, r_world.world_parameters.continent_parameters.land_coverage) *
            std::pow(r_plate_fields.any_border_distance / r_world.world_parameters.continent_parameters.land_width, r_world.world_parameters.continent_parameters.land_interior_skew) * 
            std::pow(1.0f - r_plate_fields.any_border_distance / r_world.world_parameters.continent_parameters.land_width, r_world.world_parameters.continent_parameters.land_border_skew);
        }
        if (r_plate_fields.any_border_distance <= r_world.world_parameters.continent_parameters.islands_width) {
            islands_field = 
            r_world.world_parameters.continent_parameters.islands_amplitude * 
            skewCoeff(r_world.world_parameters.continent_parameters.islands_interior_skew, r_world.world_parameters.continent_parameters.islands_border_skew) *
            driftCoeff(drift_scalar_field, r_world.world_parameters.continent_parameters.islands_coverage) *
            std::pow(r_plate_fields.any_border_distance / r_world.world_parameters.continent_parameters.islands_width, r_world.world_parameters.continent_parameters.islands_interior_skew) * 
            std::pow(1.0f - r_plate_fields.any_border_distance / r_world.world_parameters.continent_parameters.islands_width, r_world.world_parameters.continent_parameters.islands_border_skew);
        }
        if (r_plate_fields.any_border_distance <= r_world.world_parameters.continent_parameters.mountains_width) {
            mountains_field = 
            r_world.world_parameters.continent_parameters.mountains_amplitude * 
            skewCoeff(r_world.world_parameters.continent_parameters.mountains_interior_skew, r_world.world_parameters.continent_parameters.mountains_border_skew) *
            driftCoeff(drift_scalar_field, r_world.world_parameters.continent_parameters.mountains_coverage) *
            std::pow(r_plate_fields.any_border_distance / r_world.world_parameters.continent_parameters.mountains_width, r_world.world_parameters.continent_parameters.mountains_interior_skew) * 
            std::pow(1.0f - r_plate_fields.any_border_distance / r_world.world_parameters.continent_parameters.mountains_width, r_world.world_parameters.continent_parameters.mountains_border_skew);
        }
        plateau_field = 
        r_world.world_parameters.continent_parameters.plateau_amplitude * 
        smoothStep(5.0f * getPlateauWeight(r_world, r_plate_fields.plate_ids, r_plate_fields.plate_types, r_plate_fields.plate_center_distances, r_plate_fields.point_plate_scaled)) * 
        (r_world.world_parameters.continent_parameters.land_amplitude - land_field) * 
        (r_world.world_parameters.continent_parameters.mountains_amplitude - mountains_field);
        valley_field = 0.0f;
        //world.world_parameters.valley_amplitude *
        //std::pow((brownianNoise(point.x, point.y, point.z, world.world_parameters.seed, 1, 0.5f, 2.0f, 0.005) + 1.0f) / 2.0f, world.world_parameters.valley_exponent);
        peak_field = 
        r_world.world_parameters.continent_parameters.peaks_amplitude * 
        std::pow(getPeakWeight(point.x, point.y, point.z, r_world), r_world.world_parameters.continent_parameters.peaks_exponent);

        // Rain Shadow Fields ∈ [0, Amplitude]
        float mountains_peak_distance = getPeakDistance(r_world.world_parameters.continent_parameters.mountains_width, r_world.world_parameters.continent_parameters.mountains_interior_skew, r_world.world_parameters.continent_parameters.mountains_border_skew);
        if (r_plate_fields.any_border_distance <= mountains_peak_distance) {
            shadow_border_field = 
            r_world.world_parameters.continent_parameters.shadow_amplitude * 
            smoothStep((mountains_peak_distance - r_plate_fields.any_border_distance) * (r_plate_fields.any_border_distance / (r_world.world_parameters.continent_parameters.mountains_width * 0.25f)));
        }
        else if (r_plate_fields.any_border_distance >= mountains_peak_distance) {
            shadow_interior_field = 
            r_world.world_parameters.continent_parameters.shadow_amplitude * 
            smoothStep((r_plate_fields.any_border_distance - mountains_peak_distance) * (r_plate_fields.any_border_distance / (r_world.world_parameters.continent_parameters.mountains_width * 0.25f)));
        }

        // Island Special Handling
        float drift_start = 1.0f - 2.0f * r_world.world_parameters.continent_parameters.land_coverage + float(r_world.world_parameters.ocean_height_cubes) / float(r_world.world_parameters.land_height_cubes);
        float drift_length = 2.0f * (r_world.world_parameters.continent_parameters.islands_coverage - r_world.world_parameters.continent_parameters.land_coverage);
        float islands_weight = std::max(0.0f, float(r_world.world_parameters.ocean_height_cubes) / float(r_world.world_parameters.land_height_cubes) - (drift_scalar_field - drift_start) / drift_length);
        islands_field *= islands_weight * (1.0f - plateau_field) * (brownianNoise(point.x, point.y, point.z, r_world.world_parameters.seed, 1, 0.5f, 2.0f, 0.01) + 1.0f) / 2.0f;
    }

    float noise_field = 0.0f;
    if (r_world.world_parameters.use_additional_noise) noise_field = brownianNoise(point.x, point.y, point.z, r_world.world_parameters.seed, 2, 0.5f, 2.0f, 0.03) * r_world.world_parameters.additional_noise_amplitude / r_world.world_parameters.land_height_cubes;

    return ContinentFields{
        .crust_field = crust_field,
        .islands_field = islands_field,
        .land_field = land_field,
        .mountains_field = mountains_field,
        .plateau_field = plateau_field,
        .hotspot_field = hotspot_field,
        .valley_field = valley_field,
        .peak_field = peak_field,
        .noise_field = noise_field,
        .shadow_border_field = shadow_border_field,
        .shadow_interior_field = shadow_interior_field,
        .drift_scalar_field = drift_scalar_field,
        .drift_vector_field = drift_vector_field,
        .plate_id = r_plate_fields.plate_ids[0],
        .plate_type = r_plate_fields.plate_types[0],
        .true_border_distance = r_plate_fields.any_border_distance,
    };
}
