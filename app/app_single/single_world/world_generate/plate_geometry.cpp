#include "plate_geometry.hpp"

Polyhedron buildPlatePolyhedron(int plate_id, std::vector<Vector3F>& r_world_plate_centers, World& r_world) {
    Vector3F plate_center = r_world_plate_centers[plate_id];

    // Dimensionalize 
    plate_center = plate_center / r_world.world_parameters.plate_parameters.plate_scale;

    Polyhedron plate_polyhedron = Polyhedron(Point(plate_center), r_world.world_parameters.mantle_radius_cubes * 4.0f);

    for (int neighbor_plate_id = 0; neighbor_plate_id < r_world_plate_centers.size(); ++neighbor_plate_id) {
        if (neighbor_plate_id == plate_id) continue;
        Vector3F neighbor_plate_center = r_world_plate_centers[neighbor_plate_id];

        Point plate_point = Point(plate_center);
        Point neighbor_plate_point = Point(neighbor_plate_center / r_world.world_parameters.plate_parameters.plate_scale);

        Point midpoint = Segment(plate_point, neighbor_plate_point).segmetMidpoint();
        Vector3D normal = neighbor_plate_point.pointVectorToPoint(plate_point).vectorNormalized();

        Plane clipping_plane = Plane(midpoint, normal);
        plate_polyhedron = plate_polyhedron.polyhedronClip(clipping_plane);
    }

    return plate_polyhedron;
}

std::vector<PlatePolygonData> buildPlatePolygons(Polyhedron& r_plate_polyhedron, World& r_world) {
    // we want to convert the polyhedron to polygons. at most, there will be six, although the likely max is three
    // use polyhedronCrossSection() six times to find the cross section of a given planet face. 
    // then, for each of those cross sections, since they could have infinite/off-world bounds, 
    // clip each one by the four adjacent faces so that it ends up being finite at the planet edges.
    // double check this logic is sound...

    std::vector<PlatePolygonData> plate_polygons_data = {};

    for (int i = 0; i < 6; ++i) {
        Polyhedron plate_polyhedron_copy = r_plate_polyhedron;  // not sure if this is needed
        Vector3I offset = NEIGHBORS_FACE[i];
        AxisDirection plate_polygon_world_face = WORLD_FACES[i];
        Plane cross_plane = Plane(Point(offset * r_world.world_parameters.mantle_radius_cubes), Vector3D{double(offset.x), double(offset.y), double(offset.z)});

        // Get Face Cross Section Polygon
        Polygon possible_polygon = plate_polyhedron_copy.polyhedronCrossSection(cross_plane);
        if (!possible_polygon.polygonIsValid()) continue;

        // Clip Adjacent Off-World Regions Of That Polygon
        for (Vector3I adjcent_offset : NEIGHBORS_FACE) {
            if (adjcent_offset == offset || adjcent_offset == offset * -1) continue;  // is not adjacent
            Plane clipping_plane = Plane(Point(adjcent_offset * r_world.world_parameters.mantle_radius_cubes), Vector3D{double(-adjcent_offset.x), double(-adjcent_offset.y), double(-adjcent_offset.z)});  // negative normal since retained region must be inward
            possible_polygon = possible_polygon.polygonClip(clipping_plane);
            if (!possible_polygon.polygonIsValid()) continue;
        }

        // Append This Polygon
        PlatePolygonData plate_polygon_data = { .plate_polygon = possible_polygon, .plate_world_face = plate_polygon_world_face, };
        plate_polygons_data.push_back(plate_polygon_data);
    }

    return plate_polygons_data;
}
