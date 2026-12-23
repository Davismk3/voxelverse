// Custom Level: reads the player-editable custom level JSON file into WorldParameters.
// File written by Claude Code (Entry 48). The per-struct field functions below are generated from the
// struct declarations in world_parameters.hpp: when a field is added there, add it here in both functions.

#include "level_custom.hpp"

#define JSON_DISABLE_ENUM_SERIALIZATION 1  // enums are read and written by name below, not as numbers
#include "../../app_vendor/nlohmann/json.hpp"

#define MAGIC_ENUM_RANGE_MIN 0
#define MAGIC_ENUM_RANGE_MAX 512  // CubeId has more than magic_enum's default 128 values
#include "../../app_vendor/magic_enum/magic_enum.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

using CustomJson = nlohmann::ordered_json;

// --- Enums: written and read by name ("Basalt"); "CubeId::Basalt" is accepted too ---

#define CUSTOM_LEVEL_ENUM_JSON(EnumType) \
    inline void to_json(CustomJson& j, const EnumType& value) { j = std::string(magic_enum::enum_name(value)); } \
    inline void from_json(const CustomJson& j, EnumType& value) { \
        if (!j.is_string()) throw std::runtime_error("expected a " #EnumType " name in quotes, e.g. \"" + std::string(magic_enum::enum_name(EnumType{})) + "\""); \
        std::string name = j.get<std::string>(); \
        std::size_t scope = name.rfind("::"); \
        if (scope != std::string::npos) name = name.substr(scope + 2); \
        std::optional<EnumType> parsed = magic_enum::enum_cast<EnumType>(name); \
        if (!parsed) throw std::runtime_error("\"" + j.get<std::string>() + "\" is not a " #EnumType " (see the Options list at the top of the file)"); \
        value = *parsed; \
    }

CUSTOM_LEVEL_ENUM_JSON(CubeId)
CUSTOM_LEVEL_ENUM_JSON(WorldLOD)
CUSTOM_LEVEL_ENUM_JSON(ClimateSet)
CUSTOM_LEVEL_ENUM_JSON(PolarLightingParameter)
CUSTOM_LEVEL_ENUM_JSON(LifeParameter)

// --- Vector3F: written and read as [x, y, z] ---

inline void to_json(CustomJson& j, const Vector3F& value) { j = CustomJson::array({value.x, value.y, value.z}); }
inline void from_json(const CustomJson& j, Vector3F& value) {
    if (!j.is_array() || j.size() != 3) throw std::runtime_error("expected a list of 3 numbers, e.g. [1.0, 0.5, 0.0]");
    value = {j[0].get<float>(), j[1].get<float>(), j[2].get<float>()};
}

namespace {

    // Shortest Float: the shortest decimal that reads back as the same float, so 0.15f is written as 0.15 rather than 0.15000000596046448
    double shortestFloat(float value) {
        char buffer[32];
        for (int digits = 1; digits <= 9; ++digits) {
            std::snprintf(buffer, sizeof(buffer), "%.*g", digits, double(value));
            if (float(std::strtod(buffer, nullptr)) == value) break;
        }
        return std::strtod(buffer, nullptr);
    }

    template <typename T> void writeField(CustomJson& j, const char* key, const T& value) { j[key] = value; }
    void writeField(CustomJson& j, const char* key, const float& value) { j[key] = shortestFloat(value); }

    // Read Field: missing fields keep their defaults; errors are prefixed with the field name so nested errors read like "world_materials.soil_1: ..."
    template <typename T> void readField(const CustomJson& j, const char* key, T& value) {
        auto it = j.find(key);
        if (it == j.end()) return;
        try { it->get_to(value); }
        catch (const std::exception& e) {
            std::string message = e.what();
            if (message.rfind("[json.exception", 0) == 0) message = message.substr(message.find(']') + 2);
            throw std::runtime_error(std::string(key) + (message.find(':') != std::string::npos && message.find(' ') > message.find(':') ? "." : ": ") + message);
        }
    }
}

// --- Parameter structs (generated from world_parameters.hpp, in declaration order) ---

void to_json(CustomJson& j, const MaterialParameters& parameters);
void from_json(const CustomJson& j, MaterialParameters& parameters);

void to_json(CustomJson& j, const ErosionParameters& parameters);
void from_json(const CustomJson& j, ErosionParameters& parameters);

void to_json(CustomJson& j, const ContinentsParameters& parameters);
void from_json(const CustomJson& j, ContinentsParameters& parameters);

void to_json(CustomJson& j, const PlateParameters& parameters);
void from_json(const CustomJson& j, PlateParameters& parameters);

void to_json(CustomJson& j, const RiversParameters& parameters);
void from_json(const CustomJson& j, RiversParameters& parameters);

void to_json(CustomJson& j, const CratersParameters& parameters);
void from_json(const CustomJson& j, CratersParameters& parameters);

void to_json(CustomJson& j, const BasicParameters& parameters);
void from_json(const CustomJson& j, BasicParameters& parameters);

void to_json(CustomJson& j, const ClimateParameters& parameters);
void from_json(const CustomJson& j, ClimateParameters& parameters);

void to_json(CustomJson& j, const RandomParameters& parameters);
void from_json(const CustomJson& j, RandomParameters& parameters);

void to_json(CustomJson& j, const WorldParameters& parameters);
void from_json(const CustomJson& j, WorldParameters& parameters);

void to_json(CustomJson& j, const MaterialParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "air", parameters.air);
    writeField(j, "air_other", parameters.air_other);
    writeField(j, "mantle", parameters.mantle);
    writeField(j, "core", parameters.core);
    writeField(j, "soil_layer_max_width_cubes", parameters.soil_layer_max_width_cubes);
    writeField(j, "soil_layer_min_width_cubes", parameters.soil_layer_min_width_cubes);
    writeField(j, "soil_1", parameters.soil_1);
    writeField(j, "soil_3", parameters.soil_3);
    writeField(j, "soil_2", parameters.soil_2);
    writeField(j, "soil_4", parameters.soil_4);
    writeField(j, "soil_intermediate_1", parameters.soil_intermediate_1);
    writeField(j, "soil_intermediate_2", parameters.soil_intermediate_2);
    writeField(j, "stone_slope_threshold_1", parameters.stone_slope_threshold_1);
    writeField(j, "stone_slope_threshold_2", parameters.stone_slope_threshold_2);
    writeField(j, "complementary_stone_frequency", parameters.complementary_stone_frequency);
    writeField(j, "stone_layer_max_width_cubes", parameters.stone_layer_max_width_cubes);
    writeField(j, "stone_layer_min_width_cubes", parameters.stone_layer_min_width_cubes);
    writeField(j, "stone_1", parameters.stone_1);
    writeField(j, "stone_1_complement", parameters.stone_1_complement);
    writeField(j, "stone_3", parameters.stone_3);
    writeField(j, "stone_2_complement", parameters.stone_2_complement);
    writeField(j, "stone_2", parameters.stone_2);
    writeField(j, "stone_3_complement", parameters.stone_3_complement);
    writeField(j, "stone_4", parameters.stone_4);
    writeField(j, "stone_4_complement", parameters.stone_4_complement);
    writeField(j, "stone_deep_1", parameters.stone_deep_1);
    writeField(j, "stone_deep_2", parameters.stone_deep_2);
    writeField(j, "use_soil_slope_gradient", parameters.use_soil_slope_gradient);
    writeField(j, "soil_slope_threshold_1", parameters.soil_slope_threshold_1);
    writeField(j, "soil_slope_threshold_2", parameters.soil_slope_threshold_2);
    writeField(j, "soil_slope_1", parameters.soil_slope_1);
    writeField(j, "soil_slope_2", parameters.soil_slope_2);
    writeField(j, "polar_latitude_edge", parameters.polar_latitude_edge);
    writeField(j, "polar_altitude_edge", parameters.polar_altitude_edge);
    writeField(j, "use_soil_polar", parameters.use_soil_polar);
    writeField(j, "soil_polar_1", parameters.soil_polar_1);
    writeField(j, "soil_polar_2", parameters.soil_polar_2);
    writeField(j, "use_stone_polar", parameters.use_stone_polar);
    writeField(j, "stone_polar_1", parameters.stone_polar_1);
    writeField(j, "stone_polar_2", parameters.stone_polar_2);
    writeField(j, "use_cover_polar", parameters.use_cover_polar);
    writeField(j, "cover_polar_latitude_edge", parameters.cover_polar_latitude_edge);
    writeField(j, "cover_polar_1", parameters.cover_polar_1);
    writeField(j, "use_soil_rain_shadow", parameters.use_soil_rain_shadow);
    writeField(j, "soil_rain_shadow_1", parameters.soil_rain_shadow_1);
    writeField(j, "soil_rain_shadow_2", parameters.soil_rain_shadow_2);
    writeField(j, "use_stone_rain_shadow", parameters.use_stone_rain_shadow);
    writeField(j, "stone_rain_shadow", parameters.stone_rain_shadow);
    writeField(j, "stone_rain_shadow_complement", parameters.stone_rain_shadow_complement);
    writeField(j, "use_ocean", parameters.use_ocean);
    writeField(j, "use_stone_ocean_in_wet_climates", parameters.use_stone_ocean_in_wet_climates);
    writeField(j, "beach_width", parameters.beach_width);
    writeField(j, "liquid_ocean", parameters.liquid_ocean);
    writeField(j, "liquid_river", parameters.liquid_river);
    writeField(j, "liquid_frozen", parameters.liquid_frozen);
    writeField(j, "soil_ocean_1", parameters.soil_ocean_1);
    writeField(j, "soil_ocean_2", parameters.soil_ocean_2);
    writeField(j, "stone_ocean_1", parameters.stone_ocean_1);
    writeField(j, "stone_ocean_1_complement", parameters.stone_ocean_1_complement);
    writeField(j, "stone_ocean_2", parameters.stone_ocean_2);
    writeField(j, "stone_ocean_2_complement", parameters.stone_ocean_2_complement);
    writeField(j, "has_asteroids", parameters.has_asteroids);
    writeField(j, "asteroid_1", parameters.asteroid_1);
    writeField(j, "asteroid_1_frequency", parameters.asteroid_1_frequency);
    writeField(j, "asteroid_2", parameters.asteroid_2);
    writeField(j, "asteroid_2_frequency", parameters.asteroid_2_frequency);
    writeField(j, "has_rocks", parameters.has_rocks);
    writeField(j, "rock_frequency", parameters.rock_frequency);
    writeField(j, "has_shells", parameters.has_shells);
    writeField(j, "shell_frequency", parameters.shell_frequency);
}

void from_json(const CustomJson& j, MaterialParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "air", parameters.air);
    readField(j, "air_other", parameters.air_other);
    readField(j, "mantle", parameters.mantle);
    readField(j, "core", parameters.core);
    readField(j, "soil_layer_max_width_cubes", parameters.soil_layer_max_width_cubes);
    readField(j, "soil_layer_min_width_cubes", parameters.soil_layer_min_width_cubes);
    readField(j, "soil_1", parameters.soil_1);
    readField(j, "soil_3", parameters.soil_3);
    readField(j, "soil_2", parameters.soil_2);
    readField(j, "soil_4", parameters.soil_4);
    readField(j, "soil_intermediate_1", parameters.soil_intermediate_1);
    readField(j, "soil_intermediate_2", parameters.soil_intermediate_2);
    readField(j, "stone_slope_threshold_1", parameters.stone_slope_threshold_1);
    readField(j, "stone_slope_threshold_2", parameters.stone_slope_threshold_2);
    readField(j, "complementary_stone_frequency", parameters.complementary_stone_frequency);
    readField(j, "stone_layer_max_width_cubes", parameters.stone_layer_max_width_cubes);
    readField(j, "stone_layer_min_width_cubes", parameters.stone_layer_min_width_cubes);
    readField(j, "stone_1", parameters.stone_1);
    readField(j, "stone_1_complement", parameters.stone_1_complement);
    readField(j, "stone_3", parameters.stone_3);
    readField(j, "stone_2_complement", parameters.stone_2_complement);
    readField(j, "stone_2", parameters.stone_2);
    readField(j, "stone_3_complement", parameters.stone_3_complement);
    readField(j, "stone_4", parameters.stone_4);
    readField(j, "stone_4_complement", parameters.stone_4_complement);
    readField(j, "stone_deep_1", parameters.stone_deep_1);
    readField(j, "stone_deep_2", parameters.stone_deep_2);
    readField(j, "use_soil_slope_gradient", parameters.use_soil_slope_gradient);
    readField(j, "soil_slope_threshold_1", parameters.soil_slope_threshold_1);
    readField(j, "soil_slope_threshold_2", parameters.soil_slope_threshold_2);
    readField(j, "soil_slope_1", parameters.soil_slope_1);
    readField(j, "soil_slope_2", parameters.soil_slope_2);
    readField(j, "polar_latitude_edge", parameters.polar_latitude_edge);
    readField(j, "polar_altitude_edge", parameters.polar_altitude_edge);
    readField(j, "use_soil_polar", parameters.use_soil_polar);
    readField(j, "soil_polar_1", parameters.soil_polar_1);
    readField(j, "soil_polar_2", parameters.soil_polar_2);
    readField(j, "use_stone_polar", parameters.use_stone_polar);
    readField(j, "stone_polar_1", parameters.stone_polar_1);
    readField(j, "stone_polar_2", parameters.stone_polar_2);
    readField(j, "use_cover_polar", parameters.use_cover_polar);
    readField(j, "cover_polar_latitude_edge", parameters.cover_polar_latitude_edge);
    readField(j, "cover_polar_1", parameters.cover_polar_1);
    readField(j, "use_soil_rain_shadow", parameters.use_soil_rain_shadow);
    readField(j, "soil_rain_shadow_1", parameters.soil_rain_shadow_1);
    readField(j, "soil_rain_shadow_2", parameters.soil_rain_shadow_2);
    readField(j, "use_stone_rain_shadow", parameters.use_stone_rain_shadow);
    readField(j, "stone_rain_shadow", parameters.stone_rain_shadow);
    readField(j, "stone_rain_shadow_complement", parameters.stone_rain_shadow_complement);
    readField(j, "use_ocean", parameters.use_ocean);
    readField(j, "use_stone_ocean_in_wet_climates", parameters.use_stone_ocean_in_wet_climates);
    readField(j, "beach_width", parameters.beach_width);
    readField(j, "liquid_ocean", parameters.liquid_ocean);
    readField(j, "liquid_river", parameters.liquid_river);
    readField(j, "liquid_frozen", parameters.liquid_frozen);
    readField(j, "soil_ocean_1", parameters.soil_ocean_1);
    readField(j, "soil_ocean_2", parameters.soil_ocean_2);
    readField(j, "stone_ocean_1", parameters.stone_ocean_1);
    readField(j, "stone_ocean_1_complement", parameters.stone_ocean_1_complement);
    readField(j, "stone_ocean_2", parameters.stone_ocean_2);
    readField(j, "stone_ocean_2_complement", parameters.stone_ocean_2_complement);
    readField(j, "has_asteroids", parameters.has_asteroids);
    readField(j, "asteroid_1", parameters.asteroid_1);
    readField(j, "asteroid_1_frequency", parameters.asteroid_1_frequency);
    readField(j, "asteroid_2", parameters.asteroid_2);
    readField(j, "asteroid_2_frequency", parameters.asteroid_2_frequency);
    readField(j, "has_rocks", parameters.has_rocks);
    readField(j, "rock_frequency", parameters.rock_frequency);
    readField(j, "has_shells", parameters.has_shells);
    readField(j, "shell_frequency", parameters.shell_frequency);
}

void to_json(CustomJson& j, const ErosionParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "cell_shape", parameters.cell_shape);
    writeField(j, "ridge_size", parameters.ridge_size);
    writeField(j, "ridge_amp", parameters.ridge_amp);
    writeField(j, "ridge_layers", parameters.ridge_layers);
    writeField(j, "gully_weight", parameters.gully_weight);
    writeField(j, "follow", parameters.follow);
    writeField(j, "inland_width", parameters.inland_width);
    writeField(j, "slope_blend", parameters.slope_blend);
    writeField(j, "ridge_persist", parameters.ridge_persist);
    writeField(j, "ridge_lacun", parameters.ridge_lacun);
}

void from_json(const CustomJson& j, ErosionParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "cell_shape", parameters.cell_shape);
    readField(j, "ridge_size", parameters.ridge_size);
    readField(j, "ridge_amp", parameters.ridge_amp);
    readField(j, "ridge_layers", parameters.ridge_layers);
    readField(j, "gully_weight", parameters.gully_weight);
    readField(j, "follow", parameters.follow);
    readField(j, "inland_width", parameters.inland_width);
    readField(j, "slope_blend", parameters.slope_blend);
    readField(j, "ridge_persist", parameters.ridge_persist);
    readField(j, "ridge_lacun", parameters.ridge_lacun);
}

void to_json(CustomJson& j, const ContinentsParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "continents_fraction", parameters.continents_fraction);
    writeField(j, "sea_level_fraction", parameters.sea_level_fraction);
    writeField(j, "continental_height", parameters.continental_height);
    writeField(j, "oceanic_height", parameters.oceanic_height);
    writeField(j, "oceanic_blend_width", parameters.oceanic_blend_width);
    writeField(j, "oceanic_blend_exponent", parameters.oceanic_blend_exponent);
    writeField(j, "land_amplitude", parameters.land_amplitude);
    writeField(j, "land_width", parameters.land_width);
    writeField(j, "land_interior_skew", parameters.land_interior_skew);
    writeField(j, "land_border_skew", parameters.land_border_skew);
    writeField(j, "land_coverage", parameters.land_coverage);
    writeField(j, "islands_amplitude", parameters.islands_amplitude);
    writeField(j, "islands_width", parameters.islands_width);
    writeField(j, "islands_interior_skew", parameters.islands_interior_skew);
    writeField(j, "islands_border_skew", parameters.islands_border_skew);
    writeField(j, "islands_coverage", parameters.islands_coverage);
    writeField(j, "mountains_amplitude", parameters.mountains_amplitude);
    writeField(j, "mountains_width", parameters.mountains_width);
    writeField(j, "mountains_interior_skew", parameters.mountains_interior_skew);
    writeField(j, "mountains_border_skew", parameters.mountains_border_skew);
    writeField(j, "mountains_coverage", parameters.mountains_coverage);
    writeField(j, "valley_amplitude", parameters.valley_amplitude);
    writeField(j, "valley_exponent", parameters.valley_exponent);
    writeField(j, "peaks_amplitude", parameters.peaks_amplitude);
    writeField(j, "peaks_cell_scale", parameters.peaks_cell_scale);
    writeField(j, "peaks_cell_shape", parameters.peaks_cell_shape);
    writeField(j, "peaks_exponent", parameters.peaks_exponent);
    writeField(j, "shadow_amplitude", parameters.shadow_amplitude);
    writeField(j, "plateau_amplitude", parameters.plateau_amplitude);
    writeField(j, "plateau_bridge_width", parameters.plateau_bridge_width);
    writeField(j, "plateau_closing_fade_width", parameters.plateau_closing_fade_width);
    writeField(j, "base_terrain_land_scale", parameters.base_terrain_land_scale);
    writeField(j, "base_terrain_mountains_scale", parameters.base_terrain_mountains_scale);
}

void from_json(const CustomJson& j, ContinentsParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "continents_fraction", parameters.continents_fraction);
    readField(j, "sea_level_fraction", parameters.sea_level_fraction);
    readField(j, "continental_height", parameters.continental_height);
    readField(j, "oceanic_height", parameters.oceanic_height);
    readField(j, "oceanic_blend_width", parameters.oceanic_blend_width);
    readField(j, "oceanic_blend_exponent", parameters.oceanic_blend_exponent);
    readField(j, "land_amplitude", parameters.land_amplitude);
    readField(j, "land_width", parameters.land_width);
    readField(j, "land_interior_skew", parameters.land_interior_skew);
    readField(j, "land_border_skew", parameters.land_border_skew);
    readField(j, "land_coverage", parameters.land_coverage);
    readField(j, "islands_amplitude", parameters.islands_amplitude);
    readField(j, "islands_width", parameters.islands_width);
    readField(j, "islands_interior_skew", parameters.islands_interior_skew);
    readField(j, "islands_border_skew", parameters.islands_border_skew);
    readField(j, "islands_coverage", parameters.islands_coverage);
    readField(j, "mountains_amplitude", parameters.mountains_amplitude);
    readField(j, "mountains_width", parameters.mountains_width);
    readField(j, "mountains_interior_skew", parameters.mountains_interior_skew);
    readField(j, "mountains_border_skew", parameters.mountains_border_skew);
    readField(j, "mountains_coverage", parameters.mountains_coverage);
    readField(j, "valley_amplitude", parameters.valley_amplitude);
    readField(j, "valley_exponent", parameters.valley_exponent);
    readField(j, "peaks_amplitude", parameters.peaks_amplitude);
    readField(j, "peaks_cell_scale", parameters.peaks_cell_scale);
    readField(j, "peaks_cell_shape", parameters.peaks_cell_shape);
    readField(j, "peaks_exponent", parameters.peaks_exponent);
    readField(j, "shadow_amplitude", parameters.shadow_amplitude);
    readField(j, "plateau_amplitude", parameters.plateau_amplitude);
    readField(j, "plateau_bridge_width", parameters.plateau_bridge_width);
    readField(j, "plateau_closing_fade_width", parameters.plateau_closing_fade_width);
    readField(j, "base_terrain_land_scale", parameters.base_terrain_land_scale);
    readField(j, "base_terrain_mountains_scale", parameters.base_terrain_mountains_scale);
}

void to_json(CustomJson& j, const PlateParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "plate_count", parameters.plate_count);
    writeField(j, "plate_jitter", parameters.plate_jitter);
    writeField(j, "plate_scale", parameters.plate_scale);
    writeField(j, "plate_reference_scale", parameters.plate_reference_scale);
    writeField(j, "plate_stretching", parameters.plate_stretching);
    writeField(j, "plate_roughness", parameters.plate_roughness);
    writeField(j, "plate_border_shape", parameters.plate_border_shape);
    writeField(j, "plate_grid_resolution", parameters.plate_grid_resolution);
}

void from_json(const CustomJson& j, PlateParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "plate_count", parameters.plate_count);
    readField(j, "plate_jitter", parameters.plate_jitter);
    readField(j, "plate_scale", parameters.plate_scale);
    readField(j, "plate_reference_scale", parameters.plate_reference_scale);
    readField(j, "plate_stretching", parameters.plate_stretching);
    readField(j, "plate_roughness", parameters.plate_roughness);
    readField(j, "plate_border_shape", parameters.plate_border_shape);
    readField(j, "plate_grid_resolution", parameters.plate_grid_resolution);
}

void to_json(CustomJson& j, const RiversParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "require_wet_climate", parameters.require_wet_climate);
    writeField(j, "river_count", parameters.river_count);
    writeField(j, "river_source_minimum_height", parameters.river_source_minimum_height);
    writeField(j, "river_step_size", parameters.river_step_size);
    writeField(j, "river_max_steps", parameters.river_max_steps);
    writeField(j, "river_border_distance", parameters.river_border_distance);
    writeField(j, "river_distance_widt", parameters.river_distance_widt);
    writeField(j, "river_source_proximity", parameters.river_source_proximity);
    writeField(j, "river_lake_radius", parameters.river_lake_radius);
    writeField(j, "river_height_slope_drop", parameters.river_height_slope_drop);
    writeField(j, "river_blend_exponent", parameters.river_blend_exponent);
    writeField(j, "river_minimum_drop", parameters.river_minimum_drop);
    writeField(j, "river_path_distance_weight", parameters.river_path_distance_weight);
    writeField(j, "river_distance_field_power", parameters.river_distance_field_power);
    writeField(j, "river_lake_surface_margin_distance", parameters.river_lake_surface_margin_distance);
    writeField(j, "river_lake_node_height_fade_distance", parameters.river_lake_node_height_fade_distance);
    writeField(j, "river_height_blend_distance", parameters.river_height_blend_distance);
    writeField(j, "river_view_margin_fraction", parameters.river_view_margin_fraction);
}

void from_json(const CustomJson& j, RiversParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "require_wet_climate", parameters.require_wet_climate);
    readField(j, "river_count", parameters.river_count);
    readField(j, "river_source_minimum_height", parameters.river_source_minimum_height);
    readField(j, "river_step_size", parameters.river_step_size);
    readField(j, "river_max_steps", parameters.river_max_steps);
    readField(j, "river_border_distance", parameters.river_border_distance);
    readField(j, "river_distance_widt", parameters.river_distance_widt);
    readField(j, "river_source_proximity", parameters.river_source_proximity);
    readField(j, "river_lake_radius", parameters.river_lake_radius);
    readField(j, "river_height_slope_drop", parameters.river_height_slope_drop);
    readField(j, "river_blend_exponent", parameters.river_blend_exponent);
    readField(j, "river_minimum_drop", parameters.river_minimum_drop);
    readField(j, "river_path_distance_weight", parameters.river_path_distance_weight);
    readField(j, "river_distance_field_power", parameters.river_distance_field_power);
    readField(j, "river_lake_surface_margin_distance", parameters.river_lake_surface_margin_distance);
    readField(j, "river_lake_node_height_fade_distance", parameters.river_lake_node_height_fade_distance);
    readField(j, "river_height_blend_distance", parameters.river_height_blend_distance);
    readField(j, "river_view_margin_fraction", parameters.river_view_margin_fraction);
}

void to_json(CustomJson& j, const CratersParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "skew_to_smaller", parameters.skew_to_smaller);
    writeField(j, "crater_count", parameters.crater_count);
    writeField(j, "max_radius", parameters.max_radius);
    writeField(j, "min_radius", parameters.min_radius);
    writeField(j, "max_depth", parameters.max_depth);
    writeField(j, "min_depth", parameters.min_depth);
    writeField(j, "max_ridge", parameters.max_ridge);
    writeField(j, "min_ridge", parameters.min_ridge);
}

void from_json(const CustomJson& j, CratersParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "skew_to_smaller", parameters.skew_to_smaller);
    readField(j, "crater_count", parameters.crater_count);
    readField(j, "max_radius", parameters.max_radius);
    readField(j, "min_radius", parameters.min_radius);
    readField(j, "max_depth", parameters.max_depth);
    readField(j, "min_depth", parameters.min_depth);
    readField(j, "max_ridge", parameters.max_ridge);
    readField(j, "min_ridge", parameters.min_ridge);
}

void to_json(CustomJson& j, const BasicParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "basic_scale", parameters.basic_scale);
    writeField(j, "basic_octaves", parameters.basic_octaves);
    writeField(j, "basic_warp_scale", parameters.basic_warp_scale);
    writeField(j, "basic_warp_strength", parameters.basic_warp_strength);
}

void from_json(const CustomJson& j, BasicParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "basic_scale", parameters.basic_scale);
    readField(j, "basic_octaves", parameters.basic_octaves);
    readField(j, "basic_warp_scale", parameters.basic_warp_scale);
    readField(j, "basic_warp_strength", parameters.basic_warp_strength);
}

void to_json(CustomJson& j, const ClimateParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "climate_set", parameters.climate_set);
    writeField(j, "wind_band_count", parameters.wind_band_count);
    writeField(j, "temperature_skew", parameters.temperature_skew);
    writeField(j, "altitude_skew", parameters.altitude_skew);
    writeField(j, "seasonality_skew", parameters.seasonality_skew);
    writeField(j, "precipitation_skew", parameters.precipitation_skew);
    writeField(j, "radiation_skew", parameters.radiation_skew);
}

void from_json(const CustomJson& j, ClimateParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "climate_set", parameters.climate_set);
    readField(j, "wind_band_count", parameters.wind_band_count);
    readField(j, "temperature_skew", parameters.temperature_skew);
    readField(j, "altitude_skew", parameters.altitude_skew);
    readField(j, "seasonality_skew", parameters.seasonality_skew);
    readField(j, "precipitation_skew", parameters.precipitation_skew);
    readField(j, "radiation_skew", parameters.radiation_skew);
}

void to_json(CustomJson& j, const RandomParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "threshold_1", parameters.threshold_1);
    writeField(j, "threshold_2", parameters.threshold_2);
    writeField(j, "octaves_1", parameters.octaves_1);
    writeField(j, "octaves_2", parameters.octaves_2);
    writeField(j, "octaves_3", parameters.octaves_3);
    writeField(j, "scale_1", parameters.scale_1);
    writeField(j, "scale_2", parameters.scale_2);
    writeField(j, "scale_3", parameters.scale_3);
}

void from_json(const CustomJson& j, RandomParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "threshold_1", parameters.threshold_1);
    readField(j, "threshold_2", parameters.threshold_2);
    readField(j, "octaves_1", parameters.octaves_1);
    readField(j, "octaves_2", parameters.octaves_2);
    readField(j, "octaves_3", parameters.octaves_3);
    readField(j, "scale_1", parameters.scale_1);
    readField(j, "scale_2", parameters.scale_2);
    readField(j, "scale_3", parameters.scale_3);
}

void to_json(CustomJson& j, const WorldParameters& parameters) {
    j = CustomJson::object();
    writeField(j, "name", parameters.name);
    writeField(j, "seed", parameters.seed);
    writeField(j, "orbits_this_world", parameters.orbits_this_world);
    writeField(j, "orbit_world_index", parameters.orbit_world_index);
    writeField(j, "orbit_radius_cubes", parameters.orbit_radius_cubes);
    writeField(j, "orbit_period_seconds", parameters.orbit_period_seconds);
    writeField(j, "orbit_tilt_radians", parameters.orbit_tilt_radians);
    writeField(j, "rotation_period_seconds", parameters.rotation_period_seconds);
    writeField(j, "rotation_tilt_radians", parameters.rotation_tilt_radians);
    writeField(j, "tidally_locked", parameters.tidally_locked);
    writeField(j, "sunset_step_size", parameters.sunset_step_size);
    writeField(j, "sunset_degrees", parameters.sunset_degrees);
    writeField(j, "mantle_radius_cubes", parameters.mantle_radius_cubes);
    writeField(j, "atmosphere_height_cubes", parameters.atmosphere_height_cubes);
    writeField(j, "ocean_height_cubes", parameters.ocean_height_cubes);
    writeField(j, "land_height_cubes", parameters.land_height_cubes);
    writeField(j, "orbit_height_cubes", parameters.orbit_height_cubes);
    writeField(j, "has_rings", parameters.has_rings);
    writeField(j, "has_clouds", parameters.has_clouds);
    writeField(j, "has_atmosphere", parameters.has_atmosphere);
    writeField(j, "atmosphere_thickness", parameters.atmosphere_thickness);
    writeField(j, "light_emission_level", parameters.light_emission_level);
    writeField(j, "lod", parameters.lod);
    writeField(j, "atmosphere", parameters.atmosphere);
    writeField(j, "day_sky_color", parameters.day_sky_color);
    writeField(j, "twilight_sky_color", parameters.twilight_sky_color);
    writeField(j, "night_sky_color", parameters.night_sky_color);
    writeField(j, "natural_lighting_color", parameters.natural_lighting_color);
    writeField(j, "atmosphere_lod_color", parameters.atmosphere_lod_color);
    writeField(j, "lod_tint", parameters.lod_tint);
    writeField(j, "polar_lighting", parameters.polar_lighting);
    writeField(j, "polar_lighting_altitude_fraction", parameters.polar_lighting_altitude_fraction);
    writeField(j, "sun_opacity_in_sky", parameters.sun_opacity_in_sky);
    writeField(j, "object_opacity_in_sky_day", parameters.object_opacity_in_sky_day);
    writeField(j, "object_opacity_in_sky_night", parameters.object_opacity_in_sky_night);
    writeField(j, "use_custom_heightmap", parameters.use_custom_heightmap);
    writeField(j, "use_expensive_slope_calculation", parameters.use_expensive_slope_calculation);
    writeField(j, "use_erosion", parameters.use_erosion);
    writeField(j, "use_continents", parameters.use_continents);
    writeField(j, "use_rivers", parameters.use_rivers);
    writeField(j, "use_craters", parameters.use_craters);
    writeField(j, "has_underground_ocean", parameters.has_underground_ocean);
    writeField(j, "use_additional_noise", parameters.use_additional_noise);
    writeField(j, "additional_noise_amplitude", parameters.additional_noise_amplitude);
    writeField(j, "beach_width", parameters.beach_width);
    writeField(j, "world_life", parameters.world_life);
    writeField(j, "world_materials", parameters.world_materials);
    writeField(j, "basic_terrain_parameters", parameters.basic_terrain_parameters);
    writeField(j, "climate_parameters", parameters.climate_parameters);
    writeField(j, "erosion_parameters", parameters.erosion_parameters);
    writeField(j, "continent_parameters", parameters.continent_parameters);
    writeField(j, "plate_parameters", parameters.plate_parameters);
    writeField(j, "river_parameters", parameters.river_parameters);
    writeField(j, "crater_parameters", parameters.crater_parameters);
    writeField(j, "random_parameters", parameters.random_parameters);
}

void from_json(const CustomJson& j, WorldParameters& parameters) {
    if (!j.is_object()) throw std::runtime_error("expected { \"field\": value, ... }");
    readField(j, "name", parameters.name);
    readField(j, "seed", parameters.seed);
    readField(j, "orbits_this_world", parameters.orbits_this_world);
    readField(j, "orbit_world_index", parameters.orbit_world_index);
    readField(j, "orbit_radius_cubes", parameters.orbit_radius_cubes);
    readField(j, "orbit_period_seconds", parameters.orbit_period_seconds);
    readField(j, "orbit_tilt_radians", parameters.orbit_tilt_radians);
    readField(j, "rotation_period_seconds", parameters.rotation_period_seconds);
    readField(j, "rotation_tilt_radians", parameters.rotation_tilt_radians);
    readField(j, "tidally_locked", parameters.tidally_locked);
    readField(j, "sunset_step_size", parameters.sunset_step_size);
    readField(j, "sunset_degrees", parameters.sunset_degrees);
    readField(j, "mantle_radius_cubes", parameters.mantle_radius_cubes);
    readField(j, "atmosphere_height_cubes", parameters.atmosphere_height_cubes);
    readField(j, "ocean_height_cubes", parameters.ocean_height_cubes);
    readField(j, "land_height_cubes", parameters.land_height_cubes);
    readField(j, "orbit_height_cubes", parameters.orbit_height_cubes);
    readField(j, "has_rings", parameters.has_rings);
    readField(j, "has_clouds", parameters.has_clouds);
    readField(j, "has_atmosphere", parameters.has_atmosphere);
    readField(j, "atmosphere_thickness", parameters.atmosphere_thickness);
    readField(j, "light_emission_level", parameters.light_emission_level);
    readField(j, "lod", parameters.lod);
    readField(j, "atmosphere", parameters.atmosphere);
    readField(j, "day_sky_color", parameters.day_sky_color);
    readField(j, "twilight_sky_color", parameters.twilight_sky_color);
    readField(j, "night_sky_color", parameters.night_sky_color);
    readField(j, "natural_lighting_color", parameters.natural_lighting_color);
    readField(j, "atmosphere_lod_color", parameters.atmosphere_lod_color);
    readField(j, "lod_tint", parameters.lod_tint);
    readField(j, "polar_lighting", parameters.polar_lighting);
    readField(j, "polar_lighting_altitude_fraction", parameters.polar_lighting_altitude_fraction);
    readField(j, "sun_opacity_in_sky", parameters.sun_opacity_in_sky);
    readField(j, "object_opacity_in_sky_day", parameters.object_opacity_in_sky_day);
    readField(j, "object_opacity_in_sky_night", parameters.object_opacity_in_sky_night);
    readField(j, "use_custom_heightmap", parameters.use_custom_heightmap);
    readField(j, "use_expensive_slope_calculation", parameters.use_expensive_slope_calculation);
    readField(j, "use_erosion", parameters.use_erosion);
    readField(j, "use_continents", parameters.use_continents);
    readField(j, "use_rivers", parameters.use_rivers);
    readField(j, "use_craters", parameters.use_craters);
    readField(j, "has_underground_ocean", parameters.has_underground_ocean);
    readField(j, "use_additional_noise", parameters.use_additional_noise);
    readField(j, "additional_noise_amplitude", parameters.additional_noise_amplitude);
    readField(j, "beach_width", parameters.beach_width);
    readField(j, "world_life", parameters.world_life);
    readField(j, "world_materials", parameters.world_materials);
    readField(j, "basic_terrain_parameters", parameters.basic_terrain_parameters);
    readField(j, "climate_parameters", parameters.climate_parameters);
    readField(j, "erosion_parameters", parameters.erosion_parameters);
    readField(j, "continent_parameters", parameters.continent_parameters);
    readField(j, "plate_parameters", parameters.plate_parameters);
    readField(j, "river_parameters", parameters.river_parameters);
    readField(j, "crater_parameters", parameters.crater_parameters);
    readField(j, "random_parameters", parameters.random_parameters);
}

namespace {

    // Check Keys: every key the player wrote must be a real field (a typo would otherwise be silently ignored). Compares against the JSON of a default-initialized struct.
    void checkKeys(const CustomJson& written, const CustomJson& reference, const std::string& path) {
        if (!written.is_object() || !reference.is_object()) return;
        for (auto it = written.begin(); it != written.end(); ++it) {
            auto match = reference.find(it.key());
            if (match == reference.end()) throw std::runtime_error(path + it.key() + ": not a field (check the spelling against the default worlds in the file)");
            checkKeys(it.value(), *match, path + it.key() + ".");
        }
    }

    // Write Json: objects one key per line, lists of numbers on one line
    void writeJson(std::ostringstream& out, const CustomJson& j, int indent) {
        std::string pad(indent * 4, ' ');
        std::string inner((indent + 1) * 4, ' ');
        if (j.is_object()) {
            out << "{\n";
            std::size_t i = 0;
            for (auto it = j.begin(); it != j.end(); ++it, ++i) {
                out << inner << CustomJson(it.key()).dump() << ": ";
                writeJson(out, it.value(), indent + 1);
                out << (i + 1 < j.size() ? ",\n" : "\n");
            }
            out << pad << "}";
        } else if (j.is_array()) {
            bool simple = true;
            for (const auto& item : j) if (item.is_structured()) simple = false;
            if (simple) {
                out << "[";
                for (std::size_t i = 0; i < j.size(); ++i) out << (i ? ", " : "") << j[i].dump();
                out << "]";
            } else {
                out << "[\n";
                for (std::size_t i = 0; i < j.size(); ++i) {
                    out << inner;
                    writeJson(out, j[i], indent + 1);
                    out << (i + 1 < j.size() ? ",\n" : "\n");
                }
                out << pad << "]";
            }
        } else {
            out << j.dump();
        }
    }
}

std::vector<WorldParameters> loadCustomLevel(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Custom level: could not open " + path);

    CustomJson root;
    try { root = CustomJson::parse(file, nullptr, true, true); }  // allow // and /* */ comments
    catch (const CustomJson::parse_error& e) {
        std::string message = e.what();
        message = message.substr(message.find(']') + 2);
        throw std::runtime_error("Custom level (" + path + "): " + message);
    }

    if (!root.is_object() || !root.contains("level_worlds") || !root.contains("worlds")) throw std::runtime_error("Custom level: the file needs a \"level_worlds\" list and a \"worlds\" list");
    const CustomJson& level_worlds = root["level_worlds"];
    const CustomJson& worlds = root["worlds"];
    if (!level_worlds.is_array() || !worlds.is_array()) throw std::runtime_error("Custom level: \"level_worlds\" and \"worlds\" must be lists [ ... ]");

    const CustomJson reference = WorldParameters{};
    std::vector<WorldParameters> defined;
    std::set<std::string> names;
    for (std::size_t i = 0; i < worlds.size(); ++i) {
        const CustomJson& world_json = worlds[i];
        std::string label = "world " + std::to_string(i + 1);
        if (world_json.is_object() && world_json.contains("name") && world_json["name"].is_string()) label = "\"" + world_json["name"].get<std::string>() + "\"";
        try {
            checkKeys(world_json, reference, "");
            WorldParameters world_parameters = world_json.get<WorldParameters>();
            if (!names.insert(world_parameters.name).second) throw std::runtime_error("another world already uses this name");
            defined.push_back(world_parameters);
        }
        catch (const std::exception& e) {
            throw std::runtime_error("Custom level, " + label + ": " + e.what());
        }
    }

    std::vector<WorldParameters> level;
    for (const CustomJson& name_json : level_worlds) {
        if (!name_json.is_string()) throw std::runtime_error("Custom level: \"level_worlds\" must only contain world names in quotes");
        std::string name = name_json.get<std::string>();
        bool found = false;
        for (const WorldParameters& world_parameters : defined) {
            if (world_parameters.name == name) { level.push_back(world_parameters); found = true; break; }
        }
        if (!found) throw std::runtime_error("Custom level: \"level_worlds\" lists \"" + name + "\", but no world in \"worlds\" has that name");
    }
    if (level.size() < 2) throw std::runtime_error("Custom level: \"level_worlds\" needs at least 2 worlds (the sun, then the world the player spawns on)");
    return level;
}

std::string customLevelJson(const std::vector<std::string>& level_world_names, const std::vector<WorldParameters>& worlds) {
    CustomJson root = CustomJson::object();
    root["level_worlds"] = level_world_names;
    root["worlds"] = CustomJson::array();
    for (const WorldParameters& world_parameters : worlds) root["worlds"].push_back(world_parameters);
    std::ostringstream out;
    writeJson(out, root, 0);
    out << "\n";
    return out.str();
}
