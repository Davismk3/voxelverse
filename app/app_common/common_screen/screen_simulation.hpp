#pragma once

#include "screen.hpp"

#include "../common_level/level.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_level/level_update.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_level/level_ui.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_level/level_render.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_level/level_start.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_player/player_interact.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_controls/controls_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_platform/input.hpp"
#include "../../../engine/engine_utility/vector.hpp"
#include "../../../engine/engine_object/menu.hpp"
#include "../../../engine/engine_render/texture.hpp"

#include <array>
#include <memory>
#include <iomanip>
#include <sstream>

class SimulationScreen : public Screen {
public: 
    SimulationScreen(GlobalScreenData& data) : Screen(data) {};
    ~SimulationScreen() = default;
    void initialize() override;
    void processInput(Input& input, ControlsState& controls_state) override;
    void update(float& delta_time) override;
    void render() override;
    void shutdown(ControlsState& controls_state) override;
    void resize(int framebuffer_width, int framebuffer_height) override;

private:
    Player m_player;
    Level m_level;

    ControlsState m_controls_state{};

    SimulationMenuManager m_menu_manager;
    SimulationMenus m_menus;
    SimulationShaders m_shaders;
    SimulationTextures m_textures;
    SimulationData m_data;

    Mesh m_skybox_mesh;
};
