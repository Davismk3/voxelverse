#pragma once

#include "../world.hpp"

#include "plate_center.hpp"

#include "../../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../../engine/engine_utility/vector.hpp"
#include "../../../../engine/engine_utility/random.hpp"

enum class PlateType {
    Type1,
    Type2
};

struct PlateFields {
    std::array<int, 127> plate_ids;
    std::array<PlateType, 127> plate_types;
    std::array<float, 127> plate_center_distances;
    float any_border_distance = 1e18;
    float type1_border_distance = 1e18;
    float type2_border_distance = 1e18;
    Vector3F point_plate_relative;
    Vector3F point_plate_unwarped;
    Vector3F point_plate_scaled;
    Vector3F owner_plate_center;
};

PlateFields getPlateFields(Vector3I point, World& r_world);
