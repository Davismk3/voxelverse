#pragma once

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <vector>
#include <map>

enum class LevelPreset {
    SelSystem,
    SolarSystem,
    RigelSystem,
    BetelguseSystem,
    Custom,  // Line added by Claude Code. (Entry 48) (worlds come from app/app_assets/custom/custom_level.json; appended last so saved preset numbers don't change)
};

struct LevelParameters {
    std::string level_name = "New Level";
    LevelPreset level_preset = LevelPreset::SelSystem;
    int world_index_to_spawn_player = 1; // 0 is sun, 1 is the level homeworld
    bool uses_slopes = false;
};

// the first entry is the star of the system, the second is the homeworld where the player spanws
inline std::map<LevelPreset, std::vector<WorldPreset>> LevelPreset_To_LevelWorldsPresets = {
    {LevelPreset::SelSystem, 
        std::vector<WorldPreset>{
            WorldPreset::Sel,       // home star
            WorldPreset::Aerth,
            WorldPreset::SpodeI,
            WorldPreset::Cursor,
            
            WorldPreset::Mael,
            WorldPreset::Caelum,
            //WorldPreset::Cursor,
            WorldPreset::Clu,
            WorldPreset::Mons,
            

            WorldPreset::Vulcan,
            
            
            WorldPreset::Calcana,
            WorldPreset::Astraeus,
            WorldPreset::Arcaelum,
            WorldPreset::GreatSpode,
            //WorldPreset::SpodeI,
            WorldPreset::SpodeII,
            WorldPreset::SpodeIII,
            WorldPreset::SpodeMinor,
            //WorldPreset::Vulcan,
            //WorldPreset::Calcana,
            
            


            
            
            
            //WorldPreset::GreatSpode,
            

            //WorldPreset::Vulcan,
            //WorldPreset::Aerth,     // homeworld
            
            //WorldPreset::Cursor,
            //WorldPreset::Caelum,
            /*WorldPreset::Calcana,
   
            WorldPreset::Astraeus,
            WorldPreset::Arcaelum,
            WorldPreset::GreatPladen, 

            WorldPreset::Clu,
            WorldPreset::Mons,
            WorldPreset::Mael,
            WorldPreset::PladenI,
            WorldPreset::PladenMinor,
            WorldPreset::PladenIII,
            WorldPreset::PladenIV,
            WorldPreset::PladenV, */
        }
    },
    {
        LevelPreset::SolarSystem, 
        std::vector<WorldPreset>{
            WorldPreset::Sol,

            WorldPreset::Mercury,
            WorldPreset::Venus,
            WorldPreset::Earth,
            WorldPreset::Mars,
            WorldPreset::Ceres,
            WorldPreset::Jupiter,
            WorldPreset::Saturn,
            WorldPreset::Uranus,
            WorldPreset::Neptune,
            WorldPreset::Pluto,

            WorldPreset::TheMoon,
            WorldPreset::Phobos,
            WorldPreset::Deimos,
        }
    },

    {
        LevelPreset::RigelSystem, 
        std::vector<WorldPreset>{
            WorldPreset::Rigel,
            WorldPreset::RigelI,
        }
    }
};
