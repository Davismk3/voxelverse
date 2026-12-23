#include "point_height.hpp"

float getHeightField_Raw(ContinentFields& r_continent_fields, BasicFields& r_basic_fields, World& r_world) {
    float height_field = 0.0f;

    if (r_world.world_parameters.use_custom_heightmap) {
        // ...
    } else if (r_world.world_parameters.use_continents) {
        height_field = 
        r_continent_fields.crust_field +
        r_continent_fields.land_field + 
        r_continent_fields.mountains_field * (r_continent_fields.peak_field + (1 - r_world.world_parameters.continent_parameters.peaks_amplitude)) +
        r_continent_fields.plateau_field * (r_continent_fields.peak_field + (1 - r_world.world_parameters.continent_parameters.peaks_amplitude)) + 
        r_continent_fields.islands_field + 
        r_continent_fields.hotspot_field;
        if (r_world.world_parameters.use_additional_noise) height_field += r_continent_fields.noise_field * std::max(1.0f - std::pow(r_continent_fields.mountains_field + r_continent_fields.plateau_field, 0.5f), 0.0f);
    } else {
        height_field = r_basic_fields.height_field;
    }
    return height_field;
}

float getHeightField_Grid(ContinentFields& r_continent_fields, BasicFields& r_basic_fields, World& r_world) {
    float height_field = 0.0f;
    float zero_sea_level = (r_continent_fields.crust_field + r_continent_fields.land_field) - r_world.world_parameters.ocean_height_cubes / r_world.world_parameters.land_height_cubes;
    
    if (r_world.world_parameters.use_continents) {
        float mountain_attenuation = 0.5f;
        float land_attenuation = (0.9 + 0.1 * (1.0 - zero_sea_level));
        height_field = 
        r_continent_fields.crust_field +
        r_continent_fields.land_field * land_attenuation + 
        r_continent_fields.mountains_field * (r_continent_fields.peak_field + (1 - r_world.world_parameters.continent_parameters.peaks_amplitude)) * mountain_attenuation +
        r_continent_fields.plateau_field * (r_continent_fields.peak_field + (1 - r_world.world_parameters.continent_parameters.peaks_amplitude)) * mountain_attenuation + 
        r_continent_fields.islands_field + 
        r_continent_fields.hotspot_field;
    } else {
        float basic_attenuation = (0.9 + 0.1 * (1.0 - zero_sea_level));
        height_field = r_basic_fields.height_field * basic_attenuation;
    }
    return height_field;
}

// river placement 
float getHeightField_NoErosion(float& r_height_field, ContinentFields& r_continent_fields, BasicFields& r_basic_fields, RiverFields& r_river_fields, CraterFields& r_crater_fields, World& r_world) {
    float normalized_distance = 1.0f;

    if (r_world.world_parameters.use_craters) {
        r_height_field = r_height_field + r_crater_fields.crater_height_field / r_world.world_parameters.land_height_cubes;
    }
    
    if (r_world.world_parameters.use_rivers) {
        normalized_distance = std::clamp(float(r_river_fields.river_distance_field) / r_world.world_parameters.river_parameters.river_distance_widt, 0.0f, 1.0f);
        normalized_distance = std::pow(normalized_distance, r_world.world_parameters.river_parameters.river_distance_field_power);
        normalized_distance = smoothStep(normalized_distance);
        r_river_fields.normalized_distance = normalized_distance;
        r_height_field = (normalized_distance) * (r_height_field) + (1.0f - normalized_distance) * (r_river_fields.river_height_field);
    }

    return r_height_field;
}

float getHeightField_Erosion(float& r_height_field, RiverFields& r_river_fields, CraterFields& r_crater_fields, float& r_erosion_field, World& r_world) {
    return (r_height_field) + (r_river_fields.normalized_distance) * (r_erosion_field);
}