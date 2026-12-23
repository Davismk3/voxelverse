#include "point_erosion.hpp"

namespace {

    BlendedValues getBlendedValues(Vector3I point, Vector3F phase, float cell_scale, float ridge_frequency, World& world) {
        float cx_s = point.x * cell_scale;
        float cy_s = point.y * cell_scale;
        float cz_s = point.z * cell_scale;

        int ix = int(std::floor(cx_s));
        int iy = int(std::floor(cy_s));
        int iz = int(std::floor(cz_s));

        float sum_w = 0.0f;
        float sum_c = 0.0f;
        float sum_s = 0.0f;

        // Iterate Neighbor Cells
        for (int dx = -1; dx <= 1; ++dx) {
            int nix = ix + dx;
            for (int dy = -1; dy <= 1; ++dy) {
                int niy = iy + dy;
                for (int dz = -1; dz <= 1; ++dz) {
                    int niz = iz + dz;

                    float ccx_s = float(nix) + 0.5f + hash11(nix, niy, niz, world.world_parameters.seed + 801) * world.world_parameters.erosion_parameters.cell_shape;
                    float ccy_s = float(niy) + 0.5f + hash11(nix, niy, niz, world.world_parameters.seed + 802) * world.world_parameters.erosion_parameters.cell_shape;
                    float ccz_s = float(niz) + 0.5f + hash11(nix, niy, niz, world.world_parameters.seed + 803) * world.world_parameters.erosion_parameters.cell_shape;

                    float distance_x = cx_s - ccx_s;
                    float distance_y = cy_s - ccy_s;
                    float distance_z = cz_s - ccz_s;
                    float distance_sqrd = distance_x * distance_x + distance_y * distance_y + distance_z * distance_z;

                    float w = std::exp(-3.0f * distance_sqrd) - 0.01f;
                    if (w < 0.0f) w = 0.0f;

                    float rel_x = point.x - (ccx_s / cell_scale);
                    float rel_y = point.y - (ccy_s / cell_scale);
                    float rel_z = point.z - (ccz_s / cell_scale);

                    float u = rel_x * phase.x + rel_y * phase.y + rel_z * phase.z;
                    float phase_scalar = u * ridge_frequency;

                    sum_c += w * std::cos(phase_scalar);
                    sum_s += w * std::sin(phase_scalar);
                    sum_w += w;
                }
            }
        }

        float c = sum_c / (sum_w + 1e-12f);
        float s = sum_s / (sum_w + 1e-12f);

        float magnitude = std::sqrt(c * c + s * s);
        float normalize = 0.5;
        float floor = 1.0f - normalize;

        if (magnitude < floor) magnitude = floor;
        c /= magnitude;
        s /= magnitude;

        return BlendedValues{ .c = c, .s = s };
    }

    float getSlopeMask(float downhill_magnitude, float blend_value) {
        return smoothStep(downhill_magnitude / (downhill_magnitude + blend_value));
    }
}

ErosionFields getErosionFields(Vector3I point, UV uv, SurfaceFields& r_surface_fields, SurfaceFields& r_surface_fields_u, SurfaceFields& r_surface_fields_v, World& r_world) {
    ErosionFields erosion_fields;
    float ridge_amp = r_world.world_parameters.erosion_parameters.ridge_amp;

    // Do Not Change
    float ridge_frequency = 0.5 / r_world.world_parameters.erosion_parameters.ridge_size;
    float cell_scale = 0.075f / r_world.world_parameters.erosion_parameters.ridge_size;

    // Height
    float n = r_surface_fields.height_field;
    float nu = r_surface_fields_u.height_field;
    float nv = r_surface_fields_v.height_field;
    float base = n;

    // Gradient
    Vector3F gradient;
    if (uv == UV::YZ) gradient = {0.0f, n - nu, n - nv};
    else if (uv == UV::XZ) gradient = {n - nu, 0.0f, n - nv};
    else gradient = {n - nu, n - nv, 0.0f};
    float gradient_magnitude = gradient.vectorMagnitude();
    gradient = gradient.vectorNormalized();

    // Gravity
    Vector3I gravity_int = gravityDirection_From_PositionInWorld(point, r_world);
    Vector3F gravity = {float(gravity_int.x), float(gravity_int.y), float(gravity_int.z)};
    gravity = gravity.vectorNormalized();

    // Gully
    float dot1 = dotProduct(gradient, gravity);
    Vector3F gully = gradient - gravity * dot1;

    // Apply Ridges
    Vector3F phase = {0.0f, 0.0f, 0.0f};
    for (int i = 0; i < r_world.world_parameters.erosion_parameters.ridge_layers; ++i) {
        
        // 3D Downhill Direction
        if (uv == UV::YZ) gradient = {0.0f, n - nu, n - nv};
        else if (uv == UV::XZ) gradient = {n - nu, 0.0f, n - nv};
        else gradient = {n - nu, n - nv, 0.0f};

        // 2D Downhill Direction
        float dot2 = dotProduct(gradient, gravity);
        Vector3F downhill = gradient - gravity * dot2;
        float downhill_magnitude = downhill.vectorMagnitude();
        downhill = downhill.vectorNormalized();

        // Phase 
        Vector3F phase = crossProduct(gravity, gully);
        phase = phase.vectorNormalized();

        // Blended Values 
        BlendedValues blended_values = getBlendedValues(point, phase, cell_scale, ridge_frequency, r_world);
        BlendedValues blended_values_u;
        BlendedValues blended_values_v;
        if (uv == UV::YZ) {
            blended_values_u = getBlendedValues({point.x, point.y - 1, point.z}, phase, cell_scale, ridge_frequency, r_world);
            blended_values_v = getBlendedValues({point.x, point.y, point.z - 1}, phase, cell_scale, ridge_frequency, r_world);
        } else if (uv == UV::XZ) {
            blended_values_u = getBlendedValues({point.x - 1, point.y, point.z}, phase, cell_scale, ridge_frequency, r_world);
            blended_values_v = getBlendedValues({point.x, point.y, point.z - 1}, phase, cell_scale, ridge_frequency, r_world);
        } else {
            blended_values_u = getBlendedValues({point.x - 1, point.y, point.z}, phase, cell_scale, ridge_frequency, r_world);
            blended_values_v = getBlendedValues({point.x, point.y - 1, point.z}, phase, cell_scale, ridge_frequency, r_world);
        }

        float slope_mask = smoothStep(downhill_magnitude / (downhill_magnitude + r_world.world_parameters.erosion_parameters.slope_blend));

        float faded_c = slope_mask * blended_values.c;
        float faded_cu = slope_mask * blended_values_u.c;
        float faded_cv = slope_mask * blended_values_v.c;

        n += ridge_amp * faded_c;
        nu += ridge_amp * faded_cu;
        nv += ridge_amp * faded_cv;

        // Gully Follow
        if (blended_values.s < 0.0f) gully = gully - phase * ridge_amp * r_world.world_parameters.erosion_parameters.gully_weight;
        else gully = gully + phase * ridge_amp * r_world.world_parameters.erosion_parameters.gully_weight;

        gully = gully * (1.0f - r_world.world_parameters.erosion_parameters.follow) + downhill * r_world.world_parameters.erosion_parameters.follow;
        gully = gully.vectorNormalized();

        ridge_amp *= r_world.world_parameters.erosion_parameters.ridge_persist;
        ridge_frequency *= r_world.world_parameters.erosion_parameters.ridge_lacun;
    }

    float ridge_field = n - base;
    float mountains_plateau_mask = 1.0f; 
    if (r_world.world_parameters.use_continents) mountains_plateau_mask = (r_surface_fields.continent_fields.mountains_field + r_surface_fields.continent_fields.plateau_field) / 2.0f;

    float inland_mask = smoothStep((base - r_world.world_parameters.continent_parameters.sea_level_fraction) / r_world.world_parameters.erosion_parameters.inland_width);
    if (base > r_world.world_parameters.continent_parameters.sea_level_fraction + r_world.world_parameters.erosion_parameters.inland_width) inland_mask = 1.0f;
    else if (base <= r_world.world_parameters.continent_parameters.sea_level_fraction) inland_mask = 0.0f;

    erosion_fields.erosion_field = ridge_field * mountains_plateau_mask * inland_mask;
    erosion_fields.slope_field = gradient.vectorMagnitude();
    return erosion_fields;
}
