#pragma once

#include "world.hpp"

#include "world_generate/point_continent.hpp"
#include "world_generate/point_basic.hpp"
#include "world_generate/point_height.hpp"
#include "world_generate/point_erosion.hpp"
#include "world_generate/point_river.hpp"
#include "world_generate/point_crater.hpp"
#include "world_generate/point_climate.hpp"

#include "world_generate/point_materials.hpp"

struct UndergroundFields {
    float cave_field = 0.0f;
};

// Terrestrial
SurfaceFields generateSurface_Grid(Vector3I point, World& r_world);
void generateSurface_LOD_LowQuality(Vector3I point, SurfaceFields& r_surface_fields, World& r_world);
void generateSurface_A(Vector3I point, SurfaceFields& r_surface_fields, World& r_world);
void generateSurface_B(Vector3I point, World& r_world, SurfaceFields& r_surface_fields, bool point_sampled_already);
void generateSurface(Vector3I point, SurfaceFields& r_surface_fields, World& r_world);

// Underground 
// ...

// Cloud Layers 