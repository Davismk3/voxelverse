#pragma once

#include "point_continent.hpp"
#include "point_height.hpp"

#include "../../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)


enum class Climate {
    TropicalSavannah,       // hot and somewhat wet year-round 
    TropicalMonsoon,        // hot year-round; wet Summers and dry Winters
    TropicalRainforest,     // hot and wet year-round
    
    HotAridDesert,          // hot and dry year-round
    HotAridSteppe,          // hot and somewhat dry year-round 
    HotMediterranean,       // warm year-round; wet Summers and dry Winters
    HotDryTemperate,        // generally hot and dry; minor seasonal changes (leaf color and temperature changes)
    HotWetTemperate,        // generally hot and wet; minor seasonal changes (leaf color and temperature changes)
    HotDryContinental,      // generally hot and dry; major seasonal changes (extreme temperature swings)
    HotWetContinental,      // generally hot and wet; major seasonal changes (extreme temperature swings)

    ColdAridDesert,
    ColdAridSteppe,
    ColdMediterranean,
    ColdDryTemperate,
    ColdWetTemperate,
    ColdDryContinental,
    ColdWetContinental,

    PolarDesert,            // would be a frozen wasteland if there were any water to freeze
    PolarIceCap,            // frozen wasteland
    PolarTundra,            // cold year-round

    SpaceRadioactive,       // Vacuum of space with high radioactivity
    SpaceLight,             // Vacuum of space with direct sunlight
    SpaceDark,              // Vacuum of space with little or no sunlight
};

struct ClimateFields {
    Climate climate_field = Climate::SpaceDark;
    float lattitude_field = 0.0f;
    float altitude_field = 0.0f;
    float dryness_field = 0.0f;
};

ClimateFields getClimateFields(Vector3I point, World& r_world, float& r_height_field, ContinentFields& r_continent_fields, float random);
