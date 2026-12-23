#include "point_climate.hpp"

namespace {

    // Determine Latitude Weight
    float getLattitudeWeight(Vector3I point) {
        return std::abs(polarPositionInWorld_From_PositionInWorld(point));
    }

    // Determine Altitude Weight
    float getAltitudeWeight(float height_field, World& r_world) {
        float a = r_world.world_parameters.ocean_height_cubes;
        float b = r_world.world_parameters.land_height_cubes;
        return (height_field / r_world.world_parameters.land_height_cubes - (a / b)) / (1.0f - (a / b));
    }

    // Determine Prevailing Wind Direction
    Vector3F getPrevailingWindDirection(Vector3I point, World& r_world, float latitude_weight) {
        float wind_speed = (1.0f - latitude_weight);
        float band_position = latitude_weight * r_world.world_parameters.climate_parameters.wind_band_count + 0.5f;
        int band_id = int(band_position);
        float band = band_position - band_id;

        float a = std::sin(PI * band);
        float profile = a * a;

        int wind_sign = -1;
        if (band_id % 2 == 0) wind_sign = 1;

        float wind_magnitude = wind_sign * wind_speed * profile;
        
        float ax = std::abs(point.x);
        float ay = std::abs(point.y);
        float az = std::abs(point.z);

        Vector3F wind_direction = {0.0f, 0.0f, 0.0f};

        // North/South (±Y)
        if (ay >= ax && ay >= az) {
            if (ax >= az) {
                if (point.x >= 0.0f) wind_direction.z = -wind_magnitude;
                else wind_direction.z = wind_magnitude;
            } else {
                if (point.z >= 0.0f) wind_direction.x = wind_magnitude;
                else wind_direction.x = -wind_magnitude;
            }
        }

        // West (+Z)
        else if (az >= ax && az >= ay && point.z <= 0.0f) wind_direction.x = -wind_magnitude; 

        // East (-Z)
        else if (az >= ax && az >= ay && point.z >= 0.0f) wind_direction.x = wind_magnitude;

        // Main (+X)
        else if (ax >= ay && ax >= az && point.x <= 0.0f) wind_direction.z = wind_magnitude;

        // Anti (-X)
        else wind_direction.z = -wind_magnitude;

        return wind_direction;
    }

    // Determine Rain Shadow Weight
    float getRainShadowWeight(Vector3I point, Vector3F drift_vector_field, float shadow_border_field, float shadow_interior_field, float latitude_weight, World& r_world) {
        Vector3F wind_direction = getPrevailingWindDirection(point, r_world, latitude_weight);

        float dot_product = dotProduct(drift_vector_field, wind_direction);
        float drift_norm = drift_vector_field.vectorMagnitude();
        float wind_norm = wind_direction.vectorMagnitude();
        float cos_θ = dot_product / (drift_norm * wind_norm + 1e-8f);

        float a = ((cos_θ + 1.0f) / 2.0f);
        float b = (1.0f - (cos_θ + 1.0f) / 2.0f);
        float border_weight = a * a * shadow_border_field * wind_norm;
        float interior_weight = b * b * shadow_interior_field * wind_norm;

        return border_weight + interior_weight;
    }

    // Determine Continentalness Weight
    float getContinentalnessWeight(float land_field, float mountains_field) {
        float a = std::min((1.0f * land_field + 0.25f * mountains_field) * 2.5f, 1.0f);
        return a * a;
    }
}

ClimateFields getClimateFields(Vector3I point, World& r_world, float& r_height_field, ContinentFields& r_continent_fields, float random) {
    Climate climate_field;

    auto factor = [](float& skew) { return (skew + 1.5f) * skew; };  // if 0.5 -> 1. if 0.0 -> 0.0. if 1.0 -> 1.25, fine

    float temperature_factor = factor(r_world.world_parameters.climate_parameters.temperature_skew);
    float altitude_factor = factor(r_world.world_parameters.climate_parameters.altitude_skew);
    float seasonality_factor = factor(r_world.world_parameters.climate_parameters.seasonality_skew);
    float precipitation_factor = factor(r_world.world_parameters.climate_parameters.precipitation_skew);
    float radiation_factor = factor(r_world.world_parameters.climate_parameters.radiation_skew);

    float latitude_weight = getLattitudeWeight(point);
    float latitude_field = latitude_weight + random * 0.1f;
    float altitude_field = getAltitudeWeight(r_height_field, r_world) + (random * 2.0f - 1.0f) * 0.2f + 0.1f;
    float temperature_field = 1.0f - smoothStep(latitude_field + altitude_field * 0.25f);
    float shadow_weight = 0.0f;
    float continentalness_weight = 0.5f;
    float dryness_field = 0.5f;
    float seasonality_field = 0.5f;

    // Tidally Locked Worlds
    if (r_world.world_parameters.tidally_locked) {
        AxisDirection world_face = worldFace_From_PositionInWorld(point);
        
        if (world_face == AxisDirection::xPos || world_face == AxisDirection::zPos) {
            temperature_field = 1.0f;
        } else {
            temperature_field = 0.0f;
        }
    }
    
    // Continents Only
    if (r_world.world_parameters.use_continents) {
        shadow_weight = getRainShadowWeight(point, r_continent_fields.drift_vector_field, r_continent_fields.shadow_border_field, r_continent_fields.shadow_interior_field, latitude_weight, r_world);
        continentalness_weight = getContinentalnessWeight(r_continent_fields.land_field, r_continent_fields.mountains_field);
        dryness_field = smoothStep(shadow_weight);
        seasonality_field = smoothStep(continentalness_weight);
    }

    // Has Atmosphere
    if (r_world.world_parameters.atmosphere_thickness > 0.1) {
        climate_field = Climate::PolarDesert;
        
        // Temperature Pass
        if (temperature_field > 0.9f * temperature_factor) climate_field = Climate::TropicalRainforest;
        else if (temperature_field > 0.6f * temperature_factor) climate_field = Climate::HotWetTemperate;
        else if (temperature_field > 0.2f * temperature_factor) climate_field = Climate::ColdWetTemperate;
        else if (temperature_field > 0.1f * temperature_factor) climate_field = Climate::PolarTundra;
        else climate_field = Climate::PolarIceCap;

        bool no_snow_bool = r_world.world_parameters.climate_parameters.temperature_skew < 0.1f;
        if (no_snow_bool) {
            climate_field = Climate::TropicalRainforest;
        }

        // Seasoality Pass
        if (seasonality_field > 0.85f * seasonality_factor) {
            if (climate_field == Climate::TropicalRainforest) climate_field = Climate::TropicalSavannah;
            else if (climate_field == Climate::HotWetTemperate) climate_field = Climate::HotDryContinental;
            else if (climate_field == Climate::ColdWetTemperate) climate_field = Climate::ColdDryContinental;
        } else if (seasonality_field > 0.6f * seasonality_factor) {
            if (climate_field == Climate::TropicalRainforest) climate_field = Climate::TropicalMonsoon;
            else if (climate_field == Climate::HotWetTemperate) climate_field = Climate::HotWetContinental;
            else if (climate_field == Climate::ColdWetTemperate) climate_field = Climate::ColdWetContinental;
        }

        // Precipitation Pass
        if (dryness_field > 0.9f * precipitation_factor) {
            if (climate_field == Climate::PolarIceCap) climate_field = Climate::PolarDesert;
            else if (
                climate_field == Climate::ColdWetTemperate || 
                climate_field == Climate::ColdWetContinental || 
                climate_field == Climate::ColdDryContinental || 
                climate_field == Climate::PolarTundra
            ) {
                climate_field = Climate::ColdAridDesert;
            }
        } else if (dryness_field > 0.4f * precipitation_factor) {
            if (
                climate_field == Climate::TropicalRainforest || 
                climate_field == Climate::TropicalMonsoon || 
                climate_field == Climate::TropicalSavannah ||
                climate_field == Climate::HotWetTemperate || 
                climate_field == Climate::HotWetContinental || 
                climate_field == Climate::HotDryContinental
            ) {
                climate_field = Climate::HotAridDesert;
            } else if (
                climate_field == Climate::ColdWetTemperate || 
                climate_field == Climate::ColdWetContinental || 
                climate_field == Climate::ColdDryContinental || 
                climate_field == Climate::PolarTundra
            ) {
                climate_field = Climate::ColdAridSteppe;
            }
        } else if (dryness_field > 0.2f * precipitation_factor) {
            if (
                climate_field == Climate::TropicalRainforest || 
                climate_field == Climate::TropicalMonsoon || 
                climate_field == Climate::TropicalSavannah ||
                climate_field == Climate::HotWetTemperate || 
                climate_field == Climate::HotWetContinental || 
                climate_field == Climate::HotDryContinental
            ) {
                climate_field = Climate::HotAridSteppe;
            } else if (
                climate_field == Climate::ColdWetTemperate || 
                climate_field == Climate::ColdWetContinental || 
                climate_field == Climate::ColdDryContinental
            ) {
                climate_field = Climate::ColdAridSteppe;
            }
        } else if (dryness_field > 0.12f * precipitation_factor) {
            if (
                climate_field == Climate::TropicalRainforest || 
                climate_field == Climate::TropicalMonsoon
            ) {
                climate_field = Climate::TropicalSavannah;
            } 
            else if (climate_field == Climate::HotWetTemperate) climate_field = Climate::HotDryTemperate;
            else if (climate_field == Climate::ColdWetTemperate) climate_field = Climate::ColdDryTemperate;
            else if (climate_field == Climate::HotWetContinental) climate_field = Climate::HotDryContinental;
            else if (climate_field == Climate::ColdWetContinental) climate_field = Climate::ColdDryContinental;
        } else if (dryness_field > 0.05f * precipitation_factor) {
            if (climate_field == Climate::TropicalRainforest) climate_field = Climate::TropicalMonsoon;
            else if (climate_field == Climate::HotWetTemperate) climate_field = Climate::HotDryTemperate;
            else if (climate_field == Climate::ColdWetTemperate) climate_field = Climate::ColdDryTemperate;
        }

        // Altitude Pass
        if (altitude_field > 0.9f * altitude_factor && climate_field != Climate::PolarDesert && !no_snow_bool) climate_field = Climate::PolarIceCap;
        else if (altitude_field > 0.7f * altitude_factor && climate_field != Climate::PolarIceCap && climate_field != Climate::PolarDesert) climate_field = Climate::PolarTundra;
        else if (altitude_field > 0.6f * altitude_factor) {
            if (climate_field == Climate::HotAridDesert) climate_field = Climate::ColdAridDesert;
            else if (climate_field == Climate::HotAridSteppe) climate_field = Climate::ColdAridSteppe;
        }

        // Mediterranean Pass
        // ...
    } 
    
    // No Atmosphere 
    else {
        
        // Temperature Pass
        if (temperature_field > 0.5) climate_field = Climate::SpaceLight;
        else climate_field = Climate::SpaceDark;

        // Radiation Pass
        if (latitude_field > 0.8f * radiation_factor) climate_field = Climate::SpaceRadioactive;
    }

    return ClimateFields{
        .climate_field = climate_field,
        .lattitude_field = latitude_field,
        .altitude_field = altitude_field,
        .dryness_field = dryness_field,
    };
}
