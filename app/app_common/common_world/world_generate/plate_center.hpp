#pragma once

#include "../world.hpp"

#include "../../../../engine/engine_utility/vector.hpp"
#include "../../../../engine/engine_utility/random.hpp"

Vector3F PlateId_To_PlateCenter(int plate_id, World& r_world);
std::vector<Vector3F> getWorldPlateCentersList(World& r_world);
