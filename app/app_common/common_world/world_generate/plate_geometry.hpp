#pragma once

#include "plate_center.hpp"

#include "../../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../../engine/engine_utility/geometry.hpp"

struct PlatePolygonData {
    Polygon plate_polygon;
    AxisDirection plate_world_face;
};

Polyhedron buildPlatePolyhedron(int plate_id, std::vector<Vector3F>& r_world_plate_centers, World& r_world);
std::vector<PlatePolygonData> buildPlatePolygons(Polyhedron& r_plate_polyhedron, World& r_world); 
