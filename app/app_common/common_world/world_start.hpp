#pragma once

#include "world.hpp"
#include "world_generate.hpp"
#include "world_generate/plate_center.hpp"

#include "../common_utility/utility_paths.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_primitive.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_chunk/chunk_generate.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_screen/screen.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_utility/png.hpp"

#include <map>

struct LODuvs {
    Vector2F a;
    Vector2F b;
    Vector2F c;
    Vector2F d;
};

LODuvs getLODUVs(WorldLOD world_lod_preset);
void initializeWorldMeshes(World& r_world, bool lod_of_lod=false);
void startWorld(World& r_world, GlobalScreenData& g_screen_data);  // plate centers, also generates LOD

// 0-255
inline std::map<CubeId, Vector3I> CubeId_To_AverageColor_Map = {

    // Gasses
    {CubeId::Air,                   {0, 0, 0}},
    {CubeId::Plasma_White,          {255, 250, 235}},
    {CubeId::Plasma_Red,            {255, 90, 60}},
    {CubeId::Plasma_Blue,           {110, 160, 255}},

    // Soils
    {CubeId::PeatyDirt,             {60, 42, 30}},
    {CubeId::LoamyDirt,             {101, 72, 48}},
    {CubeId::SiltyDirt,             {130, 105, 80}},
    {CubeId::SandyDirt,             {160, 130, 90}},
    {CubeId::CoarseSand,            {190, 165, 120}},
    {CubeId::VolcanicSand,          {int(0.12 * 255), int(0.12 * 255), int(0.196 * 255)}},
    {CubeId::Gravel,                {125, 120, 115}},
    {CubeId::Snow,                  {240, 245, 250}},
    {CubeId::Salt,                  {235, 230, 225}},

    // Powders 
    {CubeId::FineSand,              {int(0.94 * 255), int(0.73 * 255), int(0.49 * 255)}},
    {CubeId::GlassyDust,            {200, 205, 210}},
    {CubeId::StoneyDust,            {140, 135, 130}},
    {CubeId::CarbonDust,            {100, 100, 100}},
    {CubeId::FerricDust,            {int(0.45 * 255), int(0.42 * 255), int(0.38 * 255)}},
    {CubeId::SulfurDust,            {220, 200, 60}},
    {CubeId::TholinDust,            {150, 90, 50}},
    {CubeId::FrozenDust,            {200, 210, 220}}, 

    // Differentiated Stones
    {CubeId::Slate,                 {80, 85, 95}},
    {CubeId::Shale,                 {100, 95, 90}},
    {CubeId::Basalt,                {50, 50, 55}},
    {CubeId::Limestone,             {200, 195, 175}},
    {CubeId::Sandstone,             {195, 160, 110}},
    {CubeId::Granite,               {160, 145, 140}},

    // Undifferentiated Stones
    {CubeId::IcyAsteroid,           {180, 195, 210}},
    {CubeId::CarbonAsteroid,        {50, 48, 45}},
    {CubeId::StoneyAsteroid,        {120, 110, 100}},
    {CubeId::MetalicAsteroid,       {150, 145, 140}},
    {CubeId::Olivine,               {110, 140, 60}},

    // Ices
    {CubeId::WaterIce,              {170, 210, 240}},
    {CubeId::DryIce,                {225, 230, 235}},
    {CubeId::ExoticIce,             {247, 236, 213}},
    {CubeId::Obsidian,              {25, 20, 35}},

    // Liquids
    {CubeId::FreshWater_Full,       {40, 90, 180}},
    {CubeId::FreshWater_Half,       {40, 90, 180}},
    {CubeId::SaltWater_Full,        {25, 65, 140}},
    {CubeId::SaltWater_Half,        {25, 65, 140}},
    {CubeId::Hydrocarbon_Full,      {60, 45, 30}},
    {CubeId::Hydrocarbon_Half,      {60, 45, 30}},
    {CubeId::Lava_Full,             {230, 90, 20}},
    {CubeId::Lava_Half,             {230, 90, 20}},

    // Woods
    {CubeId::SoftLog,               {150, 115, 75}},
    {CubeId::FirmLog,               {110, 80, 50}},
    {CubeId::HardLog,               {75, 55, 35}},
    // -
    {CubeId::SoftSticks,            {160, 125, 85}},
    {CubeId::FirmSticks,            {120, 90, 60}},
    {CubeId::HardSticks,            {85, 62, 40}},
    // -
    {CubeId::SoftPlanks,            {200, 165, 115}},
    {CubeId::FirmPlanks,            {160, 120, 75}},
    {CubeId::HardPlanks,            {110, 75, 45}},

    // Leaves
    {CubeId::LushConifer,           {35, 80, 45}},
    {CubeId::LushEvergreen,         {45, 100, 50}},
    {CubeId::LushDeciduous,         {75, 140, 55}},
    {CubeId::LushDry,               {120, 135, 65}},
    {CubeId::LushPalm,              {90, 155, 60}},
    // -
    {CubeId::DullDeciduous,         {170, 120, 50}},
    // -
    {CubeId::DeadConifer,           {110, 85, 55}},
    {CubeId::DeadEvergreen,         {115, 90, 60}},
    {CubeId::DeadDeciduous,         {130, 95, 60}},
    {CubeId::DeadDry,               {150, 125, 85}},
    {CubeId::DeadPalm,              {140, 115, 75}},

    // Soil-Grass Combinations
    {CubeId::PeatyDirt_LushGrass,   {int(0.41 * 255), int(0.60 * 255), int(0.27 * 255)}},
    {CubeId::LoamyDirt_LushGrass,   {int(0.41 * 255), int(0.60 * 255), int(0.27 * 255)}},
    {CubeId::SiltyDirt_LushGrass,   {int(0.41 * 255), int(0.60 * 255), int(0.27 * 255)}},
    {CubeId::SandyDirt_LushGrass,   {int(0.41 * 255), int(0.60 * 255), int(0.27 * 255)}},
    // -
    {CubeId::PeatyDirt_DullGrass,   {int(0.42 * 255), int(0.50 * 255), int(0.37 * 255)}},
    {CubeId::LoamyDirt_DullGrass,   {int(0.42 * 255), int(0.50 * 255), int(0.37 * 255)}},
    {CubeId::SiltyDirt_DullGrass,   {int(0.42 * 255), int(0.50 * 255), int(0.37 * 255)}},
    {CubeId::SandyDirt_DullGrass,   {int(0.42 * 255), int(0.50 * 255), int(0.37 * 255)}},
    // -
    {CubeId::PeatyDirt_DeadGrass,   {int(0.58 * 255), int(0.51 * 255), int(0.39 * 255)}},
    {CubeId::LoamyDirt_DeadGrass,   {int(0.58 * 255), int(0.51 * 255), int(0.39 * 255)}},
    {CubeId::SiltyDirt_DeadGrass,   {int(0.58 * 255), int(0.51 * 255), int(0.39 * 255)}},
    {CubeId::SandyDirt_DeadGrass,   {int(0.58 * 255), int(0.51 * 255), int(0.39 * 255)}},

    // Lights
    {CubeId::Spotlight,             {240, 240, 220}},
    {CubeId::LightBulb_Red,         {230, 50, 50}},
    {CubeId::LightBulb_Green,       {60, 210, 70}},
    {CubeId::LightBulb_Blue,        {60, 90, 230}},
    {CubeId::LightBulb_Yellow,      {240, 220, 60}},
    {CubeId::LightBulb_Cyan,        {60, 220, 220}},
    {CubeId::LightBulb_Magenta,     {220, 60, 200}},
    {CubeId::LightBulb_Orange,      {240, 140, 40}},
    {CubeId::LightBulb_LightBlue,   {130, 190, 250}},
    {CubeId::LightBulb_Purple,      {140, 70, 210}},
    {CubeId::LightBulb_White,       {245, 245, 245}},
    {CubeId::LightBulb_Black,       {25, 25, 25}},

    // Colored Planks
    {CubeId::SoftPlanks_Red,        {170, 60, 50}},
};
