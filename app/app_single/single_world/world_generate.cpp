#include "world_generate.hpp"

namespace {

    void setSurfaceFields_PreErosion(Vector3I point, SurfaceFields& r_surface_fields, World& r_world) {

        // Require Plates
        if (r_world.world_parameters.use_continents || r_world.world_parameters.use_rivers || r_world.world_parameters.use_craters) {
            r_surface_fields.plate_fields = getPlateFields(point, r_world);
            // set plate hash here
        }
        
        // Terrain Fields
        if (r_world.world_parameters.use_continents) {
            r_surface_fields.continent_fields = getContinentFields(point, r_surface_fields.plate_fields, r_world);
        } else {
            r_surface_fields.basic_fields = getBasicFields(point, r_world);
        } r_surface_fields.height_field = getHeightField_Raw(r_surface_fields.continent_fields, r_surface_fields.basic_fields, r_world);

        // Crater Field
        if (r_world.world_parameters.use_craters) {
            r_surface_fields.crater_fields = getCraterFields(point, r_world, r_surface_fields.plate_fields);
        }

        // River Field
        if (r_world.world_parameters.use_rivers) {
            r_surface_fields.river_fields = getRiverFields(point, r_world, r_surface_fields.plate_fields);
        }
    }

    ErosionFields erosionHelper(Vector3I point, World& r_world, SurfaceFields& r_surface_fields) {
        SurfaceFields surface_fields_u;
        SurfaceFields surface_fields_v;

        int ax = std::abs(point.x);
        int ay = std::abs(point.y);
        int az = std::abs(point.z);

        UV uv = UV::XY;

        if (ax >= ay && ax >= az) {
            uv = UV::YZ;
            setSurfaceFields_PreErosion({point.x, point.y-1, point.z}, surface_fields_u, r_world);
            setSurfaceFields_PreErosion({point.x, point.y, point.z-1}, surface_fields_v, r_world);
        } else if (ay >= ax && ay >= az) {
            uv = UV::XZ;
            setSurfaceFields_PreErosion({point.x-1, point.y, point.z}, surface_fields_u, r_world);
            setSurfaceFields_PreErosion({point.x, point.y, point.z-1}, surface_fields_v, r_world);
        } else {
            setSurfaceFields_PreErosion({point.x-1, point.y, point.z}, surface_fields_u, r_world);
            setSurfaceFields_PreErosion({point.x, point.y-1, point.z}, surface_fields_v, r_world);
        }

        // these two lines recommended by Claude Code:
        surface_fields_u.height_field = getHeightField_NoErosion(surface_fields_u.height_field, surface_fields_u.continent_fields, surface_fields_u.basic_fields, surface_fields_u.river_fields, surface_fields_u.crater_fields, r_world);
        surface_fields_v.height_field = getHeightField_NoErosion(surface_fields_v.height_field, surface_fields_v.continent_fields, surface_fields_v.basic_fields, surface_fields_v.river_fields, surface_fields_v.crater_fields, r_world);
    
        return getErosionFields(point, uv, r_surface_fields, surface_fields_u, surface_fields_v, r_world);
    }
}

SurfaceFields generateSurface_Grid(Vector3I point, World& r_world) {
    SurfaceFields surface_fields;

    surface_fields.plate_fields = getPlateFields(point, r_world);
    if (r_world.world_parameters.use_continents) surface_fields.continent_fields = getContinentFields(point, surface_fields.plate_fields, r_world);
    else surface_fields.basic_fields = getBasicFields(point, r_world);
    surface_fields.height_field = getHeightField_Grid(surface_fields.continent_fields, surface_fields.basic_fields, r_world);
    surface_fields.climate_fields = getClimateFields(point, r_world, surface_fields.height_field, surface_fields.continent_fields, surface_fields.random_fields.noise_1);

    return surface_fields;
}

void generateSurface_LOD_LowQuality(Vector3I point, SurfaceFields& r_surface_fields, World& r_world) {

    // Plate, Continent, Basic, River, Crater, and Raw Height Fields
    setSurfaceFields_PreErosion(point, r_surface_fields, r_world);

    // Final Height
    r_surface_fields.height_field = getHeightField_NoErosion(r_surface_fields.height_field, r_surface_fields.continent_fields, r_surface_fields.basic_fields, r_surface_fields.river_fields, r_surface_fields.crater_fields, r_world);

    // Final Height (Dimensionalized)
    r_surface_fields.height_field *= r_world.world_parameters.land_height_cubes;

    // Random Fields
    r_surface_fields.random_fields = getRandomFields(point, r_world);

    // Climate Fields
    r_surface_fields.climate_fields= getClimateFields(point, r_world, r_surface_fields.height_field, r_surface_fields.continent_fields, r_surface_fields.random_fields.noise_1);

    // Material Fields
    r_surface_fields.material_fields = getMaterialFields(point, r_world, r_surface_fields.random_fields);

}

void generateSurface_A(Vector3I point, SurfaceFields& r_surface_fields, World& r_world) {

    // Plate, Continent, Basic, River, Crater, and Raw Height Fields
    setSurfaceFields_PreErosion(point, r_surface_fields, r_world);

    // Final Height (Erosion vs. No Erosion)
    r_surface_fields.height_field = getHeightField_NoErosion(r_surface_fields.height_field, r_surface_fields.continent_fields, r_surface_fields.basic_fields, r_surface_fields.river_fields, r_surface_fields.crater_fields, r_world);
    if (r_world.world_parameters.use_erosion) {
        r_surface_fields.erosion_fields = erosionHelper(point, r_world, r_surface_fields);
        r_surface_fields.height_field = getHeightField_Erosion(r_surface_fields.height_field, r_surface_fields.river_fields, r_surface_fields.crater_fields, r_surface_fields.erosion_fields.erosion_field, r_world);
    }

    // Final Height (Dimensionalized)
    r_surface_fields.height_field *= r_world.world_parameters.land_height_cubes;
}

void generateSurface_B(Vector3I point, World& r_world, SurfaceFields& r_surface_fields, bool point_sampled_already) {

    if (!point_sampled_already) {

        // Crater Field
        if (r_world.world_parameters.use_craters) {
            r_surface_fields.crater_fields = getCraterFields(point, r_world, r_surface_fields.plate_fields, false);
        }

        // River Field
        if (r_world.world_parameters.use_rivers) {
            r_surface_fields.river_fields = getRiverFields(point, r_world, r_surface_fields.plate_fields, true);  // height can stay interpolated, while river distance should be per-cube
        }
    }

    // Random Fields
    r_surface_fields.random_fields = getRandomFields(point, r_world);

    // Climate Fields
    r_surface_fields.climate_fields= getClimateFields(point, r_world, r_surface_fields.height_field, r_surface_fields.continent_fields, r_surface_fields.random_fields.noise_1);

    // Material Fields
    r_surface_fields.material_fields = getMaterialFields(point, r_world, r_surface_fields.random_fields);

}

void generateSurface(Vector3I point, SurfaceFields& r_surface_fields, World& r_world) {
    generateSurface_A(point, r_surface_fields, r_world);
    generateSurface_B(point, r_world, r_surface_fields, true);
}
