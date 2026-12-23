#pragma once

#include "cube.hpp"
#include "cube_texture.hpp"

#include "../common_utility/utility_primitive.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_structs.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <cstdint>
#include <array>  // Line added by Claude Code. (Entry 46) (std::array is_solid; GCC doesn't get it transitively)
#include <optional>  // Line added by Claude Code. (Entry 46) (std::optional cube_texture; same)

enum class Overlay {
    NONE,
    GrassSide,
    LogTop,
    SpotlightBulb,
};

enum class CubeGroup {
    Solid,
    Loose,
    Fluid,
    Gas,
    All,
};

struct FallsInValues {
    int cube_fall_cooldown;  // How many frames to wait before the falling action occurs.
};

struct SpreadsInValues {
    int cube_spread_cooldown;  // How many frames to wait before the falling action occurs.
    int cube_spread_height;  // How high must this cube be before it can spread.
};

enum class CubeMoveThroughType {
    passable,  // Player can walk through this.
    impassable,  // Player cannot pass through this.
    climable,  // Player can climb/swim/sink/float through this.
    climableAndStandable // Player can climb/swim/sink/float through this, AND stand on top of it.
};

struct CubePlayerInteraction {
    float horizontal_speed_modifier = 1.0f;  // 1.0 = No Change; <1.0 = Player Moves Slower; -1.0 = Inverse (Sink vs. Float)
    CubeMoveThroughType move_through_type = CubeMoveThroughType::impassable;
    float vertical_speed_modifier = 1.0f;
    float sink_float_rate = 0.0;
};

// Cube data that is shared for a given CubeId, even for cubes with a different CubePositionInWorld.
struct CubeParameters {

    // Cube Identification
    CubeId                      cube_id;                             // Cube Identification number.
    std::string                 cube_name = "null";
    std::string                 cube_description = "null";

    // Texture Info
    bool                        is_translucent = false;                // Is this cube translucent or transparent?
    bool                        is_alpha = false;
    std::optional<CubeTexture>  cube_texture[6]; // Cube texture [top, bottom, front, back, left, right].

    // Color
    TintName        tint = TintName::NONE;
    Overlay         overlay = Overlay::NONE;

    // Lighting Info
    bool            is_glowing = false;
    bool            is_fluorescent = false;
    std::uint8_t    emission_red_level = 0;                // Artificial red light emission from this cube.
    std::uint8_t    emission_green_level = 0;              // Artificial green light emission from this cube.
    std::uint8_t    emission_blue_level = 0;               // Artificial blue light emission from this cube.
    std::uint8_t    emission_black_level = 0;              // Artificial black light emission from this cube.
    std::uint8_t    spotlight_range = 0;                   // Spotlight ray length.
    std::uint8_t    spotlight_width = 0;                   // Spotlight ray width.
    bool            is_shiney = false;  // whether to use smooth lighting 

    // Physics Info
    std::map<CubeId, FallsInValues>     CubeId_To_CubeFallsIn_Map = {};
    std::map<CubeId, SpreadsInValues>   CubeId_To_CubeSpreadsIn_Map = {};
    bool                                is_liquid = false;
    bool                                is_half = false;
    uint8_t                             minimum_neighbors_for_stability = 0;
    CubeGroup                           cube_group;
    CubeId half_version_id;
    CubeId full_version_id;
    // add an 'evaporation chance' value, which controls how fast water will evaporate on this cube.
    // add a 'drain chance' value, which controls whether water will drain though this cube if has an air cube below it
    CubePlayerInteraction cube_player_interaction;
};

// Cube Can Be Sloped: whether this cube becomes a slope when placed with half geometry (used by placement and the inventory/hotbar icons)  // Line added by Claude Code. (Entry 37)
inline bool cubeCanBeSloped(const CubeParameters& cube_parameters) {  // Line added by Claude Code. (Entry 37)
    bool is_spotlight = cube_parameters.cube_id == CubeId::Spotlight || cube_parameters.cube_id == CubeId::Spotlight_Red;  // Line added by Claude Code. (Entry 37) (spotlights keep their look direction)
    return (cube_parameters.cube_group == CubeGroup::Solid || cube_parameters.cube_group == CubeGroup::Loose) && !is_spotlight;  // Line added by Claude Code. (Entry 37)
}  // Line added by Claude Code. (Entry 37)

inline CubePlayerInteraction buildCubePlayerInteraction(float horizontal_speed_modifier, CubeMoveThroughType move_through_type, float vertical_speed_modifier, float sink_float_rate) {
    return CubePlayerInteraction{
        .horizontal_speed_modifier = horizontal_speed_modifier,
        .move_through_type = move_through_type,
        .vertical_speed_modifier = vertical_speed_modifier,
        .sink_float_rate = sink_float_rate,
    };
}

inline CubeParameters buildGasCubeParameters(CubeId cube_id, std::string cube_name, std::optional<CubeTexture> texture, TintName tint, bool is_air, bool is_glowing=false, uint8_t r=0, uint8_t g=0, uint8_t b=0, uint8_t bk=0) {
    CubeMoveThroughType move = CubeMoveThroughType::climable;
    if (cube_id == CubeId::Plasma_Cold) move = CubeMoveThroughType::climableAndStandable;
    CubePlayerInteraction interact = buildCubePlayerInteraction(1.0f, CubeMoveThroughType::passable, 1.0f, 0.0f);
    if (cube_id != CubeId::Air) interact = buildCubePlayerInteraction(0.5f, move, 0.1f, -0.1f);
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="Null.", .is_translucent=is_air, .is_alpha=is_air, .cube_texture={texture, texture, texture, texture, texture, texture}, .tint=tint, .overlay=Overlay::NONE,
        .is_glowing=is_glowing, .is_fluorescent=false, .emission_red_level=r, .emission_green_level=g, .emission_blue_level=b, .emission_black_level=bk, .spotlight_range=0, .spotlight_width=0,
        .CubeId_To_CubeFallsIn_Map={}, 
        .CubeId_To_CubeSpreadsIn_Map={}, 
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=0, .cube_group=CubeGroup::Gas, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=interact,
    };
}

inline CubeParameters buildSoilCubeParameters(CubeId cube_id, std::string cube_name, CubeTexture dirt, CubeTexture top, Overlay grass_overlay, uint8_t neighbors_stability, int spread_height, TintName tint=TintName::NONE, bool is_shiney=false) {
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="Null.", .is_translucent=false, .is_alpha=false, .cube_texture={top, dirt, dirt, dirt, dirt, dirt}, .tint=tint, .overlay=grass_overlay,
        .is_glowing=false, .is_fluorescent=false, .emission_red_level=0, .emission_green_level=0, .emission_blue_level=0, .emission_black_level=0, .spotlight_range=0, .spotlight_width=0, .is_shiney=is_shiney,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}}, 
        .CubeId_To_CubeSpreadsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH, 2}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3, spread_height}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3, spread_height}}}, 
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=neighbors_stability, .cube_group=CubeGroup::Loose, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f),
    };
}

inline CubeParameters buildPowderCubeParameters(CubeId cube_id, std::string cube_name, TintName tint, uint8_t neighbors_stability, int spread_height) {
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="Null.", .is_translucent=false, .is_alpha=false, .cube_texture={CubeTexture::Powder_Grayscale, CubeTexture::Powder_Grayscale, CubeTexture::Powder_Grayscale, CubeTexture::Powder_Grayscale, CubeTexture::Powder_Grayscale, CubeTexture::Powder_Grayscale}, .tint=tint, .overlay=Overlay::NONE,
        .is_glowing=false, .is_fluorescent=false, .emission_red_level=0, .emission_green_level=0, .emission_blue_level=0, .emission_black_level=0, .spotlight_range=0, .spotlight_width=0,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}}, 
        .CubeId_To_CubeSpreadsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH, 2}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::Lava_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::Hydrocarbon_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3, spread_height}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3, spread_height}}, {CubeId::Lava_Full, {CUBE_FALL_SPEED_EARTH * 5, spread_height}}, {CubeId::Hydrocarbon_Full, {CUBE_FALL_SPEED_EARTH * 4, spread_height}}}, 
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=neighbors_stability, .cube_group=CubeGroup::Loose, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f),
    };
}

inline CubeParameters buildStoneCubeParameters(CubeId cube_id, std::string cube_name, CubeTexture cube_texture, uint8_t neighbors_stability, bool is_shiney=false) {
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="Null.", .is_translucent=false, .is_alpha=false, .cube_texture={cube_texture, cube_texture, cube_texture, cube_texture, cube_texture, cube_texture}, .tint=TintName::NONE, .overlay=Overlay::NONE,
        .is_glowing=false, .is_fluorescent=false, .emission_red_level=0, .emission_green_level=0, .emission_blue_level=0, .emission_black_level=0, .spotlight_range=0, .spotlight_width=0, .is_shiney=is_shiney,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Lava_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Hydrocarbon_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::Lava_Full, {CUBE_FALL_SPEED_EARTH * 5}}, {CubeId::Hydrocarbon_Full, {CUBE_FALL_SPEED_EARTH * 4}}}, 
        .CubeId_To_CubeSpreadsIn_Map = {},
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=neighbors_stability, .cube_group=CubeGroup::Solid, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f),
    };
}

inline CubeParameters buildAsteroidCubeParameters(CubeId cube_id, std::string cube_name, CubeTexture cube_texture, uint8_t neighbors_stability, int spread_height) {
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="Null.", .is_translucent=false, .is_alpha=false, .cube_texture={cube_texture, cube_texture, cube_texture, cube_texture, cube_texture, cube_texture}, .tint=TintName::NONE, .overlay=Overlay::NONE,
        .is_glowing=false, .is_fluorescent=false, .emission_red_level=0, .emission_green_level=0, .emission_blue_level=0, .emission_black_level=0, .spotlight_range=0, .spotlight_width=0,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Lava_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Hydrocarbon_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::Lava_Full, {CUBE_FALL_SPEED_EARTH * 5}}, {CubeId::Hydrocarbon_Full, {CUBE_FALL_SPEED_EARTH * 4}}}, 
        .CubeId_To_CubeSpreadsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH, 2}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::Lava_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::Hydrocarbon_Half, {CUBE_FALL_SPEED_EARTH, spread_height}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3, spread_height}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3, spread_height}}, {CubeId::Lava_Full, {CUBE_FALL_SPEED_EARTH * 5, spread_height}}, {CubeId::Hydrocarbon_Full, {CUBE_FALL_SPEED_EARTH * 4, spread_height}}},
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=neighbors_stability, .cube_group=CubeGroup::Solid, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f),
    };
}

inline CubeParameters buildLiquidCubeParameters(CubeId cube_id, std::string cube_name, CubeId full_cube_id, CubeId half_cube_id, CubeTexture cube_texture, bool is_translucent, bool is_half, int flow_speed, bool is_fluorescent, bool is_glowing=false, uint8_t r=0, uint8_t g=0, uint8_t b=0, uint8_t bk=0) {
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="Null.", .is_translucent=is_translucent, .is_alpha=false, .cube_texture={cube_texture, cube_texture, cube_texture, cube_texture, cube_texture, cube_texture}, .tint=TintName::NONE,
        .is_glowing=is_glowing, .is_fluorescent=is_fluorescent, .emission_red_level=r, .emission_green_level=g, .emission_blue_level=b, .emission_black_level=bk, .spotlight_range=0, .spotlight_width=0,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {half_cube_id, {CUBE_FALL_SPEED_EARTH}}},
        .CubeId_To_CubeSpreadsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH, flow_speed}}},
        .is_liquid=true, .is_half=is_half, .minimum_neighbors_for_stability=27, .cube_group=CubeGroup::Fluid, .half_version_id=half_cube_id, .full_version_id=full_cube_id, .cube_player_interaction=buildCubePlayerInteraction(0.5f, CubeMoveThroughType::climable, 0.2f, -2.0f),
    };
}

inline CubeParameters buildWoodCubeParameters(CubeId cube_id, std::string cube_name, TintName tint, CubeTexture top, CubeTexture side, bool is_alpha, Overlay overlay, CubePlayerInteraction cubeinteraction) {
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="", .is_translucent=false, .is_alpha=is_alpha, .cube_texture={top, top, side, side, side, side}, .tint=tint, .overlay=overlay,
        .is_glowing=false, .is_fluorescent=false, .emission_red_level=0, .emission_green_level=0, .emission_blue_level=0, .emission_black_level=0, .spotlight_range=0, .spotlight_width=0,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Hydrocarbon_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Lava_Half, {CUBE_FALL_SPEED_EARTH}}},
        .CubeId_To_CubeSpreadsIn_Map={},
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=2, .cube_group=CubeGroup::Solid, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=cubeinteraction,
    };
}

inline CubeParameters buildLeafCubeParameters(CubeId cube_id, std::string cube_name, TintName tint, CubeTexture texture) {
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="", .is_translucent=false, .is_alpha=true, .cube_texture={texture, texture, texture, texture, texture, texture}, .tint=tint, .overlay=Overlay::NONE,
        .is_glowing=false, .is_fluorescent=false, .emission_red_level=0, .emission_green_level=0, .emission_blue_level=0, .emission_black_level=0, .spotlight_range=0, .spotlight_width=0,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Hydrocarbon_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Lava_Half, {CUBE_FALL_SPEED_EARTH}}},
        .CubeId_To_CubeSpreadsIn_Map={},
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=2, .cube_group=CubeGroup::Solid, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=buildCubePlayerInteraction(0.8f, CubeMoveThroughType::passable, 1.0f, 0.0f),
    };
}

inline CubeParameters buildLightBulbParameters(CubeId cube_id, std::string cube_name, TintName tint, uint8_t spotlight_range=0, uint8_t r=0, uint8_t g=0, uint8_t b=0, uint8_t bk=0, CubeTexture cube_texture=CubeTexture::LightBulb_Grayscale, Overlay overlay = Overlay::NONE) {
    //CubeTexture texture[6];
    
    //if (spotlight_range > 0) texture[6] = {cube_texture, cube_texture, cube_texture, cube_texture, cube_texture, cube_texture}; // placeholder
    
    return CubeParameters{
        .cube_id=cube_id, .cube_name=cube_name, .cube_description="Null.", .is_translucent=false, .is_alpha=false, .cube_texture={cube_texture, cube_texture, cube_texture, cube_texture, cube_texture, cube_texture}, .tint=tint, .overlay=overlay,
        .is_glowing=false, .is_fluorescent=false, .emission_red_level=r, .emission_green_level=g, .emission_blue_level=b, .emission_black_level=bk, .spotlight_range=spotlight_range, .spotlight_width=0,
        .CubeId_To_CubeFallsIn_Map={{CubeId::Air, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::SaltWater_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Lava_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::Hydrocarbon_Half, {CUBE_FALL_SPEED_EARTH}}, {CubeId::FreshWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::SaltWater_Full, {CUBE_FALL_SPEED_EARTH * 3}}, {CubeId::Lava_Full, {CUBE_FALL_SPEED_EARTH * 5}}, {CubeId::Hydrocarbon_Full, {CUBE_FALL_SPEED_EARTH * 4}}}, 
        .CubeId_To_CubeSpreadsIn_Map = {},
        .is_liquid=false, .is_half=false, .minimum_neighbors_for_stability=3, .cube_group=CubeGroup::Solid, .half_version_id=CubeId::Air, .full_version_id=CubeId::Air, .cube_player_interaction=buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f),
    };
}

inline std::map<CubeId, CubeParameters> CubeId_To_CubeParameters_Map = {

    // Gas / Plasma
    {CubeId::Air, buildGasCubeParameters(CubeId::Air, "Air", std::nullopt, TintName::NONE, true, false)},
    {CubeId::Plasma_White, buildGasCubeParameters(CubeId::Plasma_White, "White Plasma", CubeTexture::Plasma_Grayscale, TintName::White, false, true, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL)},
    {CubeId::Plasma_Red, buildGasCubeParameters(CubeId::Plasma_Red, "Red Plasma", CubeTexture::Plasma_Grayscale, TintName::Red, false, true, MAX_LIGHTING_LEVEL, 0, 0, 0)},
    {CubeId::Plasma_Blue, buildGasCubeParameters(CubeId::Plasma_Blue, "Blue Plasma", CubeTexture::Plasma_Grayscale, TintName::Blue, false, true, 0, 0, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL)},
    {CubeId::Plasma_Cold, buildGasCubeParameters(CubeId::Plasma_Cold, "Cold Plasma", CubeTexture::Plasma_Grayscale, TintName::DarkGray, false, false, 0, 0, 0, 0)},

    // Soils
    {CubeId::PeatyDirt, buildSoilCubeParameters(CubeId::PeatyDirt, "Peaty Dirt", CubeTexture::PeatyDirt, CubeTexture::PeatyDirt, Overlay::NONE, 10, 2)},
    {CubeId::LoamyDirt, buildSoilCubeParameters(CubeId::LoamyDirt, "Loamy Dirt", CubeTexture::LoamyDirt, CubeTexture::LoamyDirt, Overlay::NONE, 11, 2)},
    {CubeId::SiltyDirt, buildSoilCubeParameters(CubeId::SiltyDirt, "Silty Dirt", CubeTexture::SiltyDirt, CubeTexture::SiltyDirt, Overlay::NONE, 9, 3)},
    {CubeId::SandyDirt, buildSoilCubeParameters(CubeId::SandyDirt, "Sandy Dirt", CubeTexture::SandyDirt, CubeTexture::SandyDirt, Overlay::NONE, 15, 2)},
    {CubeId::CoarseSand, buildSoilCubeParameters(CubeId::CoarseSand, "Coarse Sand", CubeTexture::CoarseSand, CubeTexture::CoarseSand, Overlay::NONE, 17, 1)},
    {CubeId::VolcanicSand, buildSoilCubeParameters(CubeId::VolcanicSand, "Volcanic Sand", CubeTexture::VolcanicSand, CubeTexture::VolcanicSand, Overlay::NONE, 18, 1)},
    {CubeId::Gravel, buildSoilCubeParameters(CubeId::Gravel, "Gravel", CubeTexture::Gravel, CubeTexture::Gravel, Overlay::NONE, 20, 1)},
    {CubeId::Snow, buildSoilCubeParameters(CubeId::Snow, "Snow", CubeTexture::Snow, CubeTexture::Snow, Overlay::NONE, 8, 3, TintName::NONE, true)},
    {CubeId::Salt, buildSoilCubeParameters(CubeId::Salt, "Salt", CubeTexture::Salt, CubeTexture::Salt, Overlay::NONE, 19, 1)},

    // Soil-Grass Combinations
    {CubeId::PeatyDirt_LushGrass, buildSoilCubeParameters(CubeId::PeatyDirt_LushGrass, "Peaty Dirt with Lush Grass", CubeTexture::PeatyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 10, 2, TintName::LushGrass)},
    {CubeId::LoamyDirt_LushGrass, buildSoilCubeParameters(CubeId::LoamyDirt_LushGrass, "Loamy Dirt with Lush Grass", CubeTexture::LoamyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 11, 2, TintName::LushGrass)},
    {CubeId::SiltyDirt_LushGrass, buildSoilCubeParameters(CubeId::SiltyDirt_LushGrass, "Silty Dirt with Lush Grass", CubeTexture::SiltyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 9, 3, TintName::LushGrass)},
    {CubeId::SandyDirt_LushGrass, buildSoilCubeParameters(CubeId::SandyDirt_LushGrass, "Sandy Dirt with Lush Grass", CubeTexture::SandyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 15, 2, TintName::LushGrass)},
    // -
    {CubeId::PeatyDirt_DullGrass, buildSoilCubeParameters(CubeId::PeatyDirt_DullGrass, "Peaty Dirt with Dull Grass", CubeTexture::PeatyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 10, 2, TintName::DullGrass)},
    {CubeId::LoamyDirt_DullGrass, buildSoilCubeParameters(CubeId::LoamyDirt_DullGrass, "Loamy Dirt with Dull Grass", CubeTexture::LoamyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 11, 2, TintName::DullGrass)},
    {CubeId::SiltyDirt_DullGrass, buildSoilCubeParameters(CubeId::SiltyDirt_DullGrass, "Silty Dirt with Dull Grass", CubeTexture::SiltyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 9, 3, TintName::DullGrass)},
    {CubeId::SandyDirt_DullGrass, buildSoilCubeParameters(CubeId::SandyDirt_DullGrass, "Sandy Dirt with Dull Grass", CubeTexture::SandyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 15, 2, TintName::DullGrass)},
    // -
    {CubeId::PeatyDirt_DeadGrass, buildSoilCubeParameters(CubeId::PeatyDirt_DeadGrass, "Peaty Dirt with Dead Grass", CubeTexture::PeatyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 10, 2, TintName::DeadGrass)},
    {CubeId::LoamyDirt_DeadGrass, buildSoilCubeParameters(CubeId::LoamyDirt_DeadGrass, "Loamy Dirt with Dead Grass", CubeTexture::LoamyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 11, 2, TintName::DeadGrass)},
    {CubeId::SiltyDirt_DeadGrass, buildSoilCubeParameters(CubeId::SiltyDirt_DeadGrass, "Silty Dirt with Dead Grass", CubeTexture::SiltyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 9, 3, TintName::DeadGrass)},
    {CubeId::SandyDirt_DeadGrass, buildSoilCubeParameters(CubeId::SandyDirt_DeadGrass, "Sandy Dirt with Dead Grass", CubeTexture::SandyDirt, CubeTexture::GrassTop_Grayscale, Overlay::GrassSide, 15, 2, TintName::DeadGrass)},

    // Powders
    {CubeId::FineSand, buildPowderCubeParameters(CubeId::FineSand, "Fine Sand", TintName::FineSand, 27, 1)},
    {CubeId::GlassyDust, buildPowderCubeParameters(CubeId::GlassyDust, "Glassy Dust", TintName::GlassyDust, 27, 1)},
    {CubeId::StoneyDust, buildPowderCubeParameters(CubeId::StoneyDust, "Rocky Dust", TintName::StoneyDust, 27, 1)},
    {CubeId::CarbonDust, buildPowderCubeParameters(CubeId::CarbonDust, "Carbonous Dust", TintName::CarbonDust, 27, 1)},
    {CubeId::FerricDust, buildPowderCubeParameters(CubeId::FerricDust, "Metalic Dust", TintName::FerricDust, 27, 1)},
    {CubeId::SulfurDust, buildPowderCubeParameters(CubeId::SulfurDust, "Sulfuric Dust", TintName::SulfurDust, 27, 1)},
    {CubeId::TholinDust, buildPowderCubeParameters(CubeId::TholinDust, "Tholin Dust", TintName::TholinDust, 27, 1)},
    {CubeId::FrozenDust, buildPowderCubeParameters(CubeId::FrozenDust, "Icy Dust", TintName::FrozenDust, 27, 1)},

    // Differentiated Stones
    {CubeId::Slate, buildStoneCubeParameters(CubeId::Slate, "Slate", CubeTexture::Slate, 3)},
    {CubeId::Shale, buildStoneCubeParameters(CubeId::Shale, "Shale", CubeTexture::Shale, 5)},
    {CubeId::Basalt, buildStoneCubeParameters(CubeId::Basalt, "Basalt", CubeTexture::Basalt, 2)},
    {CubeId::Limestone, buildStoneCubeParameters(CubeId::Limestone, "Limestone", CubeTexture::Limestone, 18)},
    {CubeId::Sandstone, buildStoneCubeParameters(CubeId::Sandstone, "Sandstone", CubeTexture::Sandstone, 16)},
    {CubeId::Granite, buildStoneCubeParameters(CubeId::Granite, "Granite", CubeTexture::Granite, 4)},

    // Undifferentiated Stones
    {CubeId::IcyAsteroid, buildAsteroidCubeParameters(CubeId::IcyAsteroid, "Icy Asteroid", CubeTexture::IcyAsteroid, 5, 3)},
    {CubeId::CarbonAsteroid, buildAsteroidCubeParameters(CubeId::CarbonAsteroid, "Carbonous Asteroid", CubeTexture::CarbonAsteroid, 5, 3)},
    {CubeId::StoneyAsteroid, buildAsteroidCubeParameters(CubeId::StoneyAsteroid, "Rocky Asteroid", CubeTexture::StoneyAsteroid, 5, 3)},
    {CubeId::MetalicAsteroid, buildAsteroidCubeParameters(CubeId::MetalicAsteroid, "Metalic Asteroid", CubeTexture::MetalicAsteroid, 5, 3)},
    {CubeId::Olivine, buildAsteroidCubeParameters(CubeId::Olivine, "Olivine", CubeTexture::Olivine, 5, 3)},

    // Ices
    {CubeId::WaterIce, buildStoneCubeParameters(CubeId::WaterIce, "Water Ice", CubeTexture::WaterIce, 2, true)},
    {CubeId::DryIce, buildStoneCubeParameters(CubeId::DryIce, "Dry Ice", CubeTexture::DryIce, 20, true)},
    {CubeId::ExoticIce, buildStoneCubeParameters(CubeId::ExoticIce, "Exotic Ice", CubeTexture::ExoticIce, 27, true)},
    {CubeId::Obsidian, buildStoneCubeParameters(CubeId::Obsidian, "Obsidian", CubeTexture::Obsidian, 2)},

    // Liquids
    {CubeId::FreshWater_Full, buildLiquidCubeParameters(CubeId::FreshWater_Full, "Fresh Water", CubeId::FreshWater_Full, CubeId::FreshWater_Half, CubeTexture::FreshWater, true, false, 1, true)},
    {CubeId::FreshWater_Half, buildLiquidCubeParameters(CubeId::FreshWater_Half, "Fresh Water Puddle", CubeId::FreshWater_Full, CubeId::FreshWater_Half, CubeTexture::FreshWater, true, true, 1, true)},
    {CubeId::SaltWater_Full, buildLiquidCubeParameters(CubeId::SaltWater_Full, "Salt Water", CubeId::SaltWater_Full, CubeId::SaltWater_Half, CubeTexture::SaltWater, true, false, 1, true)},
    {CubeId::SaltWater_Half, buildLiquidCubeParameters(CubeId::SaltWater_Half, "Salt Water Puddle", CubeId::SaltWater_Full, CubeId::SaltWater_Half, CubeTexture::SaltWater, true, true, 1, true)},
    {CubeId::Hydrocarbon_Full, buildLiquidCubeParameters(CubeId::Hydrocarbon_Full, "Hydrocarbon", CubeId::Hydrocarbon_Full, CubeId::Hydrocarbon_Half, CubeTexture::Hydrocarbon, true, false, 1, true)},
    {CubeId::Hydrocarbon_Half, buildLiquidCubeParameters(CubeId::Hydrocarbon_Half, "Hydrocarbon Puddle", CubeId::Hydrocarbon_Full, CubeId::Hydrocarbon_Half, CubeTexture::Hydrocarbon, true, true, 1, true)},
    {CubeId::Lava_Full, buildLiquidCubeParameters(CubeId::Lava_Full, "Lava", CubeId::Lava_Full, CubeId::Lava_Half, CubeTexture::Lava, false, false, 1, true, true, MAX_LIGHTING_LEVEL, int(MAX_LIGHTING_LEVEL * 0.6f), 0, 0)},
    {CubeId::Lava_Half, buildLiquidCubeParameters(CubeId::Lava_Half, "Lava Puddle", CubeId::Lava_Full, CubeId::Lava_Half, CubeTexture::Lava, false, true, 1, true, true, MAX_LIGHTING_LEVEL, int(MAX_LIGHTING_LEVEL * 0.6f), 0, 0)},

    // Wood
    {CubeId::SoftLog, buildWoodCubeParameters(CubeId::SoftLog, "Soft-Wood Log", TintName::SoftWood, CubeTexture::SoftLog, CubeTexture::SoftLog, false, Overlay::LogTop, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmLog, buildWoodCubeParameters(CubeId::FirmLog, "Firm-Wood Log", TintName::FirmWood, CubeTexture::FirmLog, CubeTexture::FirmLog, false, Overlay::LogTop, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardLog, buildWoodCubeParameters(CubeId::HardLog, "Hard-Wood Log", TintName::HardWood, CubeTexture::HardLog, CubeTexture::HardLog, false, Overlay::LogTop, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftSticks, buildWoodCubeParameters(CubeId::SoftSticks, "Soft-Wood Sticks", TintName::NONE, CubeTexture::SoftSticks, CubeTexture::SoftSticks, true, Overlay::NONE, buildCubePlayerInteraction(0.5f, CubeMoveThroughType::climable, 0.2f, 0.0f))},
    {CubeId::FirmSticks, buildWoodCubeParameters(CubeId::FirmSticks, "Medium-Wood Sticks", TintName::NONE, CubeTexture::FirmSticks, CubeTexture::FirmSticks, true, Overlay::NONE, buildCubePlayerInteraction(0.5f, CubeMoveThroughType::climable, 0.2f, 0.0f))},
    {CubeId::HardSticks, buildWoodCubeParameters(CubeId::HardSticks, "Hard-Wood Sticks", TintName::NONE, CubeTexture::HardSticks, CubeTexture::HardSticks, true, Overlay::NONE, buildCubePlayerInteraction(0.5f, CubeMoveThroughType::climable, 0.2f, 0.0f))},
    {CubeId::SoftPlanks, buildWoodCubeParameters(CubeId::SoftPlanks, "Soft-Wood Planks", TintName::SoftWood, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks, buildWoodCubeParameters(CubeId::FirmPlanks, "Firm-Wood Planks", TintName::FirmWood, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks, buildWoodCubeParameters(CubeId::HardPlanks, "Hard-Wood Planks", TintName::HardWood, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

    // Leaves
    {CubeId::LushConifer, buildLeafCubeParameters(CubeId::LushConifer, "Lush Conifer Leaves", TintName::LeafEvergreen, CubeTexture::NeedleLeaf_Grayscale)},
    {CubeId::LushEvergreen, buildLeafCubeParameters(CubeId::LushEvergreen, "Lush Evergreen Leaves", TintName::LeafEvergreen, CubeTexture::BroadLeaf_Grayscale)},
    {CubeId::LushDeciduous, buildLeafCubeParameters(CubeId::LushDeciduous, "Lush Deciduous Leaves", TintName::LeafDeciduous_Lush, CubeTexture::BroadLeaf_Grayscale)},
    {CubeId::LushDry, buildLeafCubeParameters(CubeId::LushDry, "Lush Dry Leaves", TintName::LeafDry_Lush, CubeTexture::SmallLeaf_Grayscale)},
    {CubeId::LushPalm, buildLeafCubeParameters(CubeId::LushPalm, "Lush Palm Leaves", TintName::LeafPalm, CubeTexture::PalmLeaf_Grayscale)},
    {CubeId::DullDeciduous, buildLeafCubeParameters(CubeId::DullDeciduous, "Dull Deciduous Leaves", TintName::LeafDeciduous_Dull, CubeTexture::BroadLeaf_Grayscale)},
    {CubeId::DeadConifer, buildLeafCubeParameters(CubeId::DeadConifer, "Dead Conifer Leaves", TintName::Leaf_Dead, CubeTexture::NeedleLeaf_Grayscale)},
    {CubeId::DeadEvergreen, buildLeafCubeParameters(CubeId::DeadEvergreen, "Dead Evergreen Leaves", TintName::Leaf_Dead, CubeTexture::BroadLeaf_Grayscale)},
    {CubeId::DeadDeciduous, buildLeafCubeParameters(CubeId::DeadDeciduous, "Dead Deciduous Leaves", TintName::Leaf_Dead, CubeTexture::BroadLeaf_Grayscale)},
    {CubeId::DeadDry, buildLeafCubeParameters(CubeId::DeadDry, "Dead Dry Leaves", TintName::Leaf_Dead, CubeTexture::SmallLeaf_Grayscale)},
    {CubeId::DeadPalm, buildLeafCubeParameters(CubeId::DeadPalm, "Dead Palm Leaves", TintName::Leaf_Dead, CubeTexture::PalmLeaf_Grayscale)},

    // Lights 
    {CubeId::Spotlight, buildLightBulbParameters(CubeId::Spotlight, "White Spotlight", TintName::White, 30, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, 0, CubeTexture::Steel, Overlay::SpotlightBulb)},
    {CubeId::Spotlight_Red, buildLightBulbParameters(CubeId::Spotlight_Red, "Red Spotlight", TintName::Red, 30, MAX_LIGHTING_LEVEL, 0, 0, 0, CubeTexture::Steel, Overlay::SpotlightBulb)},
    {CubeId::LightBulb_Red, buildLightBulbParameters(CubeId::LightBulb_Red, "Red Lightbulb", TintName::Red, 0, MAX_LIGHTING_LEVEL, 0, 0, 0)},
    {CubeId::LightBulb_Green, buildLightBulbParameters(CubeId::LightBulb_Green, "Green Lightbulb", TintName::Green, 0, 0, MAX_LIGHTING_LEVEL, 0, 0)},
    {CubeId::LightBulb_Blue, buildLightBulbParameters(CubeId::LightBulb_Blue, "Blue Lightbulb", TintName::Blue, 0, 0, 0, MAX_LIGHTING_LEVEL, 0)},
    {CubeId::LightBulb_Yellow, buildLightBulbParameters(CubeId::LightBulb_Yellow, "Yellow Lightbulb", TintName::Yellow, 0, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, 0, 0)},
    {CubeId::LightBulb_Cyan, buildLightBulbParameters(CubeId::LightBulb_Cyan, "Cyan Lightbulb", TintName::Cyan, 0, 0, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, 0)},
    {CubeId::LightBulb_Magenta, buildLightBulbParameters(CubeId::LightBulb_Magenta, "Magenta Lightbulb", TintName::Magenta, 0, MAX_LIGHTING_LEVEL, 0, MAX_LIGHTING_LEVEL, 0)},
    {CubeId::LightBulb_Orange, buildLightBulbParameters(CubeId::LightBulb_Orange, "Orange Lightbulb", TintName::Orange, 0, MAX_LIGHTING_LEVEL, int(MAX_LIGHTING_LEVEL * 0.6f), 0, 0)},
    {CubeId::LightBulb_LightBlue, buildLightBulbParameters(CubeId::LightBulb_LightBlue, "Azure Lightbulb", TintName::Azure, 0, 0, int(MAX_LIGHTING_LEVEL * 0.6f), MAX_LIGHTING_LEVEL, 0)},
    {CubeId::LightBulb_Purple, buildLightBulbParameters(CubeId::LightBulb_Purple, "Purple Lightbulb", TintName::Purple, 0, int(MAX_LIGHTING_LEVEL * 0.6f), 0, MAX_LIGHTING_LEVEL, 0)},
    {CubeId::LightBulb_White, buildLightBulbParameters(CubeId::LightBulb_White, "White Lightbulb", TintName::White, 0, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, MAX_LIGHTING_LEVEL, 0)},
    {CubeId::LightBulb_Black, buildLightBulbParameters(CubeId::LightBulb_Black, "Black Lightbulb", TintName::Black, 0, 0, 0, int(MAX_LIGHTING_LEVEL * 0.5f), MAX_LIGHTING_LEVEL)},

    // Metals
    {CubeId::Steel, buildWoodCubeParameters(CubeId::Steel, "Steel", TintName::NONE, CubeTexture::Steel, CubeTexture::Steel, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Copper, buildWoodCubeParameters(CubeId::Copper, "Copper", TintName::NONE, CubeTexture::Copper, CubeTexture::Copper, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Silver, buildWoodCubeParameters(CubeId::Silver, "Silver", TintName::NONE, CubeTexture::Silver, CubeTexture::Silver, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Gold, buildWoodCubeParameters(CubeId::Gold, "Gold", TintName::NONE, CubeTexture::Gold, CubeTexture::Gold, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SteelScaffolding, buildWoodCubeParameters(CubeId::SteelScaffolding, "Steel Scaffolding", TintName::NONE, CubeTexture::SteelScaffolding, CubeTexture::SteelScaffolding, true, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::climableAndStandable, 0.1f, 0.0f))},
    {CubeId::CopperWires, buildWoodCubeParameters(CubeId::CopperWires, "Copper Wire", TintName::NONE, CubeTexture::CopperWires, CubeTexture::CopperWires, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SilverWires, buildWoodCubeParameters(CubeId::SilverWires, "Silver Wire", TintName::NONE, CubeTexture::SilverWires, CubeTexture::SilverWires, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::GoldWires, buildWoodCubeParameters(CubeId::GoldWires, "Gold Wire", TintName::NONE, CubeTexture::GoldWires, CubeTexture::GoldWires, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

    {CubeId::Glass, buildWoodCubeParameters(CubeId::Glass, "Glass", TintName::NONE, CubeTexture::Glass, CubeTexture::Glass, true, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

    // Wood Colored
    {CubeId::SoftPlanks_White, buildWoodCubeParameters(CubeId::SoftPlanks_White, "White Soft-Wood Planks", TintName::White, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_LightGray, buildWoodCubeParameters(CubeId::SoftPlanks_LightGray, "Light Gray Soft-Wood Planks", TintName::LightGray, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_DarkGray, buildWoodCubeParameters(CubeId::SoftPlanks_DarkGray, "Dark Gray Soft-Wood Planks", TintName::DarkGray, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Black, buildWoodCubeParameters(CubeId::SoftPlanks_Black, "Black Soft-Wood Planks", TintName::Black, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    // -
    {CubeId::SoftPlanks_Red, buildWoodCubeParameters(CubeId::SoftPlanks_Red, "Red Soft-Wood Planks", TintName::Red, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Orange, buildWoodCubeParameters(CubeId::SoftPlanks_Orange, "Orange Soft-Wood Planks", TintName::Orange, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Yellow, buildWoodCubeParameters(CubeId::SoftPlanks_Yellow, "Yellow Soft-Wood Planks", TintName::Yellow, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Green, buildWoodCubeParameters(CubeId::SoftPlanks_Green, "Green Soft-Wood Planks", TintName::Green, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Cyan, buildWoodCubeParameters(CubeId::SoftPlanks_Cyan, "Cyan Soft-Wood Planks", TintName::Cyan, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Azure, buildWoodCubeParameters(CubeId::SoftPlanks_Azure, "Azure Soft-Wood Planks", TintName::Azure, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Blue, buildWoodCubeParameters(CubeId::SoftPlanks_Blue, "Blue Soft-Wood Planks", TintName::Blue, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Purple, buildWoodCubeParameters(CubeId::SoftPlanks_Purple, "Purple Soft-Wood Planks", TintName::Purple, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Magenta, buildWoodCubeParameters(CubeId::SoftPlanks_Magenta, "Magenta Soft-Wood Planks", TintName::Magenta, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    // -
    {CubeId::SoftPlanks_Pink, buildWoodCubeParameters(CubeId::SoftPlanks_Pink, "Pink Soft-Wood Planks", TintName::Pink, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Crimson, buildWoodCubeParameters(CubeId::SoftPlanks_Crimson, "Crimson Soft-Wood Planks", TintName::Crimson, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Beige, buildWoodCubeParameters(CubeId::SoftPlanks_Beige, "Beige Soft-Wood Planks", TintName::Beige, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Brown, buildWoodCubeParameters(CubeId::SoftPlanks_Brown, "Brown Soft-Wood Planks", TintName::Brown, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Olive, buildWoodCubeParameters(CubeId::SoftPlanks_Olive, "Olive Soft-Wood Planks", TintName::Olive, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Evergreen, buildWoodCubeParameters(CubeId::SoftPlanks_Evergreen, "Evergreen Soft-Wood Planks", TintName::Evergreen, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::SoftPlanks_Navy, buildWoodCubeParameters(CubeId::SoftPlanks_Navy, "Navy Soft-Wood Planks", TintName::Navy, CubeTexture::SoftPlanks_Grayscale, CubeTexture::SoftPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

    // Concrete Colored
    {CubeId::Concrete_White, buildWoodCubeParameters(CubeId::Concrete_White, "White Concrete", TintName::White, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_LightGray, buildWoodCubeParameters(CubeId::Concrete_LightGray, "Light Gray Concrete", TintName::LightGray, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_DarkGray, buildWoodCubeParameters(CubeId::Concrete_DarkGray, "Dark Gray Concrete", TintName::DarkGray, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Black, buildWoodCubeParameters(CubeId::Concrete_Black, "Black Concrete", TintName::Black, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    // -
    {CubeId::Concrete_Red, buildWoodCubeParameters(CubeId::Concrete_Red, "Red Concrete", TintName::Red, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Orange, buildWoodCubeParameters(CubeId::Concrete_Orange, "Orange Concrete", TintName::Orange, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Yellow, buildWoodCubeParameters(CubeId::Concrete_Yellow, "Yellow Concrete", TintName::Yellow, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Green, buildWoodCubeParameters(CubeId::Concrete_Green, "Green Concrete", TintName::Green, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Cyan, buildWoodCubeParameters(CubeId::Concrete_Cyan, "Cyan Concrete", TintName::Cyan, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Azure, buildWoodCubeParameters(CubeId::Concrete_Azure, "Azure Concrete", TintName::Azure, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Blue, buildWoodCubeParameters(CubeId::Concrete_Blue, "Blue Concrete", TintName::Blue, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Purple, buildWoodCubeParameters(CubeId::Concrete_Purple, "Purple Concrete", TintName::Purple, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Magenta, buildWoodCubeParameters(CubeId::Concrete_Magenta, "Magenta Concrete", TintName::Magenta, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    // -
    {CubeId::Concrete_Pink, buildWoodCubeParameters(CubeId::Concrete_Pink, "Pink Concrete", TintName::Pink, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Crimson, buildWoodCubeParameters(CubeId::Concrete_Crimson, "Crimson Concrete", TintName::Crimson, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Beige, buildWoodCubeParameters(CubeId::Concrete_Beige, "Beige Concrete", TintName::Beige, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Brown, buildWoodCubeParameters(CubeId::Concrete_Brown, "Brown Concrete", TintName::Brown, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Olive, buildWoodCubeParameters(CubeId::Concrete_Olive, "Olive Concrete", TintName::Olive, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Evergreen, buildWoodCubeParameters(CubeId::Concrete_Evergreen, "Evergreen Concrete", TintName::Evergreen, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Concrete_Navy, buildWoodCubeParameters(CubeId::Concrete_Navy, "Navy Concrete", TintName::Navy, CubeTexture::Concrete_Grayscale, CubeTexture::Concrete_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

    // Plastic Colored
    {CubeId::Plastic_White, buildWoodCubeParameters(CubeId::Plastic_White, "White Plastic", TintName::White, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_LightGray, buildWoodCubeParameters(CubeId::Plastic_LightGray, "Light Gray Plastic", TintName::LightGray, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_DarkGray, buildWoodCubeParameters(CubeId::Plastic_DarkGray, "Dark Gray Plastic", TintName::DarkGray, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Black, buildWoodCubeParameters(CubeId::Plastic_Black, "Black Plastic", TintName::Black, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    // -
    {CubeId::Plastic_Red, buildWoodCubeParameters(CubeId::Plastic_Red, "Red Plastic", TintName::Red, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Orange, buildWoodCubeParameters(CubeId::Plastic_Orange, "Orange Plastic", TintName::Orange, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Yellow, buildWoodCubeParameters(CubeId::Plastic_Yellow, "Yellow Plastic", TintName::Yellow, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Green, buildWoodCubeParameters(CubeId::Plastic_Green, "Green Plastic", TintName::Green, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Cyan, buildWoodCubeParameters(CubeId::Plastic_Cyan, "Cyan Plastic", TintName::Cyan, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Azure, buildWoodCubeParameters(CubeId::Plastic_Azure, "Azure Plastic", TintName::Azure, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Blue, buildWoodCubeParameters(CubeId::Plastic_Blue, "Blue Plastic", TintName::Blue, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Purple, buildWoodCubeParameters(CubeId::Plastic_Purple, "Purple Plastic", TintName::Purple, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Magenta, buildWoodCubeParameters(CubeId::Plastic_Magenta, "Magenta Plastic", TintName::Magenta, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    // -
    {CubeId::Plastic_Pink, buildWoodCubeParameters(CubeId::Plastic_Pink, "Pink Plastic", TintName::Pink, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Crimson, buildWoodCubeParameters(CubeId::Plastic_Crimson, "Crimson Plastic", TintName::Crimson, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Beige, buildWoodCubeParameters(CubeId::Plastic_Beige, "Beige Plastic", TintName::Beige, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Brown, buildWoodCubeParameters(CubeId::Plastic_Brown, "Brown Plastic", TintName::Brown, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Olive, buildWoodCubeParameters(CubeId::Plastic_Olive, "Olive Plastic", TintName::Olive, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Evergreen, buildWoodCubeParameters(CubeId::Plastic_Evergreen, "Evergreen Plastic", TintName::Evergreen, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::Plastic_Navy, buildWoodCubeParameters(CubeId::Plastic_Navy, "Navy Plastic", TintName::Navy, CubeTexture::Plastic_Grayscale, CubeTexture::Plastic_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

    // Firm-Wood Planks Colored
    {CubeId::FirmPlanks_White, buildWoodCubeParameters(CubeId::FirmPlanks_White, "White Firm-Wood Planks", TintName::White, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_LightGray, buildWoodCubeParameters(CubeId::FirmPlanks_LightGray, "Light Gray Firm-Wood Planks", TintName::LightGray, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_DarkGray, buildWoodCubeParameters(CubeId::FirmPlanks_DarkGray, "Dark Gray Firm-Wood Planks", TintName::DarkGray, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Black, buildWoodCubeParameters(CubeId::FirmPlanks_Black, "Black Firm-Wood Planks", TintName::Black, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Red, buildWoodCubeParameters(CubeId::FirmPlanks_Red, "Red Firm-Wood Planks", TintName::Red, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Orange, buildWoodCubeParameters(CubeId::FirmPlanks_Orange, "Orange Firm-Wood Planks", TintName::Orange, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Yellow, buildWoodCubeParameters(CubeId::FirmPlanks_Yellow, "Yellow Firm-Wood Planks", TintName::Yellow, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Green, buildWoodCubeParameters(CubeId::FirmPlanks_Green, "Green Firm-Wood Planks", TintName::Green, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Cyan, buildWoodCubeParameters(CubeId::FirmPlanks_Cyan, "Cyan Firm-Wood Planks", TintName::Cyan, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Azure, buildWoodCubeParameters(CubeId::FirmPlanks_Azure, "Azure Firm-Wood Planks", TintName::Azure, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Blue, buildWoodCubeParameters(CubeId::FirmPlanks_Blue, "Blue Firm-Wood Planks", TintName::Blue, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Purple, buildWoodCubeParameters(CubeId::FirmPlanks_Purple, "Purple Firm-Wood Planks", TintName::Purple, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Magenta, buildWoodCubeParameters(CubeId::FirmPlanks_Magenta, "Magenta Firm-Wood Planks", TintName::Magenta, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Pink, buildWoodCubeParameters(CubeId::FirmPlanks_Pink, "Pink Firm-Wood Planks", TintName::Pink, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Crimson, buildWoodCubeParameters(CubeId::FirmPlanks_Crimson, "Crimson Firm-Wood Planks", TintName::Crimson, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Beige, buildWoodCubeParameters(CubeId::FirmPlanks_Beige, "Beige Firm-Wood Planks", TintName::Beige, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Brown, buildWoodCubeParameters(CubeId::FirmPlanks_Brown, "Brown Firm-Wood Planks", TintName::Brown, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Olive, buildWoodCubeParameters(CubeId::FirmPlanks_Olive, "Olive Firm-Wood Planks", TintName::Olive, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Evergreen, buildWoodCubeParameters(CubeId::FirmPlanks_Evergreen, "Evergreen Firm-Wood Planks", TintName::Evergreen, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::FirmPlanks_Navy, buildWoodCubeParameters(CubeId::FirmPlanks_Navy, "Navy Firm-Wood Planks", TintName::Navy, CubeTexture::FirmPlanks_Grayscale, CubeTexture::FirmPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

    // Hard-Wood Planks Colored
    {CubeId::HardPlanks_White, buildWoodCubeParameters(CubeId::HardPlanks_White, "White Hard-Wood Planks", TintName::White, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_LightGray, buildWoodCubeParameters(CubeId::HardPlanks_LightGray, "Light Gray Hard-Wood Planks", TintName::LightGray, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_DarkGray, buildWoodCubeParameters(CubeId::HardPlanks_DarkGray, "Dark Gray Hard-Wood Planks", TintName::DarkGray, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Black, buildWoodCubeParameters(CubeId::HardPlanks_Black, "Black Hard-Wood Planks", TintName::Black, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Red, buildWoodCubeParameters(CubeId::HardPlanks_Red, "Red Hard-Wood Planks", TintName::Red, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Orange, buildWoodCubeParameters(CubeId::HardPlanks_Orange, "Orange Hard-Wood Planks", TintName::Orange, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Yellow, buildWoodCubeParameters(CubeId::HardPlanks_Yellow, "Yellow Hard-Wood Planks", TintName::Yellow, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Green, buildWoodCubeParameters(CubeId::HardPlanks_Green, "Green Hard-Wood Planks", TintName::Green, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Cyan, buildWoodCubeParameters(CubeId::HardPlanks_Cyan, "Cyan Hard-Wood Planks", TintName::Cyan, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Azure, buildWoodCubeParameters(CubeId::HardPlanks_Azure, "Azure Hard-Wood Planks", TintName::Azure, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Blue, buildWoodCubeParameters(CubeId::HardPlanks_Blue, "Blue Hard-Wood Planks", TintName::Blue, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Purple, buildWoodCubeParameters(CubeId::HardPlanks_Purple, "Purple Hard-Wood Planks", TintName::Purple, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Magenta, buildWoodCubeParameters(CubeId::HardPlanks_Magenta, "Magenta Hard-Wood Planks", TintName::Magenta, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Pink, buildWoodCubeParameters(CubeId::HardPlanks_Pink, "Pink Hard-Wood Planks", TintName::Pink, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Crimson, buildWoodCubeParameters(CubeId::HardPlanks_Crimson, "Crimson Hard-Wood Planks", TintName::Crimson, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Beige, buildWoodCubeParameters(CubeId::HardPlanks_Beige, "Beige Hard-Wood Planks", TintName::Beige, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Brown, buildWoodCubeParameters(CubeId::HardPlanks_Brown, "Brown Hard-Wood Planks", TintName::Brown, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Olive, buildWoodCubeParameters(CubeId::HardPlanks_Olive, "Olive Hard-Wood Planks", TintName::Olive, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Evergreen, buildWoodCubeParameters(CubeId::HardPlanks_Evergreen, "Evergreen Hard-Wood Planks", TintName::Evergreen, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},
    {CubeId::HardPlanks_Navy, buildWoodCubeParameters(CubeId::HardPlanks_Navy, "Navy Hard-Wood Planks", TintName::Navy, CubeTexture::HardPlanks_Grayscale, CubeTexture::HardPlanks_Grayscale, false, Overlay::NONE, buildCubePlayerInteraction(1.0f, CubeMoveThroughType::impassable, 1.0f, 0.0f))},

};

// this was recommended by Claude Code in order to avoid calling CubeId_To_CubeParameters_Map multiple times to check if a block is solid
static const auto solid_table = [] {
    std::array<bool, size_t(CubeId::COUNT)> is_solid{};
    for (const auto& [id, params] : CubeId_To_CubeParameters_Map) is_solid[size_t(id)] = (id != CubeId::Air) && (!params.is_liquid);
    return is_solid;
}();