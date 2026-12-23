#pragma once

#include "cube.hpp"

#include "../common_utility/utility_structs.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_utility/vector.hpp"

#include <cstdint>

struct CubeState {

    // Cube Id [4 Bytes]
    CubeId cube_id = CubeId::Air;

    // Data [8 Bytes]
    std::uint64_t data = 0;

    // Storage Layout (by half-byte, or every four bits):
    // 1.  Artificial Red Light
    // 2.  Artificial Green Light
    // 3.  Artificial Blue Light
    // 4.  Artificial Black Light
    // 5.  +X Natural Light
    // 6.  -X Natural Light
    // 7.  +Y Natural Light
    // 8.  -Y Natural Light
    // 9.  +Z Natural Light
    // 10. -Z Natural Light
    // 11. Ray Bool & Exposure Bool & Sloped Bool & Half Bool
    // 12. Cube Direction & EMPTY BOOL
    // 13. Item
    // 14. Item
    // 15. Cube Connectivity
    // 16. Cube Connectivity

    // Special Handling
    // for sloped cubes, Cube Direction & Half Bool are used to define the 12 slope orientations
};

inline void setArtificialLight(CubeState& r_cube_state, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t black) {
    constexpr std::uint64_t mask = 0x000000000000FFFFu;
    
    const std::uint64_t packed = 
    ((static_cast<std::uint64_t>(red) & 0xFu) << 0) |
    ((static_cast<std::uint64_t>(green) & 0xFu) << 4) |
    ((static_cast<std::uint64_t>(blue) & 0xFu) << 8) | 
    ((static_cast<std::uint64_t>(black) & 0xFu) << 12);
    
    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setArtificialLight_Red(CubeState& r_cube_state, std::uint8_t red) {
    constexpr std::uint64_t mask = 0x000000000000000Fu;
    
    const std::uint64_t packed = 
    ((static_cast<std::uint64_t>(red) & 0xFu) << 0);
    
    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setArtificialLight_Green(CubeState& r_cube_state, std::uint8_t green) {
    constexpr std::uint64_t mask = 0x00000000000000F0u;
    
    const std::uint64_t packed = 
    ((static_cast<std::uint64_t>(green) & 0xFu) << 4);
    
    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setArtificialLight_Blue(CubeState& r_cube_state, std::uint8_t blue) {
    constexpr std::uint64_t mask = 0x0000000000000F00u;
    
    const std::uint64_t packed = 
    ((static_cast<std::uint64_t>(blue) & 0xFu) << 8);
    
    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setArtificialLight_Black(CubeState& r_cube_state, std::uint8_t black) {
    constexpr std::uint64_t mask = 0x000000000000F000u;
    
    const std::uint64_t packed = 
    ((static_cast<std::uint64_t>(black) & 0xFu) << 12);
    
    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setNaturalLight(CubeState& r_cube_state, std::uint8_t level, AxisDirection world_face) {
    std::uint64_t mask;
    std::uint64_t packed;

    switch (world_face) {
    case AxisDirection::xPos:
        mask = 0x00000000000F0000u;  // location of xPos bits
        packed = ((static_cast<std::uint64_t>(level) & 0xFu) << 16);  // cast to int32, keep only the first four bits, shift to right spot
        break;
    case AxisDirection::xNeg:
        mask = 0x0000000000F00000u;
        packed = ((static_cast<std::uint64_t>(level) & 0xFu) << 20);
        break;
    case AxisDirection::yPos:
        mask = 0x000000000F000000u;
        packed = ((static_cast<std::uint64_t>(level) & 0xFu) << 24);
        break;
    case AxisDirection::yNeg:
        mask = 0x00000000F0000000u;
        packed = ((static_cast<std::uint64_t>(level) & 0xFu) << 28);
        break;
    case AxisDirection::zPos:
        mask = 0x0000000F00000000u;
        packed = ((static_cast<std::uint64_t>(level) & 0xFu) << 32);
        break;
    case AxisDirection::zNeg:
        mask = 0x000000F000000000u;
        packed = ((static_cast<std::uint64_t>(level) & 0xFu) << 36);
        break;
    default: break;
    }

    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setRay(CubeState& r_cube_state, bool cube_is_ray) {
    r_cube_state.data = (r_cube_state.data & ~(1ULL << 40)) | (static_cast<std::uint64_t>(cube_is_ray) << 40);
}

inline void setExposure(CubeState& r_cube_state, bool cube_is_exposed) {
    //constexpr std::uint64_t mask = 0x00000F0000000000u;

    //everything except for cubeisexposed, plus the new cubeisexposed
    r_cube_state.data = (r_cube_state.data & ~(1ULL << 41)) | (static_cast<std::uint64_t>(cube_is_exposed) << 41);

    /*std::uint64_t dual      = (r_cube_state.data >> 40) & 0xFu;
    std::uint64_t exposure  = cube_is_exposed ? 1u : 0u;
    std::uint64_t ray       = dual / 2;

    const std::uint64_t packed = ((ray + exposure) & 0xFu) << 40;
    r_cube_state.data = (r_cube_state.data & ~mask) | packed;*/
}

inline void setSlope(CubeState& r_cube_state, bool cube_is_sloped) {
    r_cube_state.data = (r_cube_state.data & ~(1ULL << 42)) | (static_cast<std::uint64_t>(cube_is_sloped) << 42);
}

inline void setHalf(CubeState& r_cube_state, bool cube_is_half) {
    r_cube_state.data = (r_cube_state.data & ~(1ULL << 43)) | (static_cast<std::uint64_t>(cube_is_half) << 43);
}

inline void setDirection(CubeState& r_cube_state, AxisDirection cube_direction) {
    constexpr std::uint64_t mask = 0x0000F00000000000u;
    
    const std::uint64_t packed = 
    ((static_cast<std::uint64_t>(cube_direction) & 0xFu) << 44);
    
    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setItem(CubeState& r_cube_state, int item_index) {
    constexpr std::uint64_t mask = 0x00FF000000000000u;
    
    const std::uint64_t packed = 
    ((static_cast<std::uint64_t>(item_index) & 0xFFu) << 48);
    
    r_cube_state.data = r_cube_state.data & ~mask | packed;
}

inline void setConectivity(CubeState& r_cube_state, bool xPos, bool xNeg, bool yPos, bool yNeg, bool zPos, bool zNeg) {
    constexpr std::uint64_t mask = 0xFF00000000000000u;   // top byte, bits 56-63

    const std::uint64_t packed =
    (static_cast<std::uint64_t>(xPos) << 56) |
    (static_cast<std::uint64_t>(xNeg) << 57) |
    (static_cast<std::uint64_t>(yPos) << 58) |
    (static_cast<std::uint64_t>(yNeg) << 59) |
    (static_cast<std::uint64_t>(zPos) << 60) |
    (static_cast<std::uint64_t>(zNeg) << 61);

    r_cube_state.data = (r_cube_state.data & ~mask) | packed;
}

inline void setConectivity_One(CubeState& r_cube_state, AxisDirection adjacent_cube, bool connected) {
    const std::uint64_t shift = 56 + static_cast<std::uint64_t>(adjacent_cube);
    const std::uint64_t mask  = 1ull << shift;
    const std::uint64_t packed = static_cast<std::uint64_t>(connected) << shift;

    r_cube_state.data = (r_cube_state.data & ~mask) | packed;
}

inline Vector4I getArtificialLight(CubeState& r_cube_state) {
    Vector4I artificial_light = {
        static_cast<int>((r_cube_state.data >> 0) & 0xFu),
        static_cast<int>((r_cube_state.data >> 4) & 0xFu),
        static_cast<int>((r_cube_state.data >> 8) & 0xFu),
        static_cast<int>((r_cube_state.data >> 12) & 0xFu),
    };
    return artificial_light;
}

inline std::uint8_t getArtificialLight_Red(CubeState& r_cube_state) {
    int red = static_cast<std::uint8_t>((r_cube_state.data >> 0) & 0xFu);
    return red;
}

inline std::uint8_t getArtificialLight_Green(CubeState& r_cube_state) {
    int green = static_cast<std::uint8_t>((r_cube_state.data >> 4) & 0xFu);
    return green;
}

inline std::uint8_t getArtificialLight_Blue(CubeState& r_cube_state) {
    int blue = static_cast<std::uint8_t>((r_cube_state.data >> 8) & 0xFu);
    return blue;
}

inline std::uint8_t getArtificialLight_Black(CubeState& r_cube_state) {
    int black = static_cast<std::uint8_t>((r_cube_state.data >> 12) & 0xFu);
    return black;
}

inline std::uint8_t getNaturalLight(CubeState& r_cube_state, AxisDirection world_face) {
    std::uint8_t natural_level;

    switch (world_face) {
    case AxisDirection::xPos:
        natural_level = static_cast<std::uint8_t>((r_cube_state.data >> 16) & 0xFu);
        break;
    case AxisDirection::xNeg:
        natural_level = static_cast<std::uint8_t>((r_cube_state.data >> 20) & 0xFu);
        break;
    case AxisDirection::yPos:
        natural_level = static_cast<std::uint8_t>((r_cube_state.data >> 24) & 0xFu);
        break;
    case AxisDirection::yNeg:
        natural_level = static_cast<std::uint8_t>((r_cube_state.data >> 28) & 0xFu);
        break;
    case AxisDirection::zPos:
        natural_level = static_cast<std::uint8_t>((r_cube_state.data >> 32) & 0xFu);
        break;
    case AxisDirection::zNeg:
        natural_level = static_cast<std::uint8_t>((r_cube_state.data >> 36) & 0xFu);
        break;
    default: break;
    }

    return natural_level;
}

inline bool getRay(CubeState& r_cube_state) {
    return static_cast<bool>(r_cube_state.data >> 40 & 1ULL);
}

inline bool getExposure(CubeState& r_cube_state) {
    return static_cast<bool>(r_cube_state.data >> 41 & 1ULL);  // Claude Code found a parentheses error here, which caused major, hard-to-identify, downstream effects
    /*std::uint64_t dual      = (r_cube_state.data >> 40) & 0xFu;
    std::uint64_t exposure  = dual % 2;
    std::uint64_t ray       = dual / 2;

    return static_cast<bool>(exposure);*/
}

inline bool getSlope(CubeState& r_cube_state) {
    return static_cast<bool>(r_cube_state.data >> 42 & 1ULL);
}

inline bool getHalf(CubeState& r_cube_state) {
    return static_cast<bool>(r_cube_state.data >> 43 & 1ULL);
}

inline AxisDirection getDirection(CubeState& r_cube_state) {
    return static_cast<AxisDirection>((r_cube_state.data >> 44) & 0xFu);
}

inline int getItem(CubeState& r_cube_state) {
    return static_cast<int>((r_cube_state.data >> 48) & 0xFFu);
}

inline void setSlopeOrientation(CubeState& r_cube_state, SlopeOrientation slope_orientation) {
    setSlope(r_cube_state, true);  // just incase it wasn't already
    switch (slope_orientation) {
    case SlopeOrientation::yNeg_xPos: setDirection(r_cube_state, AxisDirection::xPos); setHalf(r_cube_state, false); break;
    case SlopeOrientation::yNeg_xNeg: setDirection(r_cube_state, AxisDirection::xNeg); setHalf(r_cube_state, false); break;
    case SlopeOrientation::yNeg_zPos: setDirection(r_cube_state, AxisDirection::zPos); setHalf(r_cube_state, false); break;
    case SlopeOrientation::yNeg_zNeg: setDirection(r_cube_state, AxisDirection::zNeg); setHalf(r_cube_state, false); break;
    case SlopeOrientation::yPos_xPos: setDirection(r_cube_state, AxisDirection::yPos); setHalf(r_cube_state, false); break;
    case SlopeOrientation::yPos_xNeg: setDirection(r_cube_state, AxisDirection::yNeg); setHalf(r_cube_state, false); break;
    case SlopeOrientation::yPos_zPos: setDirection(r_cube_state, AxisDirection::xPos); setHalf(r_cube_state, true); break;
    case SlopeOrientation::yPos_zNeg: setDirection(r_cube_state, AxisDirection::xNeg); setHalf(r_cube_state, true); break;
    case SlopeOrientation::xPos_zPos: setDirection(r_cube_state, AxisDirection::zPos); setHalf(r_cube_state, true); break;
    case SlopeOrientation::xPos_zNeg: setDirection(r_cube_state, AxisDirection::zNeg); setHalf(r_cube_state, true); break;
    case SlopeOrientation::xNeg_zPos: setDirection(r_cube_state, AxisDirection::yPos); setHalf(r_cube_state, true); break;
    case SlopeOrientation::xNeg_zNeg: setDirection(r_cube_state, AxisDirection::yNeg); setHalf(r_cube_state, true); break;
    default: break;
    }
}

inline SlopeOrientation getSlopeOrientation(CubeState& r_cube_state) {
    AxisDirection cube_direction = getDirection(r_cube_state);
    bool is_half = getHalf(r_cube_state);

    switch (cube_direction) {
    case AxisDirection::xPos: return (is_half) ? SlopeOrientation::yPos_zPos : SlopeOrientation::yNeg_xPos;
    case AxisDirection::xNeg: return (is_half) ? SlopeOrientation::yPos_zNeg : SlopeOrientation::yNeg_xNeg;
    case AxisDirection::yPos: return (is_half) ? SlopeOrientation::xNeg_zPos : SlopeOrientation::yPos_xPos;
    case AxisDirection::yNeg: return (is_half) ? SlopeOrientation::xNeg_zNeg : SlopeOrientation::yPos_xNeg;
    case AxisDirection::zPos: return (is_half) ? SlopeOrientation::xPos_zPos : SlopeOrientation::yNeg_zPos;
    default: return (is_half) ? SlopeOrientation::xPos_zNeg : SlopeOrientation::yNeg_zNeg;
    }
}
