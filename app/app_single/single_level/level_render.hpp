#pragma once

#include "../single_player/player_camera.hpp"
#include "../single_utility/utility_queries.hpp"
#include "../single_world/world_start.hpp"

#include "../../../engine/engine_render/context.hpp"

void initializeLevelRendering(SimulationShaders& r_shaders, SimulationTextures& r_textures, Mesh& r_skybox_mesh);
void renderLevel(Level& r_level, Player& r_player, SimulationData& r_data, SimulationShaders& r_shaders, SimulationTextures& r_textures, SimulationMenuManager& r_menu_manager, SimulationMenus& r_menus, Mesh& r_skybox_mesh);
