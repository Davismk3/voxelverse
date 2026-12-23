#include "plate_crater.hpp"

namespace {

    bool nearBorder_CraterMask(std::vector<PlatePolygonData>& plate_polygons_data, PlateGridPointData& source_grid_point_data, World& world, float border_mask) {
        if (source_grid_point_data.true_border_distance / world.world_parameters.plate_parameters.plate_scale < border_mask) return true;
        return false;
    }

}

std::vector<PlateCraterData> buildPlateCraters(std::vector<PlateGridPointData>& r_plate_grid_point_data_vector, std::vector<PlatePolygonData>& r_plate_polygons_data, World& r_world) {
    std::vector<PlateCraterData> plate_craters_data = {};
    float min_source_height = r_world.world_parameters.river_parameters.river_source_minimum_height;

    int crater_count = 0;
    std::vector<Point> crater_points = {};

    // Shuffle Grid Points For Random River Placement
    std::mt19937 g(r_world.world_parameters.seed);
    std::shuffle(r_plate_grid_point_data_vector.begin(), r_plate_grid_point_data_vector.end(), g);

    // Iterate Over Grid Points For Source Determination
    for (int i = 0; i < r_plate_grid_point_data_vector.size(); ++i) {
        if (crater_count > r_world.world_parameters.crater_parameters.crater_count) break;
        PlateGridPointData crater_grid_point_data = r_plate_grid_point_data_vector[i];
        
        // If Source Node, Make River
        if (
            crater_grid_point_data.height_field * r_world.world_parameters.land_height_cubes > r_world.world_parameters.ocean_height_cubes - 20
        ) {
            
            // Crater Is Being Created
            crater_count++;
            crater_points.push_back(crater_grid_point_data.grid_point);

            // Initialize
            PlateCraterType crater_type = PlateCraterType::Default;

            CratersParameters params = r_world.world_parameters.crater_parameters;
            float hash = (hash11(crater_grid_point_data.grid_point.x, crater_grid_point_data.grid_point.y, crater_grid_point_data.grid_point.z, r_world.world_parameters.seed) + 1.0f) / 2.0f;
            hash *= hash * hash;
            float radius;
            float depth;
            float ridge;
            if (r_world.world_parameters.crater_parameters.skew_to_smaller) {
                radius = params.max_radius * (hash * hash) + (params.min_radius) * (1.0f - hash * hash);
                depth = params.max_depth * (hash * hash) + (params.min_depth) * (1.0f - hash * hash);
                ridge = params.max_ridge * (hash * hash) + (params.min_ridge) * (1.0f - hash * hash);
            } else {
                radius = params.max_radius * (hash) + (params.min_radius) * (1.0f - hash);
                depth = params.max_depth * (hash) + (params.min_depth) * (1.0f - hash);
                ridge = params.max_ridge * (hash) + (params.min_ridge) * (1.0f - hash);
            }

            // SOURCE MASK 2: Source Is Near Border Early Exit
            if (nearBorder_CraterMask(r_plate_polygons_data, crater_grid_point_data, r_world, radius * 1.5f)) continue;

            plate_craters_data.push_back({
                .crater_point = crater_grid_point_data.grid_point,
                .crater_type = crater_type,
                .radius = radius,
                .depth = depth,
                .rim_height=ridge,
            });

        } else {
            continue;
        }
    }

    // Return Final Cache
    return plate_craters_data;
}
