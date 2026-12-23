#pragma once

#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "level.hpp"
#include "level_save.hpp"
#include "../common_screen/screen.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_screen/screen_simulation.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_generate.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_generate/point_cave.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_object/menu.hpp"
#include "../../../engine/engine_utility/memory.hpp"

#include <vector>
#include <array>

void initializeLevelUI(Level& r_level, Player& r_player, SimulationMenuManager& r_menu_manager, SimulationData& r_data, SimulationMenus& r_menus, SimulationShaders& r_shaders, SimulationTextures& r_textures, GlobalScreenData& g_screen_data);
void updateLevelUI(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationMenus& r_menus, GlobalScreenData& g_screen_data, float& g_delta_time);
void inputProcessLevelUI(Input& r_input, ControlsState& r_controls_state, Level& r_level, Player& r_player, SimulationMenuManager& r_menu_manager, SimulationData& r_data, SimulationMenus& r_menus, SimulationShaders& r_shaders, SimulationTextures& r_textures, GlobalScreenData& g_screen_data);

// Inventory Row Break: starts a new inventory row (not a real cube, never placed or given a button)  // Line added by Claude Code. (Entry 39)
inline constexpr CubeId INVENTORY_ROW_BREAK = CubeId::COUNT;  // Line added by Claude Code. (Entry 39)

inline const std::vector<CubeId> PlayerInventoryCubeIds0 = {
    // Soils, Sands, Gravel, Snow, Salt
    CubeId::PeatyDirt,
    CubeId::LoamyDirt,
    CubeId::SiltyDirt,
    CubeId::SandyDirt,
    CubeId::PeatyDirt_LushGrass,
    CubeId::LoamyDirt_LushGrass,
    CubeId::SiltyDirt_LushGrass,
    CubeId::SandyDirt_LushGrass,
    CubeId::PeatyDirt_DullGrass,
    CubeId::LoamyDirt_DullGrass,
    CubeId::SiltyDirt_DullGrass,
    CubeId::SandyDirt_DullGrass,
    CubeId::PeatyDirt_DeadGrass,
    CubeId::LoamyDirt_DeadGrass,
    CubeId::SiltyDirt_DeadGrass,
    CubeId::SandyDirt_DeadGrass,
    CubeId::CoarseSand,
    CubeId::VolcanicSand,
    CubeId::Gravel,
    CubeId::Snow,
    CubeId::Salt,
    INVENTORY_ROW_BREAK,

    // Stones
    CubeId::Slate,
    CubeId::Shale,
    CubeId::Basalt,
    CubeId::Limestone,
    CubeId::Sandstone,
    CubeId::Granite,
    INVENTORY_ROW_BREAK,

    // Ices And Liquids
    CubeId::WaterIce,
    CubeId::DryIce,
    CubeId::ExoticIce,
    CubeId::Obsidian,
    CubeId::FreshWater_Full,
    CubeId::SaltWater_Full,
    CubeId::Hydrocarbon_Full,
    CubeId::Lava_Full,
    INVENTORY_ROW_BREAK,

    // Powders
    CubeId::FineSand,
    CubeId::GlassyDust,
    CubeId::StoneyDust,
    CubeId::CarbonDust,
    CubeId::FerricDust,
    CubeId::SulfurDust,
    CubeId::TholinDust,
    CubeId::FrozenDust,
    INVENTORY_ROW_BREAK,

    // Asteroids
    CubeId::IcyAsteroid,
    CubeId::CarbonAsteroid,
    CubeId::StoneyAsteroid,
    CubeId::MetalicAsteroid,
    CubeId::Olivine,
    INVENTORY_ROW_BREAK,

    // Woods And Leaves
    CubeId::SoftLog,
    CubeId::FirmLog,
    CubeId::HardLog,
    CubeId::SoftSticks,
    CubeId::FirmSticks,
    CubeId::HardSticks,
    CubeId::SoftPlanks,
    CubeId::FirmPlanks,
    CubeId::HardPlanks,
    CubeId::LushConifer,
    CubeId::LushEvergreen,
    CubeId::LushDeciduous,
    INVENTORY_ROW_BREAK,

    // Metals And Glass
    CubeId::Steel,
    CubeId::SteelScaffolding,
    CubeId::Copper,
    CubeId::CopperWires,
    CubeId::Silver,
    CubeId::SilverWires,
    CubeId::Gold,
    CubeId::GoldWires,
    CubeId::Glass,
    INVENTORY_ROW_BREAK,

    // Plasmas
    CubeId::Plasma_White,
    CubeId::Plasma_Red,
    CubeId::Plasma_Blue,
    CubeId::Plasma_Cold,
};

inline const std::vector<CubeId> PlayerInventoryCubeIds1 = {

    CubeId::SoftPlanks_White,
    CubeId::SoftPlanks_LightGray,
    CubeId::SoftPlanks_DarkGray,
    CubeId::SoftPlanks_Black,

    CubeId::SoftPlanks_Red,
    CubeId::SoftPlanks_Orange,
    CubeId::SoftPlanks_Yellow,
    CubeId::SoftPlanks_Green,
    CubeId::SoftPlanks_Cyan,
    CubeId::SoftPlanks_Azure,
    CubeId::SoftPlanks_Blue,
    CubeId::SoftPlanks_Purple,
    CubeId::SoftPlanks_Magenta,

    CubeId::SoftPlanks_Pink,
    CubeId::SoftPlanks_Crimson,
    CubeId::SoftPlanks_Beige,
    CubeId::SoftPlanks_Brown,
    CubeId::SoftPlanks_Olive,
    CubeId::SoftPlanks_Evergreen,
    CubeId::SoftPlanks_Navy,

    INVENTORY_ROW_BREAK,
    CubeId::FirmPlanks_White,
    CubeId::FirmPlanks_LightGray,
    CubeId::FirmPlanks_DarkGray,
    CubeId::FirmPlanks_Black,
    CubeId::FirmPlanks_Red,
    CubeId::FirmPlanks_Orange,
    CubeId::FirmPlanks_Yellow,
    CubeId::FirmPlanks_Green,
    CubeId::FirmPlanks_Cyan,
    CubeId::FirmPlanks_Azure,
    CubeId::FirmPlanks_Blue,
    CubeId::FirmPlanks_Purple,
    CubeId::FirmPlanks_Magenta,
    CubeId::FirmPlanks_Pink,
    CubeId::FirmPlanks_Crimson,
    CubeId::FirmPlanks_Beige,
    CubeId::FirmPlanks_Brown,
    CubeId::FirmPlanks_Olive,
    CubeId::FirmPlanks_Evergreen,
    CubeId::FirmPlanks_Navy,

    INVENTORY_ROW_BREAK,
    CubeId::HardPlanks_White,
    CubeId::HardPlanks_LightGray,
    CubeId::HardPlanks_DarkGray,
    CubeId::HardPlanks_Black,
    CubeId::HardPlanks_Red,
    CubeId::HardPlanks_Orange,
    CubeId::HardPlanks_Yellow,
    CubeId::HardPlanks_Green,
    CubeId::HardPlanks_Cyan,
    CubeId::HardPlanks_Azure,
    CubeId::HardPlanks_Blue,
    CubeId::HardPlanks_Purple,
    CubeId::HardPlanks_Magenta,
    CubeId::HardPlanks_Pink,
    CubeId::HardPlanks_Crimson,
    CubeId::HardPlanks_Beige,
    CubeId::HardPlanks_Brown,
    CubeId::HardPlanks_Olive,
    CubeId::HardPlanks_Evergreen,
    CubeId::HardPlanks_Navy,

    INVENTORY_ROW_BREAK,
    CubeId::Concrete_White,
    CubeId::Concrete_LightGray,
    CubeId::Concrete_DarkGray,
    CubeId::Concrete_Black,

    CubeId::Concrete_Red,
    CubeId::Concrete_Orange,
    CubeId::Concrete_Yellow,
    CubeId::Concrete_Green,
    CubeId::Concrete_Cyan,
    CubeId::Concrete_Azure,
    CubeId::Concrete_Blue,
    CubeId::Concrete_Purple,
    CubeId::Concrete_Magenta,

    CubeId::Concrete_Pink,
    CubeId::Concrete_Crimson,
    CubeId::Concrete_Beige,
    CubeId::Concrete_Brown,
    CubeId::Concrete_Olive,
    CubeId::Concrete_Evergreen,
    CubeId::Concrete_Navy,

    INVENTORY_ROW_BREAK,
    CubeId::Plastic_White,
    CubeId::Plastic_LightGray,
    CubeId::Plastic_DarkGray,
    CubeId::Plastic_Black,

    CubeId::Plastic_Red,
    CubeId::Plastic_Orange,
    CubeId::Plastic_Yellow,
    CubeId::Plastic_Green,
    CubeId::Plastic_Cyan,
    CubeId::Plastic_Azure,
    CubeId::Plastic_Blue,
    CubeId::Plastic_Purple,
    CubeId::Plastic_Magenta,

    CubeId::Plastic_Pink,
    CubeId::Plastic_Crimson,
    CubeId::Plastic_Beige,
    CubeId::Plastic_Brown,
    CubeId::Plastic_Olive,
    CubeId::Plastic_Evergreen,
    CubeId::Plastic_Navy,
    
    INVENTORY_ROW_BREAK,
    CubeId::Spotlight,
    CubeId::Spotlight_Red,
    CubeId::LightBulb_White,
    CubeId::LightBulb_Black,
    CubeId::LightBulb_Red,
    CubeId::LightBulb_Orange,
    CubeId::LightBulb_Yellow,
    CubeId::LightBulb_Green,
    CubeId::LightBulb_Cyan,
    CubeId::LightBulb_LightBlue,
    CubeId::LightBulb_Blue,
    CubeId::LightBulb_Purple,
    CubeId::LightBulb_Magenta,
};
