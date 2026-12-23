#include "point_materials.hpp"

MaterialFields getMaterialFields(Point point, World& r_world, RandomFields& r_random_fields) {
    MaterialFields materials_fields;

    float threshold_1 = r_world.world_parameters.random_parameters.threshold_1;
    float threshold_2 = r_world.world_parameters.random_parameters.threshold_2;

    bool bool_1a = r_random_fields.noise_1 < threshold_1;
    bool bool_1b = r_random_fields.noise_1 > 1.0f - threshold_1;

    bool bool_2a = r_random_fields.noise_2 < threshold_1;
    bool bool_2b = r_random_fields.noise_2 > 1.0f - threshold_1;

    bool bool_3a = r_random_fields.noise_3 < threshold_1;
    bool bool_3b = r_random_fields.noise_3 > 1.0f - threshold_1;

    bool bool_1a_large = r_random_fields.noise_1 < threshold_2;
    bool bool_1b_large = r_random_fields.noise_1 > 1.0f - threshold_2;

    bool bool_2a_large = r_random_fields.noise_2 < threshold_2;
    bool bool_2b_large = r_random_fields.noise_2 > 1.0f - threshold_2;

    bool bool_3a_large = r_random_fields.noise_3 < threshold_2;
    bool bool_3b_large = r_random_fields.noise_3 > 1.0f - threshold_2;

    // Topsoil
    if (bool_1a) materials_fields.topsoil = r_world.world_parameters.world_materials.soil_2;
    else if (bool_1b) materials_fields.topsoil = r_world.world_parameters.world_materials.soil_3;
    else if (bool_2a) materials_fields.topsoil = r_world.world_parameters.world_materials.soil_4;
    else materials_fields.topsoil = r_world.world_parameters.world_materials.soil_1;

    // Subsoil
    if (bool_2b) materials_fields.subsoil = r_world.world_parameters.world_materials.soil_4;
    else if (bool_3a) materials_fields.subsoil = r_world.world_parameters.world_materials.soil_1;
    else if (bool_3b) materials_fields.subsoil = r_world.world_parameters.world_materials.soil_2;
    else materials_fields.subsoil = r_world.world_parameters.world_materials.soil_3;

    // Intermediate
    if (bool_1a_large) materials_fields.intermediate = r_world.world_parameters.world_materials.soil_intermediate_1;
    else materials_fields.intermediate = r_world.world_parameters.world_materials.soil_intermediate_2;

    // Bedrock Top
    materials_fields.bedrock_top = r_world.world_parameters.world_materials.stone_1;
    materials_fields.rocky_slope = r_world.world_parameters.world_materials.stone_1;
    materials_fields.rocky_slope_complement = r_world.world_parameters.world_materials.stone_1_complement;
    if (bool_1b_large) {
        materials_fields.bedrock_top = r_world.world_parameters.world_materials.stone_2;
        materials_fields.rocky_slope = r_world.world_parameters.world_materials.stone_2;
        materials_fields.rocky_slope_complement = r_world.world_parameters.world_materials.stone_2_complement;
    }
    if (bool_2b_large) {
        materials_fields.bedrock_top = r_world.world_parameters.world_materials.stone_3;
        materials_fields.rocky_slope = r_world.world_parameters.world_materials.stone_3;
        materials_fields.rocky_slope_complement = r_world.world_parameters.world_materials.stone_3_complement;
    }
    if (bool_3a_large) {
        materials_fields.bedrock_top = r_world.world_parameters.world_materials.stone_4;
        materials_fields.rocky_slope = r_world.world_parameters.world_materials.stone_4;
        materials_fields.rocky_slope_complement = r_world.world_parameters.world_materials.stone_4_complement;
    }

    // Bedrock Middle
    if (bool_3b_large) materials_fields.bedrock_middle = r_world.world_parameters.world_materials.stone_1;
    else if (bool_2a_large) materials_fields.bedrock_middle = r_world.world_parameters.world_materials.stone_4;
    else if (bool_1b) materials_fields.bedrock_middle = r_world.world_parameters.world_materials.stone_3;
    else materials_fields.bedrock_middle = r_world.world_parameters.world_materials.stone_2;

    // Bedrock Bottom
    if (bool_2a) materials_fields.bedrock_bottom = r_world.world_parameters.world_materials.stone_deep_2;
    else materials_fields.bedrock_bottom = r_world.world_parameters.world_materials.stone_deep_1;

    // Ocean
    if (bool_3a_large) materials_fields.ocean_soil = r_world.world_parameters.world_materials.soil_ocean_2;
    else materials_fields.ocean_soil = r_world.world_parameters.world_materials.soil_ocean_1;

    return materials_fields;
}
