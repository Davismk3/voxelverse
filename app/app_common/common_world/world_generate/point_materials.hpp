#pragma once

#include "../world.hpp"

#include "../../../../engine/engine_utility/random.hpp"

#include "point_random.hpp"

enum class Grass {
    Dead,
    Dull,
    Lush,
    NONE,
};

struct MaterialFields {
    Grass grass = Grass::NONE;

    CubeId topsoil = CubeId::StoneyDust;
    CubeId subsoil = CubeId::CarbonDust;
    CubeId ocean_soil = CubeId::CoarseSand;

    CubeId intermediate = CubeId::StoneyAsteroid;

    CubeId bedrock_top = CubeId::Basalt;
    CubeId bedrock_middle = CubeId::Basalt;
    CubeId bedrock_bottom = CubeId::Basalt;

    CubeId rocky_slope = CubeId::Slate;
    CubeId rocky_slope_complement = CubeId::Shale;
};

/*
struct MaterialFields {
    Grass grass = Grass::NONE;
    CubeId topsoil = CubeId::StoneyDust;
    CubeId subsoil = CubeId::CarbonDust;
    CubeId intermediate = CubeId::StoneyAsteroid;

    CubeId bedrock_top = CubeId::Basalt;
    CubeId bedrock_middle = CubeId::Basalt;
    CubeId bedrock_bottom = CubeId::Basalt;
    
    CubeId beach_soil = CubeId::CoarseSand;
};*/

MaterialFields getMaterialFields(Point point, World& r_world, RandomFields& r_random_fields);
