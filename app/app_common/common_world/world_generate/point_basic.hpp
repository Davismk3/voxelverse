#pragma once

#include "../world.hpp"

#include "../../../../engine/engine_utility/vector.hpp"
#include "../../../../engine/engine_utility/random.hpp"

struct BasicFields {
    float height_field = 0.0f;
};

BasicFields getBasicFields(Vector3I point, World& r_world);
