#include "plate_grid.hpp"

std::vector<PlateGridPointData> buildPlateGrid(std::vector<PlatePolygonData>& r_plate_polygons_data, World& r_world) {
    std::vector<PlateGridPointData> plate_grid_value_vector = {};

    for (PlatePolygonData plate_polygon_data : r_plate_polygons_data) {
        for (int u = 0; u < r_world.world_parameters.plate_parameters.plate_grid_resolution; ++u) {
            for (int v = 0; v < r_world.world_parameters.plate_parameters.plate_grid_resolution; ++v) {
                int resolution = r_world.world_parameters.plate_parameters.plate_grid_resolution;
                int radius = r_world.world_parameters.mantle_radius_cubes;

                auto gridCoordinate = [resolution, radius](int index) {
                    return static_cast<int>(std::lround(
                        -radius + (2.0 * radius * index) / (resolution - 1)
                    ));
                };

                int a = gridCoordinate(u);
                int b = gridCoordinate(v);

                Vector3I grid_point;

                switch (plate_polygon_data.plate_world_face) {
                    case AxisDirection::xPos: grid_point = {radius, a, b}; break;
                    case AxisDirection::xNeg: grid_point = {-radius, a, b}; break;
                    case AxisDirection::yPos: grid_point = {a, radius, b}; break;
                    case AxisDirection::yNeg: grid_point = {a, -radius, b}; break;
                    case AxisDirection::zPos: grid_point = {a, b, radius}; break;
                    case AxisDirection::zNeg: grid_point = {a, b, -radius}; break;
                    default: continue;
                }

                // Point Inside Plate, Evaluate Grid Point Low-Res Fields
                if (plate_polygon_data.plate_polygon.polygonEnclosesPoint(Point(grid_point))) {
                    PlateFields plate_grids = getPlateFields(grid_point, r_world);
                    ContinentFields continent_grids;
                    BasicFields basic_grids;
                    ClimateFields climate_grids;

                    if (r_world.world_parameters.use_continents) continent_grids = getContinentFields(grid_point, plate_grids, r_world);
                    else basic_grids = getBasicFields(grid_point, r_world);
                    float height_grid = getHeightField_Grid(continent_grids, basic_grids, r_world);
                    climate_grids = getClimateFields(grid_point, r_world, height_grid, continent_grids, 0.0f);

                    PlateGridPointData plate_grid_value = {
                        .grid_point = grid_point,
                        .world_face = plate_polygon_data.plate_world_face,
                        .height_field = height_grid,
                        .climate_field = climate_grids.climate_field,
                        .true_border_distance = plate_grids.any_border_distance,
                    };
                    plate_grid_value_vector.push_back(plate_grid_value);
                }
            }
        }
    }
    return plate_grid_value_vector;
}
