#pragma once

#include "world_parameters.hpp"
#include "world_state.hpp"

#include "../../../engine/engine_utility/data.hpp"
#include "../../../engine/engine_utility/math.hpp"
#include "../../../engine/engine_render/texture.hpp"

struct WorldMeshes {
    Mesh world_lod_mesh;
    Mesh atmosphere_lod_mesh;
    Mesh rings_lod_mesh;
    Mesh day_night_terminal_mesh;
};

class World {
public:
    std::string name = "None";  // this is used to name the world LOD png file, so it must be unique
    WorldParameters world_parameters;  // These values are constant for a given world.
    WorldState world_state;  // These values are dynamic for a given world.
    WorldMeshes world_meshes;
    Texture world_texture;
};
