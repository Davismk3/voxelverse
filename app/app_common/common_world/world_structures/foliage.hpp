#pragma once

#include "../../common_cube/cube.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include <vector>

inline const CubeId& aa = CubeId::Air;

inline const CubeId& SW = CubeId::SoftLog;
inline const CubeId& MW = CubeId::FirmLog;
inline const CubeId& HW = CubeId::HardLog;

inline const CubeId& SS = CubeId::SoftSticks;
inline const CubeId& MS = CubeId::FirmSticks;
inline const CubeId& HS = CubeId::HardSticks;

inline const CubeId& LE = CubeId::LushEvergreen;
inline const CubeId& LD = CubeId::LushDeciduous;
inline const CubeId& LC = CubeId::LushConifer;
inline const CubeId& LP = CubeId::LushPalm;

inline const CubeId& DD = CubeId::DullDeciduous;

inline const CubeId& DP = CubeId::DeadPalm;

inline const CubeId& CC = CubeId::FerricDust;

// NOTE: ensure there is always a buffer of air cubes at the top layer of each structure so that the natural lighting can work properly with the structure.

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_DeadMediumConifer = {
    {
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, MS, aa},
        {aa, aa, aa},
        {aa, MS, aa},
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, aa, aa},
    },
    {
        {aa, MW, aa},
        {aa, MW, aa},
        {MS, MW, MS},
        {aa, MW, aa},
        {MS, MW, MS},
        {aa, MW, aa},
        {aa, MS, aa},
        {aa, MS, aa},
        {aa, aa, aa},
    },
    {
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, MS, aa},
        {aa, aa, aa},
        {aa, MS, aa},
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_LushMediumEvergreen = {
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, MS, aa, aa, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, LE, MS, MS, MS, LE, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, LE, MS, MS, MS, LE, aa},
        {aa, aa, LE, LE, LE, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, MW, aa, aa, aa},
        {aa, aa, aa, MW, aa, aa, aa},
        {aa, aa, aa, MW, aa, aa, aa},
        {aa, aa, MS, MW, MS, aa, aa},
        {aa, LE, MS, MW, MS, LE, aa},
        {LE, MS, MS, MW, MS, MS, LE},
        {aa, LE, MS, MS, MS, LE, aa},
        {LE, MS, MS, MS, MS, MS, LE},
        {aa, LE, LE, MS, LE, LE, aa},
        {aa, aa, aa, LE, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, MS, aa, aa, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, LE, MS, MS, MS, LE, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, LE, MS, MS, MS, LE, aa},
        {aa, aa, LE, LE, LE, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, LE, MS, LE, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LE, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_LushSoftDeciduous = {
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, SS, aa, aa, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, LD, SS, SS, SS, LD, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, LD, SS, SS, SS, LD, aa},
        {aa, aa, LD, LD, LD, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, SW, aa, aa, aa},
        {aa, aa, aa, SW, aa, aa, aa},
        {aa, aa, aa, SW, aa, aa, aa},
        {aa, aa, SS, SW, SS, aa, aa},
        {aa, LD, SS, SW, SS, LD, aa},
        {LD, SS, SS, SW, SS, SS, LD},
        {aa, LD, SS, SS, SS, LD, aa},
        {LD, SS, SS, SS, SS, SS, LD},
        {aa, LD, LD, SS, LD, LD, aa},
        {aa, aa, aa, LD, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, SS, aa, aa, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, LD, SS, SS, SS, LD, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, LD, SS, SS, SS, LD, aa},
        {aa, aa, LD, LD, LD, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, LD, SS, LD, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LD, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_SpruceTree1 = {
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, LC, MW, LC, aa},
        {LC, MS, MW, MS, LC},
        {aa, LC, MW, LC, aa},
        {LC, MS, MW, MS, LC},
        {aa, LC, MW, LC, aa},
        {LC, MS, MW, MS, LC},
        {aa, LC, MW, LC, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, MS, aa, aa},
        {aa, aa, MS, aa, aa},
        {aa, aa, LC, aa, aa},
    },
    {
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_SpruceTree2 = {
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, MS, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, MW, aa, aa},
        {aa, LC, MW, LC, aa},
        {LC, MS, MW, MS, LC},
        {aa, LC, MW, LC, aa},
        {aa, LC, MW, LC, aa},
        {aa, aa, MW, aa, aa},
        {aa, MS, MW, MS, aa},
        {aa, aa, MW, aa, aa},
        {aa, aa, MS, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, LC, MS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, MS, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_Cypress1 = {
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa},
        {aa, LC, HS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, HW, aa, aa},
        {LC, HS, HW, HS, LC},
        {aa, LC, HW, LC, aa},
        {aa, aa, HS, aa, aa},
        {aa, LC, HS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, HS, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa},
        {aa, LC, HS, LC, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa},
        {aa, aa, LC, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_Cypress2 = {
    {
        {aa, aa, aa},
        {aa, HS, aa},
        {aa, aa, aa},
        {aa, LC, aa},
        {aa, aa, aa},
        {aa, LC, aa},
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, aa, aa},
    },
    {
        {aa, HW, aa},
        {HS, HW, HS},
        {aa, HW, aa},
        {LC, HW, LC},
        {aa, HS, aa},
        {LC, HS, LC},
        {aa, LC, aa},
        {aa, HS, aa},
        {aa, aa, aa},
    },
    {
        {aa, aa, aa},
        {aa, HS, aa},
        {aa, aa, aa},
        {aa, LC, aa},
        {aa, aa, aa},
        {aa, LC, aa},
        {aa, aa, aa},
        {aa, aa, aa},
        {aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_TundraShrub1 {
    {
        {aa, aa, DD, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, DD, DD, DD, aa},
        {aa, aa, DD, aa, aa},
    },
    {
        {DD, DD, HS, DD, DD},
        {aa, DD, DD, DD, aa},
    },
    {
        {aa, DD, DD, DD, aa},
        {aa, aa, DD, aa, aa},
    },
    {
        {aa, aa, DD, aa, aa},
        {aa, aa, aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_Cactus1 {
    {
        {CC},
        {CC},
        {CC},
        {CC},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_HardSticks1 {
    {
        {HS},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_TemperateShrub1 {
    {
        {aa, aa, LE, aa, aa},
        {aa, aa, aa, aa, aa},
    },
    {
        {aa, LE, LE, LE, aa},
        {aa, aa, LE, aa, aa},
    },
    {
        {LE, LE, HS, LE, LE},
        {aa, LE, LE, LE, aa},
    },
    {
        {aa, LE, LE, LE, aa},
        {aa, aa, LE, aa, aa},
    },
    {
        {aa, aa, LE, aa, aa},
        {aa, aa, aa, aa, aa},
    },
};

inline const std::vector<std::vector<std::vector<CubeId>>> Struct_PalmTree1 {
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LP, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, LP, aa, aa, aa},
        {aa, aa, aa, LP, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, aa, HS, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
        {aa, aa, aa, HS, aa, aa, aa},
        {aa, aa, aa, DP, aa, aa, aa},
        {aa, aa, aa, LP, aa, aa, aa},
        {aa, aa, aa, aa, aa, aa, aa},
    },
    {
        {aa, aa, HS, HW, HS, aa, aa},
        {aa, aa, aa, HW, aa, aa, aa},
        {aa, aa, HS, HW, HS, aa, aa},
        {LP, LP, DP, HW, DP, LP, LP},
        {aa, LP, LP, LP, LP, LP, aa},
        {aa, aa, aa, LP, aa, aa, aa},
    },
};
