#include "plate_river.hpp"

namespace {

    PlateGridPointData_And_Validity getNearestDownStreamPoint(std::vector<PlateRiverSegmentData>& r_plate_river_segments_data, std::vector<PlateGridPointData>& r_plate_grid_point_data_vector, PlateGridPointData& r_upstream_grid_point_data, World& r_world) {
        double step_size = double(r_world.world_parameters.river_parameters.river_step_size);

        PlateGridPointData downstream_grid_point_data;
        bool downstream_point_exists = false;
        float lowest_height = r_upstream_grid_point_data.height_field;

        bool found_river_flag = false;

        for (int i = 0; i < r_plate_grid_point_data_vector.size(); ++i) {
            PlateGridPointData nearby_grid_point_data = r_plate_grid_point_data_vector[i];
            double distance = nearby_grid_point_data.grid_point.pointDistanceToPoint(r_upstream_grid_point_data.grid_point);
            if (distance < step_size && distance > 1.0 && nearby_grid_point_data.height_field < r_upstream_grid_point_data.height_field) {  // within range, not itself, and lowest seen so far
                
                for (int j = 0; j < r_plate_river_segments_data.size(); ++j) {
                    if (r_plate_river_segments_data[j].river_segment.point_1.pointDistanceToPoint(nearby_grid_point_data.grid_point) < 1.0) {
                        // the nearby point is a previous river
                        found_river_flag = true;
                        break;
                    }
                }
                if (found_river_flag) {
                    downstream_grid_point_data = nearby_grid_point_data;
                    downstream_point_exists = true;
                    lowest_height = nearby_grid_point_data.height_field;
                    break;
                }

                if (nearby_grid_point_data.height_field < lowest_height) {
                    downstream_grid_point_data = nearby_grid_point_data;
                    downstream_point_exists = true;
                    lowest_height = nearby_grid_point_data.height_field;
                    if (found_river_flag) break;
                }
            }
        }

        return PlateGridPointData_And_Validity{
            .plate_grid_point_data = downstream_grid_point_data,
            .downstream_point_exists = downstream_point_exists,
            .reached_another_river = found_river_flag,
        };
    }

    bool nearbyRiver_SourceMask(std::vector<Point>& source_points, PlateGridPointData& source_grid_point_data, std::vector<PlateRiverSegmentData>& plate_river_segments_data, World& world) {
        for (int i = 0; i < plate_river_segments_data.size(); ++i) {
            if (plate_river_segments_data[i].river_segment.segmentDistanceToPoint(source_grid_point_data.grid_point) < double(world.world_parameters.river_parameters.river_source_proximity)) {
                return true;
            }
        } 
        return false;
    }

    bool nearBorder_CraterMask(std::vector<PlatePolygonData>& plate_polygons_data, PlateGridPointData& source_grid_point_data, World& world) {
        if (source_grid_point_data.true_border_distance / world.world_parameters.plate_parameters.plate_scale < world.world_parameters.river_parameters.river_border_distance) return true;
        return false;
    }

    bool seaLevel_SegmentMask(PlateGridPointData& upstream_grid_point_data, World& world) {
        if (upstream_grid_point_data.height_field * world.world_parameters.land_height_cubes < float(world.world_parameters.ocean_height_cubes - 30)) {
            return true;
        } else {
            return false;
        }
    }

    bool nearBorder_SegmentMask(std::vector<PlatePolygonData>& plate_polygons_data, PlateGridPointData& downstream_grid_point_data, World& world) {
        if (downstream_grid_point_data.true_border_distance / world.world_parameters.plate_parameters.plate_scale < world.world_parameters.river_parameters.river_border_distance) return true;
        return false;
    }

    bool foundRiver_SegmentMask(std::vector<PlateRiverSegmentData>& plate_river_segments_data, PlateGridPointData& upstream_grid_point_data) {
        bool flag = false;
        for (int l = 0; l < plate_river_segments_data.size(); ++l) {
            if (plate_river_segments_data[l].river_segment.point_1.pointDistanceToPoint(upstream_grid_point_data.grid_point) < 1.0) {
                flag = true;
                break;
            }
        }
        return flag;
    }
}

std::vector<PlateRiverSegmentData> buildPlateRivers(std::vector<PlateGridPointData>& r_plate_grid_point_data_vector, std::vector<PlatePolygonData>& r_plate_polygons_data, World& r_world) {
    std::vector<PlateRiverSegmentData> plate_river_segments_data = {};
    float min_source_height = r_world.world_parameters.river_parameters.river_source_minimum_height;

    int river_count = 0;
    std::vector<Point> source_points = {};

    // Shuffle Grid Points For Random River Placement
    std::mt19937 g(r_world.world_parameters.seed);
    std::shuffle(r_plate_grid_point_data_vector.begin(), r_plate_grid_point_data_vector.end(), g);

    // Iterate Over Grid Points For Source Determination
    for (int i = 0; i < r_plate_grid_point_data_vector.size(); ++i) {
        if (river_count > r_world.world_parameters.river_parameters.river_count) break;
        PlateGridPointData source_grid_point_data = r_plate_grid_point_data_vector[i];
        
        // If Source Node, Make River
        // can also check climate if desired later, perhaps for determining glaciers, or river type in general
        if (
            source_grid_point_data.height_field * r_world.world_parameters.land_height_cubes > min_source_height
        ) {
            if (r_world.world_parameters.river_parameters.require_wet_climate) {
                if (source_grid_point_data.climate_field == Climate::HotAridDesert || source_grid_point_data.climate_field == Climate::ColdAridDesert) {
                    continue;
                }
            }

            // SOURCE MASK 1: Source Is Near Another River Early Exit
            if (nearbyRiver_SourceMask(source_points, source_grid_point_data, plate_river_segments_data, r_world)) continue;

            // SOURCE MASK 2: Source Is Near Border Early Exit
            if (nearBorder_CraterMask(r_plate_polygons_data, source_grid_point_data, r_world)) continue;
            
            // River Is Being Created
            river_count++;
            source_points.push_back(source_grid_point_data.grid_point);

            // Initialize
            PlateRiverType upstream_point_type = PlateRiverType::Source;
            PlateRiverType downstream_point_type = PlateRiverType::Default;
            // -
            PlateGridPointData upstream_grid_point_data = source_grid_point_data;
            PlateGridPointData downstream_grid_point_data;

            // Iterate River Points
            for (int i = 0; i < r_world.world_parameters.river_parameters.river_max_steps; i++) {
                PlateGridPointData_And_Validity var = getNearestDownStreamPoint(plate_river_segments_data, r_plate_grid_point_data_vector, upstream_grid_point_data, r_world);
                downstream_grid_point_data = var.plate_grid_point_data;
                bool downstream_point_exists = var.downstream_point_exists;
                bool reached_another_river = var.reached_another_river;

                // SEGMENT MASK 1: At Sea Level Early Exit
                if (seaLevel_SegmentMask(upstream_grid_point_data, r_world)) {  // The current upsteam point is the downstream point of the previous segment
                    if (!plate_river_segments_data.empty()) plate_river_segments_data.back().downstream_point_type = PlateRiverType::Sea;
                    break;
                }

                // SEGMENT MASK 3: Found Another River Early Exit
                if (reached_another_river) {
                    Segment segment = Segment(
                        upstream_grid_point_data.grid_point,
                        downstream_grid_point_data.grid_point
                    );
                    plate_river_segments_data.push_back({
                        .river_segment = segment,
                        .upstream_point_type = upstream_point_type,
                        .downstream_point_type = downstream_point_type,
                        .upstream_point_height = upstream_grid_point_data.height_field,
                        .downstream_point_height = downstream_grid_point_data.height_field,
                    });
                    break;
                }

                // SEGMENT MASK 3: Local Minimum Early Exit OR Max River Step
                if (!downstream_point_exists || i == r_world.world_parameters.river_parameters.river_max_steps - 1) {
                    if (!plate_river_segments_data.empty()) plate_river_segments_data.back().downstream_point_type = PlateRiverType::Lake;
                    break;
                }

                // SEGMENT MASK 4: Near Border Early Exit
                if (nearBorder_SegmentMask(r_plate_polygons_data, downstream_grid_point_data, r_world)) {
                    if (!plate_river_segments_data.empty()) plate_river_segments_data.back().downstream_point_type = PlateRiverType::Lake;
                    break;
                }

                // SEGMENT MASK 5: Found Another River Early Exit (for now, will increase size later)
                /*if (foundRiver_SegmentMask(plate_river_segments_data, upstream_grid_point_data)) {  // upsteam point can/should touch another river, but no downstream point will be added
                    break;
                }*/

                // Build Segment (upsteam = point_1, downstream = point_2)
                Segment segment = Segment(upstream_grid_point_data.grid_point, downstream_grid_point_data.grid_point);

                // Append Valid Segment, And Continue Growing Network
                PlateRiverSegmentData river_segment_data = {
                    .river_segment = segment,
                    .upstream_point_type = upstream_point_type,
                    .downstream_point_type = downstream_point_type,
                    .upstream_point_height = upstream_grid_point_data.height_field,
                    .downstream_point_height = downstream_grid_point_data.height_field,
                };
                plate_river_segments_data.push_back(river_segment_data);

                // Define New Upstream Grid Point Data
                upstream_grid_point_data = downstream_grid_point_data;
                upstream_point_type = downstream_point_type;
            }
        } else {
            continue; 
        }
    }
 
    // Return Final Cache
    return plate_river_segments_data;
}
