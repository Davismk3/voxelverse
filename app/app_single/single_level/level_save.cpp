#include "level_save.hpp"

// Save Format Version: written first in every save; bump it whenever the layout of the save file changes, so old files are rejected instead of misread.
constexpr std::uint32_t SAVE_FORMAT_VERSION = 2;

void writeData(std::ostream& out, const std::string& value) {
    const std::uint64_t size = static_cast<std::uint64_t>(value.size());
    writeData(out, size);
    out.write(value.data(), static_cast<std::streamsize>(size));

    if (!out) throw std::runtime_error("Failed to write string data");
}

void readData(std::istream& in, std::string& value) {
    std::uint64_t size;
    readData(in, size);

    if (size > DATA_MAX_ELEMENTS) throw std::runtime_error("Invalid string size");

    value.resize(static_cast<std::size_t>(size));
    in.read(value.data(), static_cast<std::streamsize>(size));

    if (!in) throw std::runtime_error("Failed to read string data");
}

void writeData(std::ostream& out, const ChunkId& chunk) {
    writeData(out, chunk.value);
}

void readData(std::istream& in, ChunkId& chunk) {
    readData(in, chunk.value);
}

void writeData(std::ostream& out, const ChunkStructurePositionData& it) {
    writeData(out, it.structure_count);
    writeData(out, it.structures_chunk_positions);
    writeData(out, it.structures_ids);
}

void readData(std::istream& in, ChunkStructurePositionData& it) {
    readData(in, it.structure_count);
    readData(in, it.structures_chunk_positions);
    readData(in, it.structures_ids);
}

void writeData(std::ostream& out, const CubeState& cube) {
    writeData(out, cube.cube_id);
    writeData(out, cube.data);
}

void readData(std::istream& in, CubeState& cube) {
    readData(in, cube.cube_id);
    readData(in, cube.data);
}

void writeData(std::ostream& out, const ChunkAllCubeStates& chunk) {
    writeData(out, chunk.unique_data);
}

void readData(std::istream& in, ChunkAllCubeStates& chunk) {
    readData(in, chunk.unique_data);
}

// World Parameters: every field of a world's parameters, written in declaration order. When adding a field to any of these structs, add it here too and bump SAVE_FORMAT_VERSION.

void writeData(std::ostream& out, const MaterialParameters& parameters) {
    writeData(out, parameters.air);
    writeData(out, parameters.air_other);
    writeData(out, parameters.mantle);
    writeData(out, parameters.core);
    writeData(out, parameters.soil_layer_max_width_cubes);
    writeData(out, parameters.soil_layer_min_width_cubes);
    writeData(out, parameters.soil_1);
    writeData(out, parameters.soil_3);
    writeData(out, parameters.soil_2);
    writeData(out, parameters.soil_4);
    writeData(out, parameters.soil_intermediate_1);
    writeData(out, parameters.soil_intermediate_2);
    writeData(out, parameters.stone_slope_threshold_1);
    writeData(out, parameters.stone_slope_threshold_2);
    writeData(out, parameters.complementary_stone_frequency);
    writeData(out, parameters.stone_layer_max_width_cubes);
    writeData(out, parameters.stone_layer_min_width_cubes);
    writeData(out, parameters.stone_1);
    writeData(out, parameters.stone_1_complement);
    writeData(out, parameters.stone_3);
    writeData(out, parameters.stone_2_complement);
    writeData(out, parameters.stone_2);
    writeData(out, parameters.stone_3_complement);
    writeData(out, parameters.stone_4);
    writeData(out, parameters.stone_4_complement);
    writeData(out, parameters.stone_deep_1);
    writeData(out, parameters.stone_deep_2);
    writeData(out, parameters.use_soil_slope_gradient);
    writeData(out, parameters.soil_slope_threshold_1);
    writeData(out, parameters.soil_slope_threshold_2);
    writeData(out, parameters.soil_slope_1);
    writeData(out, parameters.soil_slope_2);
    writeData(out, parameters.polar_latitude_edge);
    writeData(out, parameters.polar_altitude_edge);
    writeData(out, parameters.use_soil_polar);
    writeData(out, parameters.soil_polar_1);
    writeData(out, parameters.soil_polar_2);
    writeData(out, parameters.use_stone_polar);
    writeData(out, parameters.stone_polar_1);
    writeData(out, parameters.stone_polar_2);
    writeData(out, parameters.use_cover_polar);
    writeData(out, parameters.cover_polar_latitude_edge);
    writeData(out, parameters.cover_polar_1);
    writeData(out, parameters.use_soil_rain_shadow);
    writeData(out, parameters.soil_rain_shadow_1);
    writeData(out, parameters.soil_rain_shadow_2);
    writeData(out, parameters.use_stone_rain_shadow);
    writeData(out, parameters.stone_rain_shadow);
    writeData(out, parameters.stone_rain_shadow_complement);
    writeData(out, parameters.use_ocean);
    writeData(out, parameters.use_stone_ocean_in_wet_climates);
    writeData(out, parameters.beach_width);
    writeData(out, parameters.liquid_ocean);
    writeData(out, parameters.liquid_river);
    writeData(out, parameters.liquid_frozen);
    writeData(out, parameters.soil_ocean_1);
    writeData(out, parameters.soil_ocean_2);
    writeData(out, parameters.stone_ocean_1);
    writeData(out, parameters.stone_ocean_1_complement);
    writeData(out, parameters.stone_ocean_2);
    writeData(out, parameters.stone_ocean_2_complement);
    writeData(out, parameters.has_asteroids);
    writeData(out, parameters.asteroid_1);
    writeData(out, parameters.asteroid_1_frequency);
    writeData(out, parameters.asteroid_2);
    writeData(out, parameters.asteroid_2_frequency);
    writeData(out, parameters.has_rocks);
    writeData(out, parameters.rock_frequency);
    writeData(out, parameters.has_shells);
    writeData(out, parameters.shell_frequency);
}

void readData(std::istream& in, MaterialParameters& parameters) {
    readData(in, parameters.air);
    readData(in, parameters.air_other);
    readData(in, parameters.mantle);
    readData(in, parameters.core);
    readData(in, parameters.soil_layer_max_width_cubes);
    readData(in, parameters.soil_layer_min_width_cubes);
    readData(in, parameters.soil_1);
    readData(in, parameters.soil_3);
    readData(in, parameters.soil_2);
    readData(in, parameters.soil_4);
    readData(in, parameters.soil_intermediate_1);
    readData(in, parameters.soil_intermediate_2);
    readData(in, parameters.stone_slope_threshold_1);
    readData(in, parameters.stone_slope_threshold_2);
    readData(in, parameters.complementary_stone_frequency);
    readData(in, parameters.stone_layer_max_width_cubes);
    readData(in, parameters.stone_layer_min_width_cubes);
    readData(in, parameters.stone_1);
    readData(in, parameters.stone_1_complement);
    readData(in, parameters.stone_3);
    readData(in, parameters.stone_2_complement);
    readData(in, parameters.stone_2);
    readData(in, parameters.stone_3_complement);
    readData(in, parameters.stone_4);
    readData(in, parameters.stone_4_complement);
    readData(in, parameters.stone_deep_1);
    readData(in, parameters.stone_deep_2);
    readData(in, parameters.use_soil_slope_gradient);
    readData(in, parameters.soil_slope_threshold_1);
    readData(in, parameters.soil_slope_threshold_2);
    readData(in, parameters.soil_slope_1);
    readData(in, parameters.soil_slope_2);
    readData(in, parameters.polar_latitude_edge);
    readData(in, parameters.polar_altitude_edge);
    readData(in, parameters.use_soil_polar);
    readData(in, parameters.soil_polar_1);
    readData(in, parameters.soil_polar_2);
    readData(in, parameters.use_stone_polar);
    readData(in, parameters.stone_polar_1);
    readData(in, parameters.stone_polar_2);
    readData(in, parameters.use_cover_polar);
    readData(in, parameters.cover_polar_latitude_edge);
    readData(in, parameters.cover_polar_1);
    readData(in, parameters.use_soil_rain_shadow);
    readData(in, parameters.soil_rain_shadow_1);
    readData(in, parameters.soil_rain_shadow_2);
    readData(in, parameters.use_stone_rain_shadow);
    readData(in, parameters.stone_rain_shadow);
    readData(in, parameters.stone_rain_shadow_complement);
    readData(in, parameters.use_ocean);
    readData(in, parameters.use_stone_ocean_in_wet_climates);
    readData(in, parameters.beach_width);
    readData(in, parameters.liquid_ocean);
    readData(in, parameters.liquid_river);
    readData(in, parameters.liquid_frozen);
    readData(in, parameters.soil_ocean_1);
    readData(in, parameters.soil_ocean_2);
    readData(in, parameters.stone_ocean_1);
    readData(in, parameters.stone_ocean_1_complement);
    readData(in, parameters.stone_ocean_2);
    readData(in, parameters.stone_ocean_2_complement);
    readData(in, parameters.has_asteroids);
    readData(in, parameters.asteroid_1);
    readData(in, parameters.asteroid_1_frequency);
    readData(in, parameters.asteroid_2);
    readData(in, parameters.asteroid_2_frequency);
    readData(in, parameters.has_rocks);
    readData(in, parameters.rock_frequency);
    readData(in, parameters.has_shells);
    readData(in, parameters.shell_frequency);
}

void writeData(std::ostream& out, const ErosionParameters& parameters) {
    writeData(out, parameters.cell_shape);
    writeData(out, parameters.ridge_size);
    writeData(out, parameters.ridge_amp);
    writeData(out, parameters.ridge_layers);
    writeData(out, parameters.gully_weight);
    writeData(out, parameters.follow);
    writeData(out, parameters.inland_width);
    writeData(out, parameters.slope_blend);
    writeData(out, parameters.ridge_persist);
    writeData(out, parameters.ridge_lacun);
}

void readData(std::istream& in, ErosionParameters& parameters) {
    readData(in, parameters.cell_shape);
    readData(in, parameters.ridge_size);
    readData(in, parameters.ridge_amp);
    readData(in, parameters.ridge_layers);
    readData(in, parameters.gully_weight);
    readData(in, parameters.follow);
    readData(in, parameters.inland_width);
    readData(in, parameters.slope_blend);
    readData(in, parameters.ridge_persist);
    readData(in, parameters.ridge_lacun);
}

void writeData(std::ostream& out, const ContinentsParameters& parameters) {
    writeData(out, parameters.continents_fraction);
    writeData(out, parameters.sea_level_fraction);
    writeData(out, parameters.continental_height);
    writeData(out, parameters.oceanic_height);
    writeData(out, parameters.oceanic_blend_width);
    writeData(out, parameters.oceanic_blend_exponent);
    writeData(out, parameters.land_amplitude);
    writeData(out, parameters.land_width);
    writeData(out, parameters.land_interior_skew);
    writeData(out, parameters.land_border_skew);
    writeData(out, parameters.land_coverage);
    writeData(out, parameters.islands_amplitude);
    writeData(out, parameters.islands_width);
    writeData(out, parameters.islands_interior_skew);
    writeData(out, parameters.islands_border_skew);
    writeData(out, parameters.islands_coverage);
    writeData(out, parameters.mountains_amplitude);
    writeData(out, parameters.mountains_width);
    writeData(out, parameters.mountains_interior_skew);
    writeData(out, parameters.mountains_border_skew);
    writeData(out, parameters.mountains_coverage);
    writeData(out, parameters.valley_amplitude);
    writeData(out, parameters.valley_exponent);
    writeData(out, parameters.peaks_amplitude);
    writeData(out, parameters.peaks_cell_scale);
    writeData(out, parameters.peaks_cell_shape);
    writeData(out, parameters.peaks_exponent);
    writeData(out, parameters.shadow_amplitude);
    writeData(out, parameters.plateau_amplitude);
    writeData(out, parameters.plateau_bridge_width);
    writeData(out, parameters.plateau_closing_fade_width);
    writeData(out, parameters.base_terrain_land_scale);
    writeData(out, parameters.base_terrain_mountains_scale);
}

void readData(std::istream& in, ContinentsParameters& parameters) {
    readData(in, parameters.continents_fraction);
    readData(in, parameters.sea_level_fraction);
    readData(in, parameters.continental_height);
    readData(in, parameters.oceanic_height);
    readData(in, parameters.oceanic_blend_width);
    readData(in, parameters.oceanic_blend_exponent);
    readData(in, parameters.land_amplitude);
    readData(in, parameters.land_width);
    readData(in, parameters.land_interior_skew);
    readData(in, parameters.land_border_skew);
    readData(in, parameters.land_coverage);
    readData(in, parameters.islands_amplitude);
    readData(in, parameters.islands_width);
    readData(in, parameters.islands_interior_skew);
    readData(in, parameters.islands_border_skew);
    readData(in, parameters.islands_coverage);
    readData(in, parameters.mountains_amplitude);
    readData(in, parameters.mountains_width);
    readData(in, parameters.mountains_interior_skew);
    readData(in, parameters.mountains_border_skew);
    readData(in, parameters.mountains_coverage);
    readData(in, parameters.valley_amplitude);
    readData(in, parameters.valley_exponent);
    readData(in, parameters.peaks_amplitude);
    readData(in, parameters.peaks_cell_scale);
    readData(in, parameters.peaks_cell_shape);
    readData(in, parameters.peaks_exponent);
    readData(in, parameters.shadow_amplitude);
    readData(in, parameters.plateau_amplitude);
    readData(in, parameters.plateau_bridge_width);
    readData(in, parameters.plateau_closing_fade_width);
    readData(in, parameters.base_terrain_land_scale);
    readData(in, parameters.base_terrain_mountains_scale);
}

void writeData(std::ostream& out, const PlateParameters& parameters) {
    writeData(out, parameters.plate_count);
    writeData(out, parameters.plate_jitter);
    writeData(out, parameters.plate_scale);
    writeData(out, parameters.plate_reference_scale);
    writeData(out, parameters.plate_stretching);
    writeData(out, parameters.plate_roughness);
    writeData(out, parameters.plate_border_shape);
    writeData(out, parameters.plate_grid_resolution);
}

void readData(std::istream& in, PlateParameters& parameters) {
    readData(in, parameters.plate_count);
    readData(in, parameters.plate_jitter);
    readData(in, parameters.plate_scale);
    readData(in, parameters.plate_reference_scale);
    readData(in, parameters.plate_stretching);
    readData(in, parameters.plate_roughness);
    readData(in, parameters.plate_border_shape);
    readData(in, parameters.plate_grid_resolution);
}

void writeData(std::ostream& out, const RiversParameters& parameters) {
    writeData(out, parameters.require_wet_climate);
    writeData(out, parameters.river_count);
    writeData(out, parameters.river_source_minimum_height);
    writeData(out, parameters.river_step_size);
    writeData(out, parameters.river_max_steps);
    writeData(out, parameters.river_border_distance);
    writeData(out, parameters.river_distance_widt);
    writeData(out, parameters.river_source_proximity);
    writeData(out, parameters.river_lake_radius);
    writeData(out, parameters.river_height_slope_drop);
    writeData(out, parameters.river_blend_exponent);
    writeData(out, parameters.river_minimum_drop);
    writeData(out, parameters.river_path_distance_weight);
    writeData(out, parameters.river_distance_field_power);
    writeData(out, parameters.river_lake_surface_margin_distance);
    writeData(out, parameters.river_lake_node_height_fade_distance);
    writeData(out, parameters.river_height_blend_distance);
    writeData(out, parameters.river_view_margin_fraction);
}

void readData(std::istream& in, RiversParameters& parameters) {
    readData(in, parameters.require_wet_climate);
    readData(in, parameters.river_count);
    readData(in, parameters.river_source_minimum_height);
    readData(in, parameters.river_step_size);
    readData(in, parameters.river_max_steps);
    readData(in, parameters.river_border_distance);
    readData(in, parameters.river_distance_widt);
    readData(in, parameters.river_source_proximity);
    readData(in, parameters.river_lake_radius);
    readData(in, parameters.river_height_slope_drop);
    readData(in, parameters.river_blend_exponent);
    readData(in, parameters.river_minimum_drop);
    readData(in, parameters.river_path_distance_weight);
    readData(in, parameters.river_distance_field_power);
    readData(in, parameters.river_lake_surface_margin_distance);
    readData(in, parameters.river_lake_node_height_fade_distance);
    readData(in, parameters.river_height_blend_distance);
    readData(in, parameters.river_view_margin_fraction);
}

void writeData(std::ostream& out, const CratersParameters& parameters) {
    writeData(out, parameters.skew_to_smaller);
    writeData(out, parameters.crater_count);
    writeData(out, parameters.max_radius);
    writeData(out, parameters.min_radius);
    writeData(out, parameters.max_depth);
    writeData(out, parameters.min_depth);
    writeData(out, parameters.max_ridge);
    writeData(out, parameters.min_ridge);
}

void readData(std::istream& in, CratersParameters& parameters) {
    readData(in, parameters.skew_to_smaller);
    readData(in, parameters.crater_count);
    readData(in, parameters.max_radius);
    readData(in, parameters.min_radius);
    readData(in, parameters.max_depth);
    readData(in, parameters.min_depth);
    readData(in, parameters.max_ridge);
    readData(in, parameters.min_ridge);
}

void writeData(std::ostream& out, const BasicParameters& parameters) {
    writeData(out, parameters.basic_scale);
    writeData(out, parameters.basic_octaves);
    writeData(out, parameters.basic_warp_scale);
    writeData(out, parameters.basic_warp_strength);
}

void readData(std::istream& in, BasicParameters& parameters) {
    readData(in, parameters.basic_scale);
    readData(in, parameters.basic_octaves);
    readData(in, parameters.basic_warp_scale);
    readData(in, parameters.basic_warp_strength);
}

void writeData(std::ostream& out, const ClimateParameters& parameters) {
    writeData(out, parameters.climate_set);
    writeData(out, parameters.wind_band_count);
    writeData(out, parameters.temperature_skew);
    writeData(out, parameters.altitude_skew);
    writeData(out, parameters.seasonality_skew);
    writeData(out, parameters.precipitation_skew);
    writeData(out, parameters.radiation_skew);
}

void readData(std::istream& in, ClimateParameters& parameters) {
    readData(in, parameters.climate_set);
    readData(in, parameters.wind_band_count);
    readData(in, parameters.temperature_skew);
    readData(in, parameters.altitude_skew);
    readData(in, parameters.seasonality_skew);
    readData(in, parameters.precipitation_skew);
    readData(in, parameters.radiation_skew);
}

void writeData(std::ostream& out, const RandomParameters& parameters) {
    writeData(out, parameters.threshold_1);
    writeData(out, parameters.threshold_2);
    writeData(out, parameters.octaves_1);
    writeData(out, parameters.octaves_2);
    writeData(out, parameters.octaves_3);
    writeData(out, parameters.scale_1);
    writeData(out, parameters.scale_2);
    writeData(out, parameters.scale_3);
}

void readData(std::istream& in, RandomParameters& parameters) {
    readData(in, parameters.threshold_1);
    readData(in, parameters.threshold_2);
    readData(in, parameters.octaves_1);
    readData(in, parameters.octaves_2);
    readData(in, parameters.octaves_3);
    readData(in, parameters.scale_1);
    readData(in, parameters.scale_2);
    readData(in, parameters.scale_3);
}

void writeData(std::ostream& out, const WorldParameters& parameters) {
    writeData(out, parameters.name);
    writeData(out, parameters.seed);
    writeData(out, parameters.orbits_this_world);
    writeData(out, parameters.orbit_world_index);
    writeData(out, parameters.orbit_radius_cubes);
    writeData(out, parameters.orbit_period_seconds);
    writeData(out, parameters.orbit_tilt_radians);
    writeData(out, parameters.rotation_period_seconds);
    writeData(out, parameters.rotation_tilt_radians);
    writeData(out, parameters.tidally_locked);
    writeData(out, parameters.sunset_step_size);
    writeData(out, parameters.sunset_degrees);
    writeData(out, parameters.mantle_radius_cubes);
    writeData(out, parameters.atmosphere_height_cubes);
    writeData(out, parameters.ocean_height_cubes);
    writeData(out, parameters.land_height_cubes);
    writeData(out, parameters.orbit_height_cubes);
    writeData(out, parameters.has_rings);
    writeData(out, parameters.has_clouds);
    writeData(out, parameters.has_atmosphere);
    writeData(out, parameters.atmosphere_thickness);
    writeData(out, parameters.light_emission_level);
    writeData(out, parameters.lod);
    writeData(out, parameters.atmosphere);
    writeData(out, parameters.day_sky_color);
    writeData(out, parameters.twilight_sky_color);
    writeData(out, parameters.night_sky_color);
    writeData(out, parameters.natural_lighting_color);
    writeData(out, parameters.atmosphere_lod_color);
    writeData(out, parameters.lod_tint);
    writeData(out, parameters.polar_lighting);
    writeData(out, parameters.polar_lighting_altitude_fraction);
    writeData(out, parameters.sun_opacity_in_sky);
    writeData(out, parameters.object_opacity_in_sky_day);
    writeData(out, parameters.object_opacity_in_sky_night);
    writeData(out, parameters.use_custom_heightmap);
    writeData(out, parameters.use_expensive_slope_calculation);
    writeData(out, parameters.use_erosion);
    writeData(out, parameters.use_continents);
    writeData(out, parameters.use_rivers);
    writeData(out, parameters.use_craters);
    writeData(out, parameters.has_underground_ocean);
    writeData(out, parameters.use_additional_noise);
    writeData(out, parameters.additional_noise_amplitude);
    writeData(out, parameters.beach_width);
    writeData(out, parameters.world_life);
    writeData(out, parameters.world_materials);
    writeData(out, parameters.basic_terrain_parameters);
    writeData(out, parameters.climate_parameters);
    writeData(out, parameters.erosion_parameters);
    writeData(out, parameters.continent_parameters);
    writeData(out, parameters.plate_parameters);
    writeData(out, parameters.river_parameters);
    writeData(out, parameters.crater_parameters);
    writeData(out, parameters.random_parameters);
}

void readData(std::istream& in, WorldParameters& parameters) {
    readData(in, parameters.name);
    readData(in, parameters.seed);
    readData(in, parameters.orbits_this_world);
    readData(in, parameters.orbit_world_index);
    readData(in, parameters.orbit_radius_cubes);
    readData(in, parameters.orbit_period_seconds);
    readData(in, parameters.orbit_tilt_radians);
    readData(in, parameters.rotation_period_seconds);
    readData(in, parameters.rotation_tilt_radians);
    readData(in, parameters.tidally_locked);
    readData(in, parameters.sunset_step_size);
    readData(in, parameters.sunset_degrees);
    readData(in, parameters.mantle_radius_cubes);
    readData(in, parameters.atmosphere_height_cubes);
    readData(in, parameters.ocean_height_cubes);
    readData(in, parameters.land_height_cubes);
    readData(in, parameters.orbit_height_cubes);
    readData(in, parameters.has_rings);
    readData(in, parameters.has_clouds);
    readData(in, parameters.has_atmosphere);
    readData(in, parameters.atmosphere_thickness);
    readData(in, parameters.light_emission_level);
    readData(in, parameters.lod);
    readData(in, parameters.atmosphere);
    readData(in, parameters.day_sky_color);
    readData(in, parameters.twilight_sky_color);
    readData(in, parameters.night_sky_color);
    readData(in, parameters.natural_lighting_color);
    readData(in, parameters.atmosphere_lod_color);
    readData(in, parameters.lod_tint);
    readData(in, parameters.polar_lighting);
    readData(in, parameters.polar_lighting_altitude_fraction);
    readData(in, parameters.sun_opacity_in_sky);
    readData(in, parameters.object_opacity_in_sky_day);
    readData(in, parameters.object_opacity_in_sky_night);
    readData(in, parameters.use_custom_heightmap);
    readData(in, parameters.use_expensive_slope_calculation);
    readData(in, parameters.use_erosion);
    readData(in, parameters.use_continents);
    readData(in, parameters.use_rivers);
    readData(in, parameters.use_craters);
    readData(in, parameters.has_underground_ocean);
    readData(in, parameters.use_additional_noise);
    readData(in, parameters.additional_noise_amplitude);
    readData(in, parameters.beach_width);
    readData(in, parameters.world_life);
    readData(in, parameters.world_materials);
    readData(in, parameters.basic_terrain_parameters);
    readData(in, parameters.climate_parameters);
    readData(in, parameters.erosion_parameters);
    readData(in, parameters.continent_parameters);
    readData(in, parameters.plate_parameters);
    readData(in, parameters.river_parameters);
    readData(in, parameters.crater_parameters);
    readData(in, parameters.random_parameters);
}

void writeData(std::ostream& out, const World& world) {
    // World State
    /* writeData(out, world.world_parameters.seed); */  // Line removed by Claude Code. (Entry 32) (moved to the level header)
    writeData(out, world.world_state.world_level_position);
    writeData(out, world.world_state.world_rotation_radians);
    writeData(out, world.world_state.world_orbit_radians);
    writeData(out, world.world_state.current_world_season);
    std::uint64_t edited_chunk_count = 0;
    for (const ChunkId& chunk : world.world_state.edited_chunks_set) {
        if (world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk) != world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {
            ++edited_chunk_count;
        }
    }
    writeData(out, edited_chunk_count);
    for (const ChunkId& chunk : world.world_state.edited_chunks_set) {
        auto chunk_it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk);
        if (chunk_it == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) continue;
        writeData(out, chunk_it->first);
        writeData(out, chunk_it->second);
    }
}

void readData(std::istream& in, World& world) {
    // World State
    /* readData(in, world.world_parameters.seed); */  // Line removed by Claude Code. (Entry 32) (moved to the level header)
    readData(in, world.world_state.world_level_position);
    readData(in, world.world_state.world_rotation_radians);
    readData(in, world.world_state.world_orbit_radians);
    readData(in, world.world_state.current_world_season);
    readData(in, world.world_state.ChunkId_To_ChunkAllCubeStates_Map);
    world.world_state.edited_chunks_set.clear();
    for (const auto& [chunk, data] : world.world_state.ChunkId_To_ChunkAllCubeStates_Map) {
        world.world_state.edited_chunks_set.insert(chunk);
        world.world_state.decorated_chunks_set.insert(chunk);
    }
}

void writeData(std::ostream& out, const Level& level) {

    // Level Header: read by loadLevelHeader before the worlds are built
    writeData(out, SAVE_FORMAT_VERSION);
    writeData(out, level.level_parameters.level_preset);
    writeData(out, static_cast<std::uint64_t>(level.level_worlds.size()));
    for (const World& world : level.level_worlds) writeData(out, world.world_parameters);

    writeData(out, level.level_state.saved_player_position);
    writeData(out, level.level_parameters.uses_slopes);

    // Level State
    for (int i = 0; i < level.level_worlds.size(); i++) {
        writeData(out, level.level_worlds[i]);
    }
}

void readData(std::istream& in, Level& level) {

    // Level Header: already applied by loadLevelHeader in startLevel, read here only to move past it
    std::uint32_t save_format_version = 0;
    readData(in, save_format_version);
    if (save_format_version != SAVE_FORMAT_VERSION) throw std::runtime_error("Save file was made by a different version of the game");
    readData(in, level.level_parameters.level_preset);
    std::uint64_t header_world_count = 0;
    readData(in, header_world_count);
    if (header_world_count != level.level_worlds.size()) throw std::runtime_error("Save file world count does not match the level");
    for (std::uint64_t i = 0; i < header_world_count; ++i) {
        WorldParameters saved_world_parameters;
        readData(in, saved_world_parameters);
    }

    readData(in, level.level_state.saved_player_position);
    readData(in, level.level_parameters.uses_slopes);

    // Level State
    for (int i = 0; i < level.level_worlds.size(); i++) {
        readData(in, level.level_worlds[i]);
    }
}

void saveLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data) {
    ensureDirectoryExists();

    const std::filesystem::path path = pathLevel(r_level.level_parameters.level_name);
    std::ofstream file(path, std::ios::binary | std::ios::trunc);

    if (!file) throw std::runtime_error("Failed to create save file: " + path.string());

    r_level.level_state.saved_player_position = r_player.player_state.player_level_position;
    r_level.level_parameters.uses_slopes = g_screen_data.generate_slopes;
    writeData(file, r_level);
}

void loadLevel(Level& r_level, Player& r_player, GlobalScreenData& g_screen_data) {
    const std::filesystem::path path = pathLevel(r_level.level_parameters.level_name);
    std::ifstream file(path, std::ios::binary);

    if (!file) throw std::runtime_error("Failed to open save file: " + path.string());

    readData(file, r_level);
    r_player.player_state.player_level_position = r_level.level_state.saved_player_position;
    g_screen_data.generate_slopes = r_level.level_parameters.uses_slopes;
}

void loadLevelHeader(const std::string& level_name, LevelPreset& r_level_preset, std::vector<WorldParameters>& r_world_parameters) {
    const std::filesystem::path path = pathLevel(level_name);
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error("Failed to open save file: " + path.string());

    std::uint32_t save_format_version = 0;
    readData(file, save_format_version);
    if (save_format_version != SAVE_FORMAT_VERSION) throw std::runtime_error("Save file was made by a different version of the game");

    readData(file, r_level_preset);
    std::uint64_t world_count = 0;
    readData(file, world_count);
    if (world_count > DATA_MAX_ELEMENTS) throw std::runtime_error("Invalid world count");
    r_world_parameters.resize(static_cast<std::size_t>(world_count));
    for (WorldParameters& world_parameters : r_world_parameters) readData(file, world_parameters);
}
