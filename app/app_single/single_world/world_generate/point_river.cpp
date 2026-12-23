#include "point_river.hpp"

#include "plate_river.hpp"

namespace {

    // Nearest Segment & Distance Field
    void setRiverDistance(Vector3I point, World& r_world, std::vector<PlateRiverSegmentData>& r_plate_river_data, float& r_distance, PlateRiverSegmentData*& p_nearest_river) {  // reference to the pointer is needed; bug found by Claude Code
        for (int i = 0; i < r_plate_river_data.size(); ++i) {
            PlateRiverSegmentData& river = r_plate_river_data[i];

            double distance_to_segment = river.river_segment.segmentDistanceToPoint(Point{point});   // sampled point dist to segment
            double feature_distance = distance_to_segment;

            if (river.downstream_point_type == PlateRiverType::Lake) {
                double lake_distance = river.river_segment.point_2.pointDistanceToPoint(Point{point});  // sampled point dist to downstream point
                lake_distance = std::max(0.0, lake_distance - double(r_world.world_parameters.river_parameters.river_lake_radius));
                feature_distance = std::min(feature_distance, lake_distance);
            }

            if (feature_distance < double(r_distance)) {
                r_distance = float(feature_distance);
                p_nearest_river = &river;
            }
        }
    }

    // Height
    void setRiverHeight(Vector3I point, World& r_world, PlateRiverSegmentData* p_nearest_river, float& r_height) {
        Point nearest_segment_point = p_nearest_river->river_segment.nearestPointOnThisSegment({point});
        double dist_along_length = p_nearest_river->river_segment.point_1.pointDistanceToPoint(nearest_segment_point);
        double segment_length = p_nearest_river->river_segment.segmentLength();
        float height_1 = p_nearest_river->upstream_point_height;
        float height_2 = p_nearest_river->downstream_point_height;
        // -
        double interpolation_length = segment_length;
        if (p_nearest_river->downstream_point_type == PlateRiverType::Lake) interpolation_length -= r_world.world_parameters.river_parameters.river_lake_radius;
        float x = interpolation_length <= 0.0 ? 1.0f : std::clamp(float(dist_along_length / interpolation_length), 0.0f, 1.0f);
        // -
        r_height = (1 - x) * height_1 + x * height_2;
    }
}

RiverFields getRiverFields(Vector3I point, World& r_world, PlateFields& r_plate_fields, bool get_height_too) {
    RiverFields river_fields;

    // Build/Pull River Data
    auto [it, inserted] = r_world.world_state.PlateId_To_RiverCache_Map.try_emplace(r_plate_fields.plate_ids[0]);
    if (inserted) {
        // not in the cache, so generate river network
        Polyhedron plate_polyhedron = buildPlatePolyhedron(r_plate_fields.plate_ids[0], r_world.world_state.plate_centers_list, r_world);
        std::vector<PlatePolygonData> plate_polygons_data = buildPlatePolygons(plate_polyhedron, r_world);
        std::vector<PlateGridPointData> plate_grid_data = buildPlateGrid(plate_polygons_data, r_world);
        it->second = buildPlateRivers(plate_grid_data, plate_polygons_data, r_world);
    } std::vector<PlateRiverSegmentData>& r_plate_river_data = it->second;

    // A plate can have no valid river segments. Leave its base terrain unchanged.
    if (r_plate_river_data.empty()) return river_fields;

    PlateRiverSegmentData* p_nearest_river = nullptr;

    setRiverDistance(point, r_world, r_plate_river_data, river_fields.river_distance_field, p_nearest_river);
    if (p_nearest_river == nullptr) return river_fields;  // needs to be here to avoid a crash. found by Claude Code
    if (get_height_too) setRiverHeight(point, r_world, p_nearest_river, river_fields.river_height_field);

    return river_fields;
}
