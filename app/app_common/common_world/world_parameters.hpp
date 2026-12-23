#pragma once

#include "../../app_config.hpp"
#include "../common_cube/cube.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <vector>
#include <map>

enum class WorldPreset {

    // Sel System

    Sel,
    Vulcan,
    Cursor,
    Caelum,
    Calcana,        Clu,
    Aerth,          Mons, Mael,
    Astraeus,
    Arcaelum,
    GreatSpode,    SpodeI, SpodeII, SpodeIII, SpodeMinor, PladenV,
    // Vespus?
    // Great Planet 

    // Solar System
    Sol,

    Mercury,
    Venus,
    Earth,
    Mars,
    Ceres,
    Jupiter,
    Saturn,
    Uranus,
    Neptune,
    Pluto,

    TheMoon,
    Phobos,
    Deimos,
    Io,
    Europa,
    Ganymede,
    Callisto,
    Titan,

    // Seren System
    Seren,

    Champion,
    Rod,
    Aether, Lanter,

    // Rigel System
    Rigel,
    RigelI,

};

enum class PolarLightingParameter {
    Atmospheric,
    Sharp,
};

enum class LifeParameter {
    None, 
    Archaic,
    EarthLike,
};

enum class WorldLOD {
    DwarfPlanet,
    Moon,
    Mercury,

    CloudyAtmosphere,
    Europa,

    Star,
    Venus,
    Rings,

    WhiteStar,

    Procedural,
    Galaxy,
};

enum class ClimateSet {
    EarthClimates,          // tropics, temperates, etc.
    BarrenClimates,         // windy
    SpaceClimates,          // irradiated, eternaldarkness, illuminated.

};

struct MaterialParameters {

    // Planetary Composition
    CubeId air = CubeId::Air;
    CubeId air_other = CubeId::Air;
    CubeId mantle = CubeId::Olivine;
    CubeId core = CubeId::Lava_Full;

    // Primary Soils
    float soil_layer_max_width_cubes = 5.0f;
    float soil_layer_min_width_cubes = 1.0f;
    CubeId soil_1 = CubeId::SiltyDirt;
    CubeId soil_3 = CubeId::SandyDirt;
    CubeId soil_2 = CubeId::LoamyDirt;
    CubeId soil_4 = CubeId::PeatyDirt;

    // Soil-Stone Transition
    CubeId soil_intermediate_1 = CubeId::Gravel;
    CubeId soil_intermediate_2 = CubeId::SandyDirt;

    float stone_slope_threshold_1 = 0.9f;
    float stone_slope_threshold_2 = 0.8f;

    // Primary Stones (complementary stones generate on the edges of slopes)
    float complementary_stone_frequency = 0.5;
    float stone_layer_max_width_cubes = 50.0f;
    float stone_layer_min_width_cubes = 5.0f;
    CubeId stone_1 = CubeId::Slate;     CubeId stone_1_complement = CubeId::Shale;
    CubeId stone_3 = CubeId::Shale;     CubeId stone_2_complement = CubeId::Basalt;
    CubeId stone_2 = CubeId::Basalt;    CubeId stone_3_complement = CubeId::Shale;
    CubeId stone_4 = CubeId::Granite;   CubeId stone_4_complement = CubeId::Slate;
    // -
    CubeId stone_deep_1 = CubeId::Basalt;
    CubeId stone_deep_2 = CubeId::Shale;

    // Slopes
    bool use_soil_slope_gradient = false;
    float soil_slope_threshold_1 = 0.9f;
    float soil_slope_threshold_2 = 0.8f;
    CubeId soil_slope_1 = CubeId::GlassyDust;  // higher gradient
    CubeId soil_slope_2 = CubeId::StoneyDust;  // lower gradient

    // Polar
    float polar_latitude_edge = 65.0f; // [0.0, 90.0], 0.0 at equator, 89.0 tiny pole 
    float polar_altitude_edge = 0.1f;  // [0.0, 1.0], 0.1 means only prevalent deep in valleys and craters
    // -
    bool use_soil_polar = true;
    CubeId soil_polar_1 = CubeId::Gravel;
    CubeId soil_polar_2 = CubeId::SandyDirt;
    // -
    bool use_stone_polar = true;
    CubeId stone_polar_1 = CubeId::Slate;
    CubeId stone_polar_2 = CubeId::Shale;
    // -
    bool use_cover_polar = true;
    float cover_polar_latitude_edge = 80.0f;
    CubeId cover_polar_1 = CubeId::Snow;
    
    // Rain Shadows
    bool use_soil_rain_shadow = true;
    CubeId soil_rain_shadow_1 = CubeId::FineSand;   // deserts
    CubeId soil_rain_shadow_2 = CubeId::SandyDirt;  // steppes
    // -
    bool use_stone_rain_shadow = true;
    CubeId stone_rain_shadow = CubeId::Sandstone;     CubeId stone_rain_shadow_complement = CubeId::Granite; 

    // Ocean
    bool use_ocean = true;
    bool use_stone_ocean_in_wet_climates = true;
    float beach_width = 0.5f;
    CubeId liquid_ocean = CubeId::SaltWater_Full;
    CubeId liquid_river = CubeId::FreshWater_Full;
    CubeId liquid_frozen = CubeId::WaterIce;
    CubeId soil_ocean_1 = CubeId::CoarseSand;
    CubeId soil_ocean_2 = CubeId::Salt;
    CubeId stone_ocean_1 = CubeId::Limestone;           CubeId stone_ocean_1_complement = CubeId::Slate;
    CubeId stone_ocean_2 = CubeId::Sandstone;           CubeId stone_ocean_2_complement = CubeId::Granite; 

    // Asteroids
    bool has_asteroids = true;
    CubeId asteroid_1 = CubeId::StoneyAsteroid; float asteroid_1_frequency = 0.0002f;
    CubeId asteroid_2 = CubeId::MetalicAsteroid; float asteroid_2_frequency = 0.00002f;

    // Items
    bool has_rocks = true; float rock_frequency = 0.0002f;
    bool has_shells = true; float shell_frequency = 0.0002f;
};

struct ErosionParameters {
    float cell_shape = 0.5f;
    float ridge_size = 6.0f;
    float ridge_amp = 0.075f;
    int ridge_layers = 4;
    float gully_weight = 0.2f;
    float follow = 0.15f;
    float inland_width = 0.0f;
    float slope_blend = 0.002;
    float ridge_persist = 0.5f;
    float ridge_lacun = 2.0f;
};

struct ContinentsParameters {
    float continents_fraction = 0.85f;
    float sea_level_fraction = 70.0f / 200.0f;  // update if change sea level or land level!

    float continental_height = 0.2f;
    float oceanic_height = 0.0f;
    float oceanic_blend_width = 0.75f;
    float oceanic_blend_exponent = 3.0f;

    float land_amplitude = 1.0f;
    float land_width = 0.75f;
    float land_interior_skew = 2.0f;
    float land_border_skew = 4.0f;
    float land_coverage = 0.6f;

    float islands_amplitude = 70.0f / 200.0f;  // update if change sea level or land level!
    float islands_width = 0.1f;
    float islands_interior_skew = 3.0f;
    float islands_border_skew = 2.0f;
    float islands_coverage = 0.65f;

    float mountains_amplitude = 0.85f;
    float mountains_width = 0.3f;
    float mountains_interior_skew = 2.0f;
    float mountains_border_skew = 2.0f;
    float mountains_coverage = 0.5f;

    float valley_amplitude = 0.25f;
    float valley_exponent = 1.5f;

    float peaks_amplitude = 0.4f;
    float peaks_cell_scale = 0.005f;  // This is controls the size of the individual, sharp, blocky mountain peaks.
    float peaks_cell_shape = 0.5f;  // This is controls the shape of the individual, sharp, blocky mountain peaks.
    float peaks_exponent = 1.2f;

    float shadow_amplitude = 10.0f;

    float plateau_amplitude = 1.0f;
    float plateau_bridge_width = 0.3f;
    float plateau_closing_fade_width = 0.3f;

    float base_terrain_land_scale = 1.0f;
    float base_terrain_mountains_scale = 1.0f;

    /*ContinentsParameters(int ocean_height_cubes, int land_height_cubes) {
        sea_level_fraction = float(ocean_height_cubes) / float(land_height_cubes);
        islands_amplitude = float(ocean_height_cubes) / float(land_height_cubes);
    }*/
};

struct PlateParameters {
    int plate_count = 20;  // limit is 127
    float plate_jitter = 0.6f;
    float plate_scale = 0.00015f;
    float plate_reference_scale = 0.00015f;
    float plate_stretching = 0.4f;
    int plate_roughness = 8;
    float plate_border_shape = 0.0005f;
    int plate_grid_resolution = 50;
};

struct RiversParameters {
    bool require_wet_climate = true;
    int river_count = 70;
    float river_source_minimum_height = 70.0f + 50.0f;  // 50 cubes above sea level
    float river_step_size = 3.0f * 5000.0f / 50.0f;  // within three grid points
    int river_max_steps = 10;
    int river_border_distance = 200;  // river exclusion distance from plate borders (units of cubes)
    int river_distance_widt = 100;  // river influence width (units of cubes)
    int river_source_proximity = 100;
    int river_lake_radius = 20; 
    float river_height_slope_drop = 0.0f;
    float river_blend_exponent = 0.75f;
    float river_minimum_drop = 1.0f;
    float river_path_distance_weight = 1.0f;
    float river_distance_field_power = 1.0f;
    float river_lake_surface_margin_distance = 1.0f;
    float river_lake_node_height_fade_distance = 1.0f;
    float river_height_blend_distance = 1.0f;
    float river_view_margin_fraction = 1.0f;

    /*RiversParameters(int ocean_height_cubes, int mantle_radius_cubes, int plate_grid_resolution) {
        river_source_minimum_height = float(ocean_height_cubes) + 50.0f;
        river_step_size = 3.0f * float(mantle_radius_cubes) / float(plate_grid_resolution);
    }*/
};

struct CratersParameters {
    bool skew_to_smaller = true;
    int crater_count = 150;
    float max_radius = 100.0f;
    float min_radius = 5.0f;
    float max_depth = 50.0f;
    float min_depth = 3.0f;
    float max_ridge = 10.0f;
    float min_ridge = 1.0f;
};

struct BasicParameters {
    float basic_scale = 0.01f; 
    int basic_octaves = 3; 
    float basic_warp_scale = 0.2f;
    float basic_warp_strength = 30.0f;
};

struct ClimateParameters {
    ClimateSet climate_set = ClimateSet::EarthClimates;
    int wind_band_count = 1;
    float temperature_skew = 0.5f; // set to 0.0 for no snow anywhere // [0.0, 1.0], 0.0 for all polar/cold climate, 1.0 for all tropical/hot climates, 0.5 for Aerth default
    float altitude_skew = 0.5f;
    float seasonality_skew = 0.5f;
    float precipitation_skew = 0.5f;
    float radiation_skew = 0.5f; 
};

struct RandomParameters {
    float threshold_1 = 0.4f;
    float threshold_2 = 0.2f;
    int octaves_1 = 2;
    int octaves_2 = 2;
    int octaves_3 = 1;
    float scale_1 = 0.03f;
    float scale_2 = 0.02f;
    float scale_3 = 0.01f;
};

// World Parameters: These are constant configurations for a world.
struct WorldParameters {
    std::string name = "None";  // this is used to name the world LOD png file, so it must be unique
    int seed = 0; 

    // Motion
    std::string orbits_this_world = "None"; int orbit_world_index = 0;  // orbit_world_index automatically updated according to orbits_this_world
    double orbit_radius_cubes = 50000.0;
    double orbit_period_seconds = 10000.0; // automatically set during level start
    double orbit_tilt_radians = 0.0;
    double rotation_period_seconds = 0.0;  // automatically set during level start if tidally locked
    double rotation_tilt_radians = 0.0;
    bool tidally_locked = false; 
    int sunset_step_size = 50;  // frames until the light decreases/increases one level during sunset/sunrise
    float sunset_degrees = 20.0f;  // Line added by Claude Code. (Entry 40) (degrees of rotation a side face takes to fade, centered on the sun crossing its horizon; replaces sunset_step_size)

    // Size
    int mantle_radius_cubes = 5000;
    int atmosphere_height_cubes = 300;
    int ocean_height_cubes = 70;  // if 0, riverbeds will also be dry
    int land_height_cubes = 200;
    int orbit_height_cubes = 500;

    // Look
    bool has_rings = false;  // generate ring lod
    bool has_clouds = false;
    bool has_atmosphere = true;
    float atmosphere_thickness = 0.0f;  // [0.0, 1.0], 0.0 for no atmosphere, 1.0 for dense, 0.5 for Aerth default
    int light_emission_level = MINIMUM_LIGHT_LEVEL;  // 0-10. 10 for stars, ~3 for hot jupiters
    WorldLOD lod = WorldLOD::Procedural;
    WorldLOD atmosphere = WorldLOD::Procedural;
    Vector3F day_sky_color = {0.0f, 0.0f, 0.0f};
    Vector3F twilight_sky_color = {0.0f, 0.0f, 0.0f};
    Vector3F night_sky_color = {0.0f, 0.0f, 0.0f};
    Vector3F natural_lighting_color = {1.0f, 1.0f, 1.0f};
    Vector3F atmosphere_lod_color = {1.0f, 1.0f, 1.0f};
    Vector3F lod_tint = {1.0f, 1.0f, 1.0f};
    PolarLightingParameter polar_lighting = PolarLightingParameter::Atmospheric;
    float polar_lighting_altitude_fraction = 0.45f;
    float sun_opacity_in_sky = 1.0f;
    float object_opacity_in_sky_day = 1.0f;
    float object_opacity_in_sky_night = 1.0f;
    
    // Terrain
    bool use_custom_heightmap = false;
    bool use_expensive_slope_calculation = true;
    bool use_erosion = true;
    bool use_continents = true;
    bool use_rivers = true;
    bool use_craters = false;
    bool has_underground_ocean = false;
    bool use_additional_noise = false;
    float additional_noise_amplitude = 10.0f;
    float beach_width = 0.2f;
    LifeParameter world_life = LifeParameter::EarthLike;
    MaterialParameters world_materials; 
    BasicParameters basic_terrain_parameters;  // unused if use_tectonic_plates
    ClimateParameters climate_parameters;
    ErosionParameters erosion_parameters;
    ContinentsParameters continent_parameters; // = ContinentsParameters(ocean_height_cubes, land_height_cubes);
    PlateParameters plate_parameters;
    RiversParameters  river_parameters; //= RiversParameters(ocean_height_cubes, mantle_radius_cubes, plate_parameters.plate_grid_resolution);
    CratersParameters crater_parameters;
    RandomParameters random_parameters;
};

inline std::map<WorldPreset, WorldParameters> WorldPreset_To_WorldParameters_Map = {

    {WorldPreset::Sel,
        WorldParameters{
            .name = "Sel", .seed = 0,
            .orbits_this_world = "None", .orbit_radius_cubes = 0.0, .orbit_period_seconds = 0.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 500000.0, .rotation_tilt_radians = 0.0, .tidally_locked = false,
            .mantle_radius_cubes = 40000, .atmosphere_height_cubes = 300, .ocean_height_cubes = 70, .land_height_cubes = 200, .orbit_height_cubes = 500,
            .has_rings = false, .atmosphere_thickness = 0.5f, .light_emission_level = MAX_LIGHTING_LEVEL, .lod = WorldLOD::Star, .atmosphere = WorldLOD::Procedural, .day_sky_color = {1.0f, 1.0f, 1.0f}, .twilight_sky_color = {1.0f, 1.0f, 1.0f}, .night_sky_color = {1.0f, 1.0f, 1.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {1.0f, 1.0f, 1.0f}, .sun_opacity_in_sky = 1.0f, .object_opacity_in_sky_day = 0.0f, .object_opacity_in_sky_night = 0.0f,
            .use_expensive_slope_calculation = false, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = false, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {.air = CubeId::Plasma_White, .air_other = CubeId::Plasma_Cold,},
            .climate_parameters = {.wind_band_count = 2, .temperature_skew = 0.9f, .altitude_skew = 0.5f, .seasonality_skew = 0.5f, .precipitation_skew = 0.3f, .radiation_skew = 0.2f,},
            .plate_parameters = {.plate_count = 1, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.2f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .crater_parameters = {.crater_count=300, .max_radius = 100.0f, .min_radius = 5.0f, .max_depth = 50.0f, .min_depth = 3.0f, .max_ridge = 10.0f, .min_ridge = 1.0f,},
            .random_parameters = { .octaves_1 = 3, .octaves_2 = 3, .octaves_3 = 3, .scale_1 = 0.005f, .scale_2 = 0.005f, .scale_3 = 0.005f,},
        }
    },

    {WorldPreset::Vulcan,
        WorldParameters{
            .name = "Vulcan", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 80000.0, .orbit_period_seconds = 14400.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1200.0, .rotation_tilt_radians = 0.0, .tidally_locked = true, .sunset_step_size = 100,
            .mantle_radius_cubes = 750, .atmosphere_height_cubes = 201, .ocean_height_cubes = 60, .land_height_cubes = 200, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = true, .atmosphere_thickness = 0.05f, .light_emission_level = 6, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.1f, 0.05f, 0.0f}, .twilight_sky_color = {0.16f, 0.06f, 0.0f}, .night_sky_color = {0.1f, 0.05f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.1f, 0.05f, 0.0f},
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = true, .use_continents = true, .use_rivers = true, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::VolcanicSand, .soil_3 = CubeId::Obsidian, .soil_2 = CubeId::VolcanicSand, .soil_4 = CubeId::Obsidian,
                .soil_intermediate_1 = CubeId::VolcanicSand, .soil_intermediate_2 = CubeId::Obsidian, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::Basalt, .stone_1_complement = CubeId::Obsidian, .stone_3 = CubeId::Basalt, .stone_2_complement = CubeId::Obsidian, .stone_2 = CubeId::Basalt, .stone_3_complement = CubeId::Obsidian, .stone_4 = CubeId::CarbonAsteroid, .stone_4_complement = CubeId::Basalt, .stone_deep_1 = CubeId::Basalt, .stone_deep_2 = CubeId::Basalt,
                .use_soil_slope_gradient = false, .soil_slope_threshold_1 = 0.9f, .soil_slope_threshold_2 = 0.8f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 65.0f, .polar_altitude_edge = 0.1f, .use_soil_polar = false, .soil_polar_1 = CubeId::Gravel, .soil_polar_2 = CubeId::SandyDirt, .use_stone_polar = false, .stone_polar_1 = CubeId::Slate, .stone_polar_2 = CubeId::Shale, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::Lava_Full, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::VolcanicSand, .soil_ocean_2 = CubeId::VolcanicSand, .stone_ocean_1 = CubeId::Basalt, .stone_ocean_1_complement = CubeId::Basalt, .stone_ocean_2 = CubeId::Basalt, .stone_ocean_2_complement = CubeId::Basalt,
                .has_asteroids = true, .asteroid_1 = CubeId::CarbonAsteroid, .asteroid_1_frequency = 0.00001f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.000001f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.01f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 15, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=100, .max_radius = 20.0f, .min_radius = 5.0f, .max_depth = 50.0f, .min_depth = 3.0f, .max_ridge = 5.0f, .min_ridge = 1.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 5, .octaves_2 = 5, .octaves_3 = 5, .scale_1 = 0.005f, .scale_2 = 0.005f, .scale_3 = 0.005f,},
        }
    },

    {WorldPreset::Cursor,
        WorldParameters{
            .name = "Cursor", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 200000.0, .orbit_period_seconds = 14400.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 411200.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 2389, .atmosphere_height_cubes = 300, .ocean_height_cubes = 0, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Mercury, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::CarbonDust, .soil_3 = CubeId::GlassyDust, .soil_2 = CubeId::StoneyDust, .soil_4 = CubeId::FerricDust,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::MetalicAsteroid, .stone_1_complement = CubeId::StoneyAsteroid, .stone_3 = CubeId::MetalicAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::MetalicAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::MetalicAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.3f, .use_soil_polar = true, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::GlassyDust, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::GlassyDust, .soil_ocean_2 = CubeId::GlassyDust, .stone_ocean_1 = CubeId::Basalt, .stone_ocean_1_complement = CubeId::Basalt, .stone_ocean_2 = CubeId::Basalt, .stone_ocean_2_complement = CubeId::Basalt,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0002f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.00002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.005f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 12, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.skew_to_smaller = true, .crater_count=150, .max_radius = 300.0f, .min_radius = 5.0f, .max_depth = 30.0f, .min_depth = 3.0f, .max_ridge = 30.0f, .min_ridge = 1.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.0005f, .scale_2 = 0.0008f, .scale_3 = 0.0007f,},
        }
    },

    {WorldPreset::Caelum,
        WorldParameters{
            .name = "Caelum", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 400000.0, .orbit_period_seconds = 14400.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = -291600.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 5952, .atmosphere_height_cubes = 300, .ocean_height_cubes = 70, .land_height_cubes = 200, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = true, .atmosphere_thickness = 0.95f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Venus, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.76f, 0.52f, 0.32f}, .twilight_sky_color = {0.45f, 0.6f, 0.8f}, .night_sky_color = {0.1f, 0.05f, 0.0f}, .natural_lighting_color = {0.75f, 0.5f, 0.3f}, .atmosphere_lod_color = {1.0f, 1.0f, 1.0f}, .lod_tint = {0.75f, 0.5f, 0.3f}, .sun_opacity_in_sky = 0.3f, .object_opacity_in_sky_day = 0.0f, .object_opacity_in_sky_night = 0.0f,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = true, .use_continents = false, .use_rivers = true, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::VolcanicSand, .soil_3 = CubeId::Gravel, .soil_2 = CubeId::SulfurDust, .soil_4 = CubeId::TholinDust,
                .soil_intermediate_1 = CubeId::Gravel, .soil_intermediate_2 = CubeId::SandyDirt, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::Slate, .stone_1_complement = CubeId::Shale, .stone_3 = CubeId::Slate, .stone_2_complement = CubeId::Basalt, .stone_2 = CubeId::Shale, .stone_3_complement = CubeId::Shale, .stone_4 = CubeId::Slate, .stone_4_complement = CubeId::Shale, .stone_deep_1 = CubeId::Basalt, .stone_deep_2 = CubeId::Basalt,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::CarbonDust, .soil_slope_2 = CubeId::Gravel,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 1.0f, .use_soil_polar = false, .soil_polar_1 = CubeId::Gravel, .soil_polar_2 = CubeId::FrozenDust, .use_stone_polar = false, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = true, .beach_width = 0.5f, .liquid_ocean = CubeId::Lava_Full, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::WaterIce, .soil_ocean_1 = CubeId::VolcanicSand, .soil_ocean_2 = CubeId::VolcanicSand, .stone_ocean_1 = CubeId::Basalt, .stone_ocean_1_complement = CubeId::Obsidian, .stone_ocean_2 = CubeId::Obsidian, .stone_ocean_2_complement = CubeId::Basalt,
                .has_asteroids = false, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0005f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.0001f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.005f, .basic_octaves = 4, .basic_warp_scale = 0.5f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 0.9f, .land_coverage = 0.8f, .mountains_interior_skew = 1.0f, .mountains_coverage = 0.9f, .peaks_amplitude = 0.75, },
            .plate_parameters = {.plate_count = 16, .plate_jitter = 0.5f, .plate_scale = 0.00015f, .plate_stretching = 0.4f, .plate_roughness = 8, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.river_source_minimum_height = 75.0f,},
            .crater_parameters = { .crater_count=150, .max_radius = 100.0f, .min_radius = 5.0f, .max_depth = 50.0f, .min_depth = 3.0f, .max_ridge = 20.0f, .min_ridge = 1.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 8, .octaves_2 = 8, .octaves_3 = 8, .scale_1 = 0.0001f, .scale_2 = 0.0005f, .scale_3 = 0.0002f,},
        }
    },

    {WorldPreset::Calcana,
        WorldParameters{
            .name = "Calcana", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 600000.0, .orbit_period_seconds = 14400.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 4800.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 6288, .atmosphere_height_cubes = 300, .ocean_height_cubes = 50, .land_height_cubes = 200, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = true, .atmosphere_thickness = 0.15f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.70f, 0.52f, 0.32f}, .twilight_sky_color = {0.3f, 0.45f, 0.7f}, .night_sky_color = {0.1f, 0.05f, 0.0f}, .natural_lighting_color = {0.75f, 0.5f, 0.3f}, .atmosphere_lod_color = {0.70f, 0.52f, 0.32f}, .lod_tint = {0.75f, 0.5f, 0.3f}, .sun_opacity_in_sky = 1.0f, .object_opacity_in_sky_day = 0.7f, .object_opacity_in_sky_night = 1.0f,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = true, .use_continents = true, .use_rivers = true, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::FineSand, .soil_3 = CubeId::SandyDirt, .soil_2 = CubeId::Salt, .soil_4 = CubeId::TholinDust,
                .soil_intermediate_1 = CubeId::Gravel, .soil_intermediate_2 = CubeId::SandyDirt, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::Slate, .stone_1_complement = CubeId::Shale, .stone_3 = CubeId::Slate, .stone_2_complement = CubeId::Basalt, .stone_2 = CubeId::Shale, .stone_3_complement = CubeId::Shale, .stone_4 = CubeId::Slate, .stone_4_complement = CubeId::Shale, .stone_deep_1 = CubeId::Basalt, .stone_deep_2 = CubeId::Basalt,
                .use_soil_slope_gradient = false, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::VolcanicSand, .soil_slope_2 = CubeId::VolcanicSand,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 1.0f, .use_soil_polar = true, .soil_polar_1 = CubeId::Gravel, .soil_polar_2 = CubeId::FrozenDust, .use_stone_polar = false, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = true, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = true, .beach_width = 0.5f, .liquid_ocean = CubeId::SaltWater_Full, .liquid_river = CubeId::FreshWater_Full, .liquid_frozen = CubeId::WaterIce, .soil_ocean_1 = CubeId::CoarseSand, .soil_ocean_2 = CubeId::CoarseSand, .stone_ocean_1 = CubeId::Sandstone, .stone_ocean_1_complement = CubeId::Granite, .stone_ocean_2 = CubeId::Sandstone, .stone_ocean_2_complement = CubeId::Granite,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0005f, .asteroid_2 = CubeId::Olivine, .asteroid_2_frequency = 0.0001f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 3, .basic_warp_scale = 0.5f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::EarthClimates,},
            .continent_parameters = { .continents_fraction = 0.9f, .land_coverage = 0.5f, .mountains_interior_skew = 1.0f, .mountains_border_skew = 1.0f, .mountains_coverage = 0.9f, .peaks_amplitude = 0.75, },
            .plate_parameters = {.plate_count = 12, .plate_jitter = 0.5f, .plate_scale = 0.00015f, .plate_stretching = 0.4f, .plate_roughness = 8, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.river_source_minimum_height = 65.0f,},
            .crater_parameters = {.crater_count=150, .max_radius = 1000.0f, .min_radius = 5.0f, .max_depth = 150.0f, .min_depth = 3.0f, .max_ridge = 20.0f, .min_ridge = 1.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 8, .octaves_2 = 8, .octaves_3 = 8, .scale_1 = 0.0001f, .scale_2 = 0.0005f, .scale_3 = 0.0002f,},
        }
    },

    {WorldPreset::Clu,
        WorldParameters{
            .name = "Clu", .seed = 0,
            .orbits_this_world = "Calcana", .orbit_radius_cubes = 40000.0, .orbit_period_seconds = 14400.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1200.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 1000, .sunset_degrees = 50.0f,
            .mantle_radius_cubes = 1000, .atmosphere_height_cubes = 300, .ocean_height_cubes = 30, .land_height_cubes = 150, .orbit_height_cubes = 500,
            .has_rings = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::DwarfPlanet, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f},
            .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f,
            /*.world_materials = {.noise_scale = 0.0125, .noise_octaves = 3, .mantle = CubeId::Olivine, .core = CubeId::MetalicAsteroid,
            .polar_material_altitude_factor = 0.3f, .use_soil_slopes = true, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust, .soil_slope_threshold_1 = 0.8f, .soil_slope_threshold_2 = 0.7f, .exposed_stone_slope_threshold_1 = 0.9f, .exposed_stone_slope_threshold_2 = 0.95f,
            .soil_1 = CubeId::CarbonDust, .soil_3 = CubeId::StoneyDust, .soil_2 = CubeId::GlassyDust, .soil_4 = CubeId::FerricDust, .soil_ocean_1 = CubeId::CarbonDust, .soil_ocean_2 = CubeId::GlassyDust, .soil_shadow_1 = CubeId::GlassyDust, .soil_shadow_2 = CubeId::GlassyDust, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::FrozenDust, .soil_intermediate_1 = CubeId::CarbonDust, .soil_intermediate_2 = CubeId::StoneyDust,
            .stone_1 = CubeId::StoneyAsteroid, .stone_2 = CubeId::CarbonAsteroid, .stone_3 = CubeId::StoneyAsteroid, .stone_4 = CubeId::MetalicAsteroid, .stone_mountain_1 = CubeId::StoneyAsteroid, .stone_mountain_2 = CubeId::CarbonAsteroid, .stone_shadow_1 = CubeId::StoneyAsteroid, .stone_shadow_2 = CubeId::StoneyAsteroid, .stone_basin_1 = CubeId::IcyAsteroid, .stone_basin_2 = CubeId::IcyAsteroid, .stone_deep_1 = CubeId::StoneyAsteroid, .stone_deep_2 = CubeId::IcyAsteroid, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid,
            .liquid_ocean = CubeId::CarbonDust, .liquid_river = CubeId::CarbonDust, .liquid_core = CubeId::Lava_Full, .liquid_underground = CubeId::SaltWater_Full, .air = CubeId::Air,},
            */
            .world_life = LifeParameter::None,
            .basic_terrain_parameters = {.basic_scale = 0.01f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.wind_band_count = 2, .temperature_skew = 0.9f, .altitude_skew = 0.5f, .seasonality_skew = 0.5f, .precipitation_skew = 0.3f, .radiation_skew = 0.2f,},
            // Line added by Claude Code. (Entry 40) (about the old 1000-frame steps at 60 fps on this 1200 s day)
            .plate_parameters = {.plate_count = 5, .plate_jitter = 0.0f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            //.river_parameters = {},
            .crater_parameters = {.crater_count=100, .max_radius = 300.0f, .min_radius = 5.0f, .max_depth = 50.0f, .min_depth = 3.0f, .max_ridge = 10.0f, .min_ridge = 1.0f,},
            .random_parameters = { .octaves_1 = 3, .octaves_2 = 3, .octaves_3 = 3, .scale_1 = 0.005f, .scale_2 = 0.005f, .scale_3 = 0.005f,}, 
        }
    },

    {WorldPreset::Aerth,
        WorldParameters{
            .name = "Aerth", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 840000.0, .orbit_period_seconds = 14400.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1200.0, .rotation_tilt_radians = 0.0, .tidally_locked = true, .sunset_step_size = 100,
            .mantle_radius_cubes = 5000, .atmosphere_height_cubes = 300, .ocean_height_cubes = 70, .land_height_cubes = 200, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = true, .has_atmosphere = true, .atmosphere_thickness = 0.5f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.3f, 0.6f, 1.0f}, .twilight_sky_color = {1.0f, 0.5f, 0.2f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.4f, 0.5f, 1.0f}, .sun_opacity_in_sky = 1.0f, .object_opacity_in_sky_day = 0.4f, .object_opacity_in_sky_night = 1.0f,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = true, .use_continents = true, .use_rivers = true, .use_craters = false, .has_underground_ocean = false, .use_additional_noise = true, .additional_noise_amplitude = 10.0f, .beach_width = 0.2f, .world_life = LifeParameter::EarthLike,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::SiltyDirt, .soil_3 = CubeId::SandyDirt, .soil_2 = CubeId::LoamyDirt, .soil_4 = CubeId::PeatyDirt,
                .soil_intermediate_1 = CubeId::Gravel, .soil_intermediate_2 = CubeId::SandyDirt, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::Slate, .stone_1_complement = CubeId::Shale, .stone_3 = CubeId::Basalt, .stone_2_complement = CubeId::Basalt, .stone_2 = CubeId::Shale, .stone_3_complement = CubeId::Shale, .stone_4 = CubeId::Granite, .stone_4_complement = CubeId::Slate, .stone_deep_1 = CubeId::Basalt, .stone_deep_2 = CubeId::Shale,
                .use_soil_slope_gradient = false, .soil_slope_threshold_1 = 0.9f, .soil_slope_threshold_2 = 0.8f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 65.0f, .polar_altitude_edge = 0.1f, .use_soil_polar = true, .soil_polar_1 = CubeId::Gravel, .soil_polar_2 = CubeId::SandyDirt, .use_stone_polar = true, .stone_polar_1 = CubeId::Slate, .stone_polar_2 = CubeId::Shale, .use_cover_polar = true, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = true, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = true, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::SaltWater_Full, .liquid_river = CubeId::FreshWater_Full, .liquid_frozen = CubeId::WaterIce, .soil_ocean_1 = CubeId::CoarseSand, .soil_ocean_2 = CubeId::Salt, .stone_ocean_1 = CubeId::Limestone, .stone_ocean_1_complement = CubeId::Slate, .stone_ocean_2 = CubeId::Sandstone, .stone_ocean_2_complement = CubeId::Granite,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.00001f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.000005f,
                .has_rocks = true, .rock_frequency = 0.0005f, .has_shells = true, .shell_frequency = 0.0005f,
            },
            .continent_parameters = {},
            .plate_parameters = {.plate_count = 15, .plate_jitter = 0.3f, .plate_scale = 0.00015f, .plate_stretching = 0.3f, .plate_roughness = 6, .plate_border_shape = 0.0005f, .plate_grid_resolution = 100,},
            .river_parameters = {.river_source_minimum_height = 70.0f + 20.0f,},
            .crater_parameters = {.crater_count=5, .max_radius = 100.0f, .min_radius = 5.0f, .max_depth = 50.0f, .min_depth = 3.0f, .max_ridge = 10.0f, .min_ridge = 1.0f,},
            .random_parameters = { .octaves_1 = 3, .octaves_2 = 3, .octaves_3 = 3, .scale_1 = 0.0005f, .scale_2 = 0.001f, .scale_3 = 0.005f,},
        }
    },

    {WorldPreset::Mons,
        WorldParameters{
            .name = "Mons", .seed = 0,
            .orbits_this_world = "Aerth", .orbit_radius_cubes = 15000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 0.0, .rotation_tilt_radians = 0.0, .tidally_locked = true, .sunset_step_size = 100,
            .mantle_radius_cubes = 70, .atmosphere_height_cubes = 100, .ocean_height_cubes = 0, .land_height_cubes = 2, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::DwarfPlanet, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.1f, 0.1f, 0.1f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::CarbonDust, .soil_3 = CubeId::StoneyDust, .soil_2 = CubeId::GlassyDust, .soil_4 = CubeId::FerricDust,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::MetalicAsteroid, .stone_1_complement = CubeId::MetalicAsteroid, .stone_3 = CubeId::MetalicAsteroid, .stone_2_complement = CubeId::MetalicAsteroid, .stone_2 = CubeId::MetalicAsteroid, .stone_3_complement = CubeId::MetalicAsteroid, .stone_4 = CubeId::MetalicAsteroid, .stone_4_complement = CubeId::MetalicAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = true, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::FerricDust, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::GlassyDust, .soil_ocean_2 = CubeId::GlassyDust, .stone_ocean_1 = CubeId::MetalicAsteroid, .stone_ocean_1_complement = CubeId::MetalicAsteroid, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0002f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.00002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 1, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=100, .max_radius = 50.0f, .min_radius = 2.0f, .max_depth = 10.0f, .min_depth = 3.0f, .max_ridge = 8.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.005f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    {WorldPreset::Mael,
        WorldParameters{
            .name = "Mael", .seed = 0,
            .orbits_this_world = "Aerth", .orbit_radius_cubes = 25000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1800.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 800, .atmosphere_height_cubes = 200, .ocean_height_cubes = 0, .land_height_cubes = 50, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Moon, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::CarbonDust, .soil_3 = CubeId::StoneyDust, .soil_2 = CubeId::GlassyDust, .soil_4 = CubeId::FerricDust,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::StoneyAsteroid, .stone_1_complement = CubeId::StoneyAsteroid, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::StoneyAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = true, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::FerricDust, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::GlassyDust, .soil_ocean_2 = CubeId::GlassyDust, .stone_ocean_1 = CubeId::MetalicAsteroid, .stone_ocean_1_complement = CubeId::MetalicAsteroid, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0002f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.00002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.01f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 5, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.skew_to_smaller = false, .crater_count=100, .max_radius = 100.0f, .min_radius = 5.0f, .max_depth = 30.0f, .min_depth = 3.0f, .max_ridge = 20.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.005f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    {WorldPreset::Astraeus,
        WorldParameters{
            .name = "Astraeus", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 960000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1900.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 500, .atmosphere_height_cubes = 200, .ocean_height_cubes = 0, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::FrozenDust, .soil_3 = CubeId::GlassyDust, .soil_2 = CubeId::StoneyDust, .soil_4 = CubeId::DryIce,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::StoneyAsteroid, .stone_1_complement = CubeId::StoneyAsteroid, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::StoneyAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::FrozenDust, .soil_slope_2 = CubeId::GlassyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = false, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::WaterIce, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::FrozenDust, .soil_ocean_2 = CubeId::FrozenDust, .stone_ocean_1 = CubeId::WaterIce, .stone_ocean_1_complement = CubeId::WaterIce, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0004f, .asteroid_2 = CubeId::IcyAsteroid, .asteroid_2_frequency = 0.0002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 10, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=100, .max_radius = 50.0f, .min_radius = 2.0f, .max_depth = 10.0f, .min_depth = 3.0f, .max_ridge = 8.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.003f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    {WorldPreset::Arcaelum,
        WorldParameters{
            .name = "Arcaelum", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 1080000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 2800.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 1600, .atmosphere_height_cubes = 200, .ocean_height_cubes = 0, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::FrozenDust, .soil_3 = CubeId::TholinDust, .soil_2 = CubeId::Salt, .soil_4 = CubeId::DryIce,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::IcyAsteroid, .stone_1_complement = CubeId::WaterIce, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::CarbonAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::CarbonAsteroid, .stone_4 = CubeId::IcyAsteroid, .stone_4_complement = CubeId::WaterIce, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::FrozenDust, .soil_slope_2 = CubeId::GlassyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = false, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::WaterIce, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::FrozenDust, .soil_ocean_2 = CubeId::FrozenDust, .stone_ocean_1 = CubeId::WaterIce, .stone_ocean_1_complement = CubeId::WaterIce, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0004f, .asteroid_2 = CubeId::IcyAsteroid, .asteroid_2_frequency = 0.0002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 10, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=100, .max_radius = 50.0f, .min_radius = 2.0f, .max_depth = 10.0f, .min_depth = 3.0f, .max_ridge = 8.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.003f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    {WorldPreset::GreatSpode,
        WorldParameters{
            .name = "Great Spode", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 1440000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 10000.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 20000, .atmosphere_height_cubes = 300, .ocean_height_cubes = 0, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = true, .has_clouds = false, .has_atmosphere = true, .atmosphere_thickness = 0.9f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Venus, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.8f, 0.8f, 1.0f}, .twilight_sky_color = {0.75f, 0.55f, 0.7f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {0.8f, 0.8f, 1.0f}, .atmosphere_lod_color = {0.8f, 0.8f, 1.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Hydrocarbon_Full, .air_other = CubeId::Hydrocarbon_Full, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::FrozenDust, .soil_3 = CubeId::TholinDust, .soil_2 = CubeId::Salt, .soil_4 = CubeId::DryIce,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::IcyAsteroid, .stone_1_complement = CubeId::WaterIce, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::CarbonAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::CarbonAsteroid, .stone_4 = CubeId::IcyAsteroid, .stone_4_complement = CubeId::WaterIce, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::FrozenDust, .soil_slope_2 = CubeId::GlassyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = false, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::WaterIce, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::FrozenDust, .soil_ocean_2 = CubeId::FrozenDust, .stone_ocean_1 = CubeId::WaterIce, .stone_ocean_1_complement = CubeId::WaterIce, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0004f, .asteroid_2 = CubeId::IcyAsteroid, .asteroid_2_frequency = 0.0002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 10, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=100, .max_radius = 50.0f, .min_radius = 2.0f, .max_depth = 10.0f, .min_depth = 3.0f, .max_ridge = 8.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.003f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    {WorldPreset::SpodeI,
        WorldParameters{
            .name = "Spode I", .seed = 0,
            .orbits_this_world = "Great Spode", .orbit_radius_cubes = 100000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1900.0, .rotation_tilt_radians = 0.0, .tidally_locked = true, .sunset_step_size = 100,
            .mantle_radius_cubes = 650, .atmosphere_height_cubes = 200, .ocean_height_cubes = 40, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = true, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::SulfurDust, .soil_3 = CubeId::VolcanicSand, .soil_2 = CubeId::TholinDust, .soil_4 = CubeId::ExoticIce,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::Basalt, .stone_1_complement = CubeId::Obsidian, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::StoneyAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 40.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = true, .soil_polar_1 = CubeId::TholinDust, .soil_polar_2 = CubeId::TholinDust, .use_stone_polar = false, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::Lava_Full, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::VolcanicSand, .soil_ocean_2 = CubeId::VolcanicSand, .stone_ocean_1 = CubeId::WaterIce, .stone_ocean_1_complement = CubeId::WaterIce, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0004f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.0002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.003f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 3, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=55,},
            .crater_parameters = {.crater_count=100, .max_radius = 100.0f, .min_radius = 2.0f, .max_depth = 50.0f, .min_depth = 3.0f, .max_ridge = 20.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.003f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    {WorldPreset::SpodeII,
        WorldParameters{
            .name = "Spode II", .seed = 0,
            .orbits_this_world = "Great Spode", .orbit_radius_cubes = 110000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1900.0, .rotation_tilt_radians = 0.0, .tidally_locked = true, .sunset_step_size = 100,
            .mantle_radius_cubes = 1000, .atmosphere_height_cubes = 200, .ocean_height_cubes = 0, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::CarbonDust, .soil_3 = CubeId::StoneyDust, .soil_2 = CubeId::GlassyDust, .soil_4 = CubeId::FerricDust,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::StoneyAsteroid, .stone_1_complement = CubeId::StoneyAsteroid, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::StoneyAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = true, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = false, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::GlassyDust, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::GlassyDust, .soil_ocean_2 = CubeId::GlassyDust, .stone_ocean_1 = CubeId::MetalicAsteroid, .stone_ocean_1_complement = CubeId::MetalicAsteroid, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0002f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.00002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 10, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 100,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=200, .max_radius = 100.0f, .min_radius = 10.0f, .max_depth = 100.0f, .min_depth = 3.0f, .max_ridge = 8.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.003f, .scale_2 = 0.0005f, .scale_3 = 0.00075f,},
        }
    },

    {WorldPreset::SpodeIII,
        WorldParameters{
            .name = "Spode III", .seed = 0,
            .orbits_this_world = "Great Spode", .orbit_radius_cubes = 120000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1900.0, .rotation_tilt_radians = 0.0, .tidally_locked = true, .sunset_step_size = 100,
            .mantle_radius_cubes = 500, .atmosphere_height_cubes = 200, .ocean_height_cubes = 0, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = false, .atmosphere_thickness = 0.0f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Procedural, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.0f}, .twilight_sky_color = {0.0f, 0.0f, 0.0f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {1.0f, 1.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 0.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::FrozenDust, .soil_3 = CubeId::GlassyDust, .soil_2 = CubeId::StoneyDust, .soil_4 = CubeId::DryIce,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::StoneyAsteroid, .stone_1_complement = CubeId::StoneyAsteroid, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::StoneyAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::FrozenDust, .soil_slope_2 = CubeId::GlassyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = false, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::WaterIce, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::FrozenDust, .soil_ocean_2 = CubeId::FrozenDust, .stone_ocean_1 = CubeId::WaterIce, .stone_ocean_1_complement = CubeId::WaterIce, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0004f, .asteroid_2 = CubeId::IcyAsteroid, .asteroid_2_frequency = 0.0002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 10, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=100, .max_radius = 50.0f, .min_radius = 2.0f, .max_depth = 10.0f, .min_depth = 3.0f, .max_ridge = 8.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.003f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    {WorldPreset::SpodeMinor,
        WorldParameters{
            .name = "Spode Minor", .seed = 0,
            .orbits_this_world = "Great Spode", .orbit_radius_cubes = 130000.0, .orbit_period_seconds = 2000.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 1900.0, .rotation_tilt_radians = 0.0, .tidally_locked = true, .sunset_step_size = 100,
            .mantle_radius_cubes = 2000, .atmosphere_height_cubes = 200, .ocean_height_cubes = 0, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = true, .atmosphere_thickness = 0.9f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Venus, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 1.0f}, .twilight_sky_color = {0.1f, 0.6f, 0.3f}, .night_sky_color = {0.0f, 0.0f, 0.0f}, .natural_lighting_color = {0.0f, 0.0f, 1.0f}, .atmosphere_lod_color = {0.3f, 0.3f, 1.0f}, .polar_lighting = PolarLightingParameter::Sharp,
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::FrozenDust, .soil_3 = CubeId::GlassyDust, .soil_2 = CubeId::StoneyDust, .soil_4 = CubeId::DryIce,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::StoneyAsteroid, .stone_1_complement = CubeId::StoneyAsteroid, .stone_3 = CubeId::StoneyAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::StoneyAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::StoneyAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::FrozenDust, .soil_slope_2 = CubeId::GlassyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.5f, .use_soil_polar = false, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::WaterIce, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::FrozenDust, .soil_ocean_2 = CubeId::FrozenDust, .stone_ocean_1 = CubeId::WaterIce, .stone_ocean_1_complement = CubeId::WaterIce, .stone_ocean_2 = CubeId::MetalicAsteroid, .stone_ocean_2_complement = CubeId::MetalicAsteroid,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0004f, .asteroid_2 = CubeId::IcyAsteroid, .asteroid_2_frequency = 0.0002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.002f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 10, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=100, .max_radius = 50.0f, .min_radius = 2.0f, .max_depth = 10.0f, .min_depth = 3.0f, .max_ridge = 8.0f, .min_ridge = 4.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.003f, .scale_2 = 0.008f, .scale_3 = 0.007f,},
        }
    },

    // --- Pladen V (moon of Great Pladen; no counterpart, guessed: dark, heavily cratered) ---
    {
        WorldPreset::PladenV,
        WorldParameters{
            .name = "Pladen V",
            .seed = 16,

            // Motion
            .orbits_this_world = "Great Pladen",
            .orbit_radius_cubes = 450000.0,
            .orbit_period_seconds = 5000.0,
            .rotation_period_seconds = 5000.0,
            .tidally_locked = true,

            // Size
            .mantle_radius_cubes = 900,
            .atmosphere_height_cubes = 150,
            .ocean_height_cubes = 0,
            .land_height_cubes = 60,
            .orbit_height_cubes = 100,

            // Look
            .atmosphere_thickness = 0.0f,
            .lod = WorldLOD::Moon,

            // Terrain
            .use_erosion = false,
            .use_continents = false,
            .use_rivers = false,
            .use_craters = true,
            .world_life = LifeParameter::None,
            .world_materials = {
                .soil_1 = CubeId::CarbonDust,
            },
        }
    },

    // --- 

    {WorldPreset::Rigel,
        WorldParameters{
            .name = "Sel", .seed = 0,
            .orbits_this_world = "None", .orbit_radius_cubes = 0.0, .orbit_period_seconds = 0.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 20.0, .rotation_tilt_radians = 0.0, .tidally_locked = false,
            .mantle_radius_cubes = 40000, .atmosphere_height_cubes = 300, .ocean_height_cubes = 70, .land_height_cubes = 200, .orbit_height_cubes = 500,
            .has_rings = false, .atmosphere_thickness = 0.5f, .light_emission_level = MAX_LIGHTING_LEVEL, .lod = WorldLOD::Star, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 1.0f}, .twilight_sky_color = {0.0f, 0.0f, 1.0f}, .night_sky_color = {0.0f, 0.0f, 1.0f}, .natural_lighting_color = {0.0f, 0.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 1.0f}, .lod_tint = {0.0f, 0.0f, 1.0f},
            .use_expensive_slope_calculation = false, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = false, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {.air = CubeId::Plasma_Blue, .air_other = CubeId::Plasma_Cold,},
            .climate_parameters = {.wind_band_count = 2, .temperature_skew = 0.9f, .altitude_skew = 0.5f, .seasonality_skew = 0.5f, .precipitation_skew = 0.3f, .radiation_skew = 0.2f,},
            .plate_parameters = {.plate_count = 1, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.2f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            //.river_parameters = {},
            .crater_parameters = {.crater_count=300, .max_radius = 100.0f, .min_radius = 5.0f, .max_depth = 50.0f, .min_depth = 3.0f, .max_ridge = 10.0f, .min_ridge = 1.0f,},
            .random_parameters = { .octaves_1 = 10, .octaves_2 = 1, .octaves_3 = 1, .scale_1 = 0.01f, .scale_2 = 0.005f, .scale_3 = 0.005f,},
        }
    },

    {WorldPreset::RigelI,
        WorldParameters{
            .name = "Rigel I", .seed = 0,
            .orbits_this_world = "Sel", .orbit_radius_cubes = 200000.0, .orbit_period_seconds = 14400.0, .orbit_tilt_radians = 0.0, .rotation_period_seconds = 411200.0, .rotation_tilt_radians = 0.0, .tidally_locked = false, .sunset_step_size = 100,
            .mantle_radius_cubes = 2389, .atmosphere_height_cubes = 300, .ocean_height_cubes = 10, .land_height_cubes = 120, .orbit_height_cubes = 500,
            .has_rings = false, .has_clouds = false, .has_atmosphere = true, .atmosphere_thickness = 0.8f, .light_emission_level = MINIMUM_LIGHT_LEVEL, .lod = WorldLOD::Venus, .atmosphere = WorldLOD::Procedural, .day_sky_color = {0.0f, 0.0f, 0.8f}, .twilight_sky_color = {0.3f, 0.0f, 0.6f}, .night_sky_color = {0.0f, 0.0f, 0.1f}, .natural_lighting_color = {0.0f, 0.0f, 1.0f}, .atmosphere_lod_color = {0.0f, 0.0f, 1.0f}, .lod_tint = {0.0f, 0.0f, 1.0f},
            .use_custom_heightmap = false, .use_expensive_slope_calculation = true, .use_erosion = false, .use_continents = false, .use_rivers = false, .use_craters = true, .has_underground_ocean = false, .beach_width = 0.2f, .world_life = LifeParameter::None,
            .world_materials = {
                .air = CubeId::Air, .mantle = CubeId::Olivine, .core = CubeId::Lava_Full,
                .soil_layer_max_width_cubes = 5.0f, .soil_layer_min_width_cubes = 1.0f, .soil_1 = CubeId::CarbonDust, .soil_3 = CubeId::StoneyDust, .soil_2 = CubeId::GlassyDust, .soil_4 = CubeId::FerricDust,
                .soil_intermediate_1 = CubeId::StoneyDust, .soil_intermediate_2 = CubeId::CarbonDust, .stone_slope_threshold_1 = 0.9f, .stone_slope_threshold_2 = 0.8f, .stone_layer_max_width_cubes = 50.0f, .stone_layer_min_width_cubes = 5.0f, .stone_1 = CubeId::MetalicAsteroid, .stone_1_complement = CubeId::StoneyAsteroid, .stone_3 = CubeId::MetalicAsteroid, .stone_2_complement = CubeId::StoneyAsteroid, .stone_2 = CubeId::MetalicAsteroid, .stone_3_complement = CubeId::StoneyAsteroid, .stone_4 = CubeId::MetalicAsteroid, .stone_4_complement = CubeId::StoneyAsteroid, .stone_deep_1 = CubeId::CarbonAsteroid, .stone_deep_2 = CubeId::MetalicAsteroid,
                .use_soil_slope_gradient = true, .soil_slope_threshold_1 = 0.65f, .soil_slope_threshold_2 = 0.45f, .soil_slope_1 = CubeId::GlassyDust, .soil_slope_2 = CubeId::StoneyDust,
                .polar_latitude_edge = 78.0f, .polar_altitude_edge = 0.3f, .use_soil_polar = true, .soil_polar_1 = CubeId::FrozenDust, .soil_polar_2 = CubeId::WaterIce, .use_stone_polar = true, .stone_polar_1 = CubeId::IcyAsteroid, .stone_polar_2 = CubeId::IcyAsteroid, .use_cover_polar = false, .cover_polar_latitude_edge = 80.0f, .cover_polar_1 = CubeId::Snow,
                .use_soil_rain_shadow = false, .soil_rain_shadow_1 = CubeId::FineSand, .soil_rain_shadow_2 = CubeId::SandyDirt, .use_stone_rain_shadow = false, .stone_rain_shadow = CubeId::Sandstone, .stone_rain_shadow_complement = CubeId::Granite,
                .use_ocean = true, .use_stone_ocean_in_wet_climates = false, .beach_width = 0.5f, .liquid_ocean = CubeId::GlassyDust, .liquid_river = CubeId::Lava_Full, .liquid_frozen = CubeId::Obsidian, .soil_ocean_1 = CubeId::GlassyDust, .soil_ocean_2 = CubeId::GlassyDust, .stone_ocean_1 = CubeId::Basalt, .stone_ocean_1_complement = CubeId::Basalt, .stone_ocean_2 = CubeId::Basalt, .stone_ocean_2_complement = CubeId::Basalt,
                .has_asteroids = true, .asteroid_1 = CubeId::StoneyAsteroid, .asteroid_1_frequency = 0.0002f, .asteroid_2 = CubeId::MetalicAsteroid, .asteroid_2_frequency = 0.00002f,
                .has_rocks = true, .rock_frequency = 0.0002f, .has_shells = false, .shell_frequency = 0.0f,
            },
            .basic_terrain_parameters = {.basic_scale = 0.005f, .basic_octaves = 5, .basic_warp_scale = 0.2f, .basic_warp_strength = 30.0f,},
            .climate_parameters = {.climate_set = ClimateSet::SpaceClimates,},
            .continent_parameters = { .continents_fraction = 1.0f, .land_coverage = 0.4f, .mountains_coverage = 0.8f, .peaks_amplitude = 0.9, },
            .plate_parameters = {.plate_count = 20, .plate_jitter = 0.1f, .plate_scale = 0.00015f, .plate_stretching = 0.1f, .plate_roughness = 1, .plate_border_shape = 0.0005f, .plate_grid_resolution = 75,},
            .river_parameters = {.require_wet_climate = false, .river_source_minimum_height=65,},
            .crater_parameters = {.crater_count=150, .max_radius = 50.0f, .min_radius = 5.0f, .max_depth = 20.0f, .min_depth = 3.0f, .max_ridge = 10.0f, .min_ridge = 1.0f,},
            .random_parameters = {.threshold_1=0.4f, .threshold_2=0.2f, .octaves_1 = 12, .octaves_2 = 12, .octaves_3 = 10, .scale_1 = 0.0005f, .scale_2 = 0.0008f, .scale_3 = 0.0007f,},
        }
    },

};

// 
/*inline std::map<std::string, WorldParameters> WorldPreset_To_WorldParameters_Map = {
    
    // Debug World
    {
        "Debug",
        {
            .world_mantle_radius = 200,
            .world_atmosphere_height = 50,
            .world_ocean_height = 15,
            .world_land_height = 30,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::EarthLike,
            .world_climates = WorldClimatePreset::EarthLike,
            .world_lod = WorldLODPreset::Procedural,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.3f, 0.6f, 1.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = true,
            .has_ocean = true,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 3,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,
        }
    },

    // --- Stars: ---

    // Sel
    {
        "Sel",
        {
            .world_name = "Sel",

            .orbit_radius = 0,
            .orbit_period_seconds = 0,
            .rotation_period_seconds = 10000,

            .world_mantle_radius = 30000,
            .world_atmosphere_height = 300,
            .world_ocean_height = 0,
            .world_land_height = 30,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::StarLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Star,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {1.0f, 1.0f, 1.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = true,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.0f,
            .basic_octaves = 1,
            .basic_warp_scale = 0.0f,
            .basic_warp_strength = 0.0f,
            
        }
    },

    // --- Planets: ---

    // Cursor
    {
        "Cursor",
        {
            .world_name = "Cursor",

            .orbit_radius = 300000,
            .orbit_period_seconds = 1500,
            .rotation_period_seconds = 211200,

            .world_mantle_radius = 2389,
            .world_atmosphere_height = 200,
            .world_ocean_height = 0,
            .world_land_height = 70,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::MoonLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Mercury,
            .world_ocean = WorldOceanPreset::Lava,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = true,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 3,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,
            
        }
    },

    // Caelum
    {
        "Caelum",
        {
            .world_name = "Caelum",

            .orbit_radius = 450000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = -291600,

            .world_mantle_radius = 5952,
            .world_atmosphere_height = 350,
            .world_ocean_height = 70,
            .world_land_height = 250,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::PLRGA,
            .world_geology = WorldGeologyPreset::MarsLike,
            .world_climates = WorldClimatePreset::EarthLike,
            .world_lod = WorldLODPreset::Procedural,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.0f,
            .day_sky_color = {0.76f, 0.52f, 0.32f},  // Line slightly edited by Claude Code. (Entry 12) (Mars-like butterscotch orange)
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 4,
            // -
            .has_rings = false,
            .has_atmosphere = true,
            .has_ocean = false,
            
            // PLRGA Default Settings
            .plate_count = 15,
            .plate_jitter = 0.6f,
            .plate_scale = 0.00015f,
            .plate_reference_scale = 0.00015f,
            .plate_stretching = 0.2f,
            .plate_roughness = 5,
            .plate_border_shape = 0.0005f,
            // -
            .continents_fraction = 0.85f,
            .sea_level_fraction = 0.25f,
            // - 
            .continental_height = 0.2f,
            .oceanic_height = 0.0f,
            .oceanic_blend_width = 0.75f,
            .oceanic_blend_exponent = 3.0f,
            // -
            .land_amplitude = 1.0f,
            .land_width = 0.75f,
            .land_interior_skew = 2.0f,
            .land_border_skew = 4.0f,
            .land_coverage = 0.6f,
            // -
            .islands_amplitude = 0.35f,
            .islands_width = 0.1f,
            .islands_interior_skew = 6.0f,
            .islands_border_skew = 2.0f,
            .islands_coverage = 0.65f,
            // - 
            .mountains_amplitude = 1.0f,
            .mountains_width = 0.3f,
            .mountains_interior_skew = 2.0f,
            .mountains_border_skew = 2.0f,
            .mountains_coverage = 0.5f,
            // -
            .valley_amplitude = 0.25f,
            .valley_exponent = 1.5f,
            // - 
            .peaks_amplitude = 0.75f,
            .peaks_cell_scale = 0.0025f,
            .peaks_cell_shape = 0.47f,
            .peaks_exponent = 1.5f,
            // -
            .shadow_amplitude = 3.0f,
            // -
            .plateau_amplitude = 1.0f,
            .plateau_bridge_width = 0.3f,
            .plateau_closing_fade_width = 0.3f,
            // - 
            .base_terrain_land_scale = 1.0f,
            .base_terrain_mountains_scale = 1.0f,
            // -
            .river_grid_resolution = 400,
            .river_count = 300,
            .river_source_minimum_height = 80.0f,  // 50 cubes above sea level
            .river_step_size = 30.0f,  // within three grid points
            .river_max_steps = 400,  // max river point iterations
            .river_border_distance = 100,  // min allowed distance between a river and plate border 
            .river_distance_widt = 75,  // river blend distance between river and base terrain
            .river_source_proximity = 100,
            .river_lake_radius = 20, 
            .river_height_slope_drop = 0.0f,
            .river_blend_exponent = 0.75f,
            .river_minimum_drop = 1.0f,
            .river_path_distance_weight = 1.0f,
            .river_distance_field_power = 0.75f,
            .river_lake_surface_margin_distance = 1.0f,
            .river_lake_node_height_fade_distance = 1.0f,
            .river_height_blend_distance = 1.0f,
            .river_view_margin_fraction = 1.0f,
        }
    },

    // Calcana
    {
        WorldPreset::Calcana,
        {
            .world_name = "Calcana",

            .orbit_radius = 630000,
            .orbit_period_seconds = 3500,
            .rotation_period_seconds = 1200,

            .world_rotation_axis = Vector3D{0.2, 1.0, 0.0}.vectorNormalized(),

            .world_mantle_radius = 6288,
            .world_atmosphere_height = 400,
            .world_ocean_height = 60,
            .world_land_height = 300,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::PLRGA,
            .world_geology = WorldGeologyPreset::MarsLike,
            .world_climates = WorldClimatePreset::EarthLike,
            .world_lod = WorldLODPreset::Procedural,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.0f,
            .day_sky_color = {0.82f, 0.48f, 0.26f},  // Line slightly edited by Claude Code. (Entry 12) (redder Mars-like orange)
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = true,
            .has_ocean = false,
            
            // PLRGA Default Settings
            .plate_count = 20,
            .plate_jitter = 0.6f,
            .plate_scale = 0.00015f,
            .plate_reference_scale = 0.00015f,
            .plate_stretching = 0.2f,
            .plate_roughness = 5,
            .plate_border_shape = 0.0005f,
            // -
            .continents_fraction = 0.90f,
            .sea_level_fraction = 0.25f,
            // - 
            .continental_height = 0.2f,
            .oceanic_height = 0.0f,
            .oceanic_blend_width = 0.75f,
            .oceanic_blend_exponent = 3.0f,
            // -
            .land_amplitude = 1.0f,
            .land_width = 0.75f,
            .land_interior_skew = 2.0f,
            .land_border_skew = 4.0f,
            .land_coverage = 0.6f,
            // -
            .islands_amplitude = 0.35f,
            .islands_width = 0.1f,
            .islands_interior_skew = 6.0f,
            .islands_border_skew = 2.0f,
            .islands_coverage = 0.65f,
            // - 
            .mountains_amplitude = 1.0f,
            .mountains_width = 0.3f,
            .mountains_interior_skew = 2.0f,
            .mountains_border_skew = 2.0f,
            .mountains_coverage = 0.5f,
            // -
            .valley_amplitude = 0.25f,
            .valley_exponent = 1.5f,
            // - 
            .peaks_amplitude = 0.75f,
            .peaks_cell_scale = 0.0025f,
            .peaks_cell_shape = 0.47f,
            .peaks_exponent = 1.5f,
            // -
            .shadow_amplitude = 3.0f,
            // -
            .plateau_amplitude = 1.0f,
            .plateau_bridge_width = 0.3f,
            .plateau_closing_fade_width = 0.3f,
            // - 
            .base_terrain_land_scale = 1.0f,
            .base_terrain_mountains_scale = 1.0f,
            // -
            .river_grid_resolution = 400,
            .river_count = 300,
            .river_source_minimum_height = 80.0f,  // 50 cubes above sea level
            .river_step_size = 30.0f,  // within three grid points
            .river_max_steps = 400,  // max river point iterations
            .river_border_distance = 100,  // min allowed distance between a river and plate border 
            .river_distance_widt = 75,  // river blend distance between river and base terrain
            .river_source_proximity = 100,
            .river_lake_radius = 20, 
            .river_height_slope_drop = 0.0f,
            .river_blend_exponent = 0.75f,
            .river_minimum_drop = 1.0f,
            .river_path_distance_weight = 1.0f,
            .river_distance_field_power = 0.75f,
            .river_lake_surface_margin_distance = 1.0f,
            .river_lake_node_height_fade_distance = 1.0f,
            .river_height_blend_distance = 1.0f,
            .river_view_margin_fraction = 1.0f,
            
        }
    },

    // Aerth
    {
        WorldPreset::Aerth,
        {

            .world_name = "Aerth",

            .orbit_radius = 840000,
            .orbit_period_seconds = 14400,
            .rotation_period_seconds = 1200,

            .world_mantle_radius = 5000,
            .world_atmosphere_height = 300,
            .world_ocean_height = 70,
            .world_land_height = 200,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::PLRGA,
            .world_geology = WorldGeologyPreset::EarthLike,
            .world_climates = WorldClimatePreset::EarthLike,
            .world_lod = WorldLODPreset::Procedural,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.5f,
            .day_sky_color = {0.3f, 0.6f, 1.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = true,
            .has_ocean = true,
            .world_has_life = true,  // Line added by Claude Code. (Entry 11)
            
            // PLRGA Default Settings
            .plate_count = 20,
            .plate_jitter = 0.6f,
            .plate_scale = 0.00015f,
            .plate_reference_scale = 0.00015f,
            .plate_stretching = 0.2f,
            .plate_roughness = 5,
            .plate_border_shape = 0.0005f,
            // -
            .continents_fraction = 0.70f,
            .sea_level_fraction = 0.25f,
            // - 
            .continental_height = 0.2f,
            .oceanic_height = 0.0f,
            .oceanic_blend_width = 0.75f,
            .oceanic_blend_exponent = 3.0f,
            // -
            .land_amplitude = 1.0f,
            .land_width = 0.75f,
            .land_interior_skew = 2.0f,
            .land_border_skew = 4.0f,
            .land_coverage = 0.6f,
            // -
            .islands_amplitude = 0.35f,
            .islands_width = 0.1f,
            .islands_interior_skew = 6.0f,
            .islands_border_skew = 2.0f,
            .islands_coverage = 0.65f,
            // - 
            .mountains_amplitude = 1.0f,
            .mountains_width = 0.3f,
            .mountains_interior_skew = 2.0f,
            .mountains_border_skew = 2.0f,
            .mountains_coverage = 0.5f,
            // -
            .valley_amplitude = 0.25f,
            .valley_exponent = 1.5f,
            // - 
            .peaks_amplitude = 0.75f,
            .peaks_cell_scale = 0.0025f,
            .peaks_cell_shape = 0.47f,
            .peaks_exponent = 1.5f,
            // -
            .shadow_amplitude = 3.0f,
            // -
            .plateau_amplitude = 1.0f,
            .plateau_bridge_width = 0.3f,
            .plateau_closing_fade_width = 0.3f,
            // - 
            .base_terrain_land_scale = 1.0f,
            .base_terrain_mountains_scale = 1.0f,
            // -
            .river_grid_resolution = 400,
            .river_count = 300,
            .river_source_minimum_height = 80.0f,  // 50 cubes above sea level
            .river_step_size = 30.0f,  // within three grid points
            .river_max_steps = 400,  // max river point iterations
            .river_border_distance = 100,  // min allowed distance between a river and plate border 
            .river_distance_widt = 75,  // river blend distance between river and base terrain
            .river_source_proximity = 100,
            .river_lake_radius = 20, 
            .river_height_slope_drop = 0.0f,
            .river_blend_exponent = 0.75f,
            .river_minimum_drop = 1.0f,
            .river_path_distance_weight = 1.0f,
            .river_distance_field_power = 0.75f,
            .river_lake_surface_margin_distance = 1.0f,
            .river_lake_node_height_fade_distance = 1.0f,
            .river_height_blend_distance = 1.0f,
            .river_view_margin_fraction = 1.0f,
        }
    },

    // ArCaelum
    {
        WorldPreset::ArCaelum,
        {
            .world_name = "ArCaelum",

            .orbit_radius = 1080000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 1800,

            .world_mantle_radius = 1666,
            .world_atmosphere_height = 150,
            .world_ocean_height = 0,
            .world_land_height = 60,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::EuropaLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Europa,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,
            
        }
    },

    // Great Pladen
    {
        WorldPreset::Great_Pladen,
        {
            .world_name = "Great Pladen",

            .orbit_radius = 1440000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 2400,

            .world_rotation_axis = Vector3D{1.0, 1.0, 0.0}.vectorNormalized(),

            .world_mantle_radius = 20000,
            .world_atmosphere_height = 400,
            .world_ocean_height = 200,
            .world_land_height = 4,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::MoonLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Jupiter,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.8f, 0.8f, 0.8f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = true,
            .has_atmosphere = true,
            .has_ocean = true,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 3,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,
            
        }
    },

    // --- Moons: ---

    // Mael
    {
        WorldPreset::Mael,
        {
            .world_name = "Mael",

            .orbit_radius = 25000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 1800,

            .world_orbital_incline = 1000.0f,

            .world_mantle_radius = 800,
            .world_atmosphere_height = 150,
            .world_ocean_height = 0,
            .world_land_height = 60,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::MoonLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::TheMoon,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,   
        }
    },
    
    // Mons
    {
        WorldPreset::Mons,
        {
            .world_name = "Mons",

            .orbit_radius = 15000,
            .orbit_period_seconds = 1000,
            .rotation_period_seconds = 60,
            
            .world_orbital_incline = 5000.0f,

            .world_mantle_radius = 100,
            .world_atmosphere_height = 100,
            .world_ocean_height = 0,
            .world_land_height = 20,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::MoonLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::DwarfPlanet,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.04f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,   
        }
    },

    // Clu
    {
        WorldPreset::Clu,
        {
            .world_name = "Clu",

            .orbit_radius = 40000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 1800,

            .world_mantle_radius = 800,
            .world_atmosphere_height = 150,
            .world_ocean_height = 0,
            .world_land_height = 60,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::MoonLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::TheMoon,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,   
        }
    },

    // Steve
    {
        WorldPreset::Steve,
        {
            .world_name = "Steve",

            .world_orbital_incline = 1000.0f,

            .orbit_radius = 10000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 1800,

            .world_mantle_radius = 300,
            .world_atmosphere_height = 150,
            .world_ocean_height = 0,
            .world_land_height = 60,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::EuropaLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Europa,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,   
        }
    },

    // Lesser Pladen
    {
        WorldPreset::Lesser_Pladen,
        {
            .world_name = "Pladen Minor",

            .orbit_radius = 100000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 1800,

            .world_mantle_radius = 3000,
            .world_atmosphere_height = 200,
            .world_ocean_height = 0,
            .world_land_height = 60,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::EuropaLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Venus,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.8f, 0.8f, 1.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = true,
            .has_ocean = true,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,   
        }
    },

    // Pladen I
    {
        WorldPreset::PladenI,
        {
            .world_name = "Pladen I",

            .world_orbital_incline = 1000.0f,

            .orbit_radius = 55000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 1800,

            .world_mantle_radius = 800,
            .world_atmosphere_height = 150,
            .world_ocean_height = 0,
            .world_land_height = 60,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::Basic,
            .world_geology = WorldGeologyPreset::EuropaLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Europa,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,   
        }
    },

    // Pladen III
    {
        WorldPreset::PladenIII,
        {
            .world_name = "Pladen III",

            .world_orbital_incline = 5000.0f,

            .orbit_radius = 200000,
            .orbit_period_seconds = 2500,
            .rotation_period_seconds = 3000,

            .world_mantle_radius = 1000,
            .world_atmosphere_height = 150,
            .world_ocean_height = 0,
            .world_land_height = 60,
            .world_orbit_height = 100,
            // - 
            .world_generation = WorldGenerationPreset::PLRGA,
            .world_geology = WorldGeologyPreset::EuropaLike,
            .world_climates = WorldClimatePreset::MoonLike,
            .world_lod = WorldLODPreset::Europa,
            .world_ocean = WorldOceanPreset::SaltWater,
            // - 
            .beach_width = 0.2f,
            .day_sky_color = {0.0f, 0.0f, 0.0f},
            .night_sky_color = {0.0f, 0.0f, 0.0f},
            .wind_band_count = 2,
            // -
            .has_rings = false,
            .has_atmosphere = false,
            .has_ocean = false,
            
            // Basic Default Settings
            .basic_scale = 0.01f,
            .basic_octaves = 5,
            .basic_warp_scale = 0.2f,
            .basic_warp_strength = 30.0f,   
        }
    },

};
*/
