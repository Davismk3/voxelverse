#include "point_crater.hpp"

#include "plate_crater.hpp"

namespace {

    // Nearest Segment & Distance Field
    void setCraterDistance(Vector3I point, World& r_world, std::vector<PlateCraterData>& r_plate_crater_data, float& r_distance, PlateCraterData*& p_nearest_crater) {  // reference to the pointer is needed; bug found by Claude Code
        for (int i = 0; i < r_plate_crater_data.size(); ++i) {
            PlateCraterData& r_crater = r_plate_crater_data[i];

            double distance_to_crater = r_crater.crater_point.pointDistanceToPoint(Point{point});   // sampled point dist to segment

            if (distance_to_crater < double(r_distance)) {
                r_distance = float(distance_to_crater);
                p_nearest_crater = &r_crater;
            }
        }
    }

    // Height
    void setCraterHeight(Vector3I point, CraterFields& r_crater_fields, PlateCraterData*& p_nearest_crater, std::vector<PlateCraterData>& r_plate_crater_data) {

        for (int i = 0; i < r_plate_crater_data.size(); ++i) {
            PlateCraterData& r_crater = r_plate_crater_data[i];
            double x = r_crater.crater_point.pointDistanceToPoint(Point{point});
            double depth = r_crater.depth;
            double height = r_crater.rim_height;
            double radius = r_crater.radius;

            // Interior
            if (x < r_crater.radius) {
                r_crater_fields.crater_height_field = r_crater_fields.crater_height_field - depth + (depth + height) * (x / radius) * (x / radius);
            } 

            // Exterior
            else {
                r_crater_fields.crater_height_field = r_crater_fields.crater_height_field + height * std::pow(x / radius, -3);
            }
        }
    }
}

CraterFields getCraterFields(Vector3I point, World& r_world, PlateFields& r_plate_fields, bool get_height_too) {
    CraterFields crater_fields;

    // Build/Pull River Data
    auto [it, inserted] = r_world.world_state.PlateId_To_CraterCache_Map.try_emplace(r_plate_fields.plate_ids[0]);
    if (inserted) {
        // not in the cache, so generate river network
        Polyhedron plate_polyhedron = buildPlatePolyhedron(r_plate_fields.plate_ids[0], r_world.world_state.plate_centers_list, r_world);
        std::vector<PlatePolygonData> plate_polygons_data = buildPlatePolygons(plate_polyhedron, r_world);
        std::vector<PlateGridPointData> plate_grid_data = buildPlateGrid(plate_polygons_data, r_world);
        it->second = buildPlateCraters(plate_grid_data, plate_polygons_data, r_world);
    } std::vector<PlateCraterData>& r_plate_crater_data = it->second;

    // A plate can have no valid river segments. Leave its base terrain unchanged.
    if (r_plate_crater_data.empty()) return crater_fields;

    PlateCraterData* p_nearest_crater = nullptr;

    setCraterDistance(point, r_world, r_plate_crater_data, crater_fields.crater_distance_field, p_nearest_crater);
    if (get_height_too) setCraterHeight(point, crater_fields, p_nearest_crater, r_plate_crater_data);

    return crater_fields;
}
