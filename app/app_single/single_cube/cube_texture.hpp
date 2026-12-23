#pragma once

#include "../../app_config.hpp"

#include <cstdint>
#include <map>

struct AtlasPositionUV {
    int u;
    int v;
};

// The texture of a given cube. NOTE: cubes with more than one texture are handled manually in `cube_primitive`.
enum class CubeTexture {

    // Soils
    PeatyDirt,
    LoamyDirt,
    SiltyDirt,
    SandyDirt,
    CoarseSand,
    VolcanicSand,
    Gravel,
    Snow,
    Salt,

    // Differentiated Stones
    Slate,
    Shale,
    Basalt,
    Limestone,
    Sandstone,
    Granite,

    // Undifferentiated Stones
    IcyAsteroid,
    CarbonAsteroid,
    StoneyAsteroid,
    MetalicAsteroid,
    Olivine,

    // Ices
    Obsidian,
    DryIce,
    WaterIce,
    ExoticIce,

    // Liquids
    SaltWater,
    FreshWater,
    Hydrocarbon,
    Lava,

    // GrayScale
    Powder_Grayscale,
    Plasma_Grayscale,
    SoftPlanks_Grayscale,
    FirmPlanks_Grayscale,
    HardPlanks_Grayscale,
    GrassTop_Grayscale,
    LightBulb_Grayscale,
    Concrete_Grayscale,
    Plastic_Grayscale,
    NeedleLeaf_Grayscale,
    BroadLeaf_Grayscale,
    SmallLeaf_Grayscale,
    PalmLeaf_Grayscale,

    // Wood
    SoftLog,
    FirmLog,
    HardLog,
    SoftSticks,
    FirmSticks,
    HardSticks,

    Steel,
    Copper,
    Silver,
    Gold,
    SteelScaffolding,
    CopperWires,
    SilverWires,
    GoldWires,
    Glass,
};

inline const std::map<CubeTexture, std::uint8_t> CubeTexture_To_TextureIndex {

    // Column 1
    {CubeTexture::PeatyDirt, 0},
    {CubeTexture::LoamyDirt, 16},
    {CubeTexture::SiltyDirt, 32},
    {CubeTexture::SandyDirt, 48},
    {CubeTexture::CoarseSand, 64},
    {CubeTexture::VolcanicSand, 80},
    {CubeTexture::Gravel, 96},
    {CubeTexture::Snow, 112},
    {CubeTexture::Salt, 128},
    {CubeTexture::Slate, 144},
    {CubeTexture::Shale, 160},
    {CubeTexture::Basalt, 176},
    {CubeTexture::Limestone, 192},
    {CubeTexture::Sandstone, 208},
    {CubeTexture::Granite, 224},
    // {CubeTexture::PeatyDirt, 240},

    // Column 2
    {CubeTexture::IcyAsteroid, 1},
    {CubeTexture::CarbonAsteroid, 17},
    {CubeTexture::StoneyAsteroid, 33},
    {CubeTexture::MetalicAsteroid, 49},
    {CubeTexture::Olivine, 65},
    {CubeTexture::Obsidian, 81},
    {CubeTexture::DryIce, 97},
    {CubeTexture::WaterIce, 113},
    {CubeTexture::ExoticIce, 129},
    {CubeTexture::SaltWater, 145},
    {CubeTexture::FreshWater, 161},
    {CubeTexture::Hydrocarbon, 177},
    {CubeTexture::Lava, 193},
    // {CubeTexture::PeatyDirt, 209},
    // {CubeTexture::PeatyDirt, 225},
    // {CubeTexture::PeatyDirt, 241},

    // Column 3
    {CubeTexture::Powder_Grayscale, 2},
    {CubeTexture::Plasma_Grayscale, 18},
    {CubeTexture::SoftPlanks_Grayscale, 34},
    {CubeTexture::FirmPlanks_Grayscale, 50},
    {CubeTexture::HardPlanks_Grayscale, 66},
    {CubeTexture::GrassTop_Grayscale, 82},
    {CubeTexture::LightBulb_Grayscale, 98},
    {CubeTexture::Concrete_Grayscale, 114},
    {CubeTexture::Plastic_Grayscale, 130},
    {CubeTexture::NeedleLeaf_Grayscale, 146},
    {CubeTexture::BroadLeaf_Grayscale, 162},
    {CubeTexture::SmallLeaf_Grayscale, 178},
    {CubeTexture::PalmLeaf_Grayscale, 194},
    // {CubeTexture::PeatyDirt, 210},
    // {CubeTexture::PeatyDirt, 226},
    // {CubeTexture::PeatyDirt, 242},

    // Column 4
    {CubeTexture::SoftLog, 3},
    {CubeTexture::FirmLog, 19},
    {CubeTexture::HardLog, 35},
    {CubeTexture::SoftSticks, 51},
    {CubeTexture::FirmSticks, 67},
    {CubeTexture::HardSticks, 83},
    // {CubeTexture::PeatyDirt, 99},
    // {CubeTexture::PeatyDirt, 115},
    // {CubeTexture::PeatyDirt, 131},
    // {CubeTexture::PeatyDirt, 147},
    // {CubeTexture::PeatyDirt, 163},
    // {CubeTexture::PeatyDirt, 179},
    // {CubeTexture::PeatyDirt, 195},
    // {CubeTexture::PeatyDirt, 211},
    // {CubeTexture::PeatyDirt, 227},
    // {CubeTexture::PeatyDirt, 243},

    // Column 5
    {CubeTexture::Steel, 4},
    {CubeTexture::Copper, 20},
    {CubeTexture::Silver, 36},
    {CubeTexture::Gold, 52},
    {CubeTexture::CopperWires, 68},
    {CubeTexture::SilverWires, 84},
    {CubeTexture::GoldWires, 100},
    {CubeTexture::SteelScaffolding, 116},
    {CubeTexture::Glass, 132},
};

AtlasPositionUV getAtlasTextureUVs(const CubeTexture& cube_texture);

/*
1 peaty dirt
2 loamy dirt
3 silty dirt
4 sandy dirt
5 coarse sand
6 volcanic sand
7 gravel
8 snow
9 salt
0 white dust (very light gray, lunar peaks)
1 gray dust (lunar slopes/ridges)
2 black dust (really just dark gray, lunar basins)
3 brown dust (still mostly gray)
4 red dust (crimson, not orange)
5 sulfur (yellow dust)
6 fine sand (orange dust)
*/

/*
1 slate
2 shale
3 basalt
4 limestone
5 sandstone
6 granite
7 Dark Chondrite (carbonous)
8 Shiny Chondrite (metalic)
9 Dull Chondrite (stoney, default)
0 Olivine (greenish asteroid)
1
2
3
4
5
6
*/