#pragma once

#include "utility_structs.hpp"

#include "../../../engine/engine_utility/vector.hpp"
#include "../../../engine/engine_render/primitive.hpp"

#include <cstdint>
#include <tuple>
#include <map>

// Storage Layout (by half-byte):
// 1.  Artificial Red Light
// 2.  Artificial Green Light
// 3.  Artificial Blue Light
// 4.  +X Natural Light
// 5.  -X Natural Light
// 6.  +Y Natural Light
// 7.  -Y Natural Light
// 8.  +Z Natural Light
// 9.  -Z Natural Light
// 10. Tint Index
// 11. Tint Index
// 12. World Face & Sunlight Affects Bool
// 13. Overlay u Index
// 14. Overlay v Index
// 15. Item u Index
// 16. Item v Index

void setVertex_NaturalLight_All(Vertex& r_vertex, std::uint8_t l_xPos, std::uint8_t l_xNeg, std::uint8_t l_yPos, std::uint8_t l_yNeg, std::uint8_t l_zPos, std::uint8_t l_zNeg);
void setVertex_NaturalLight_One(Vertex& r_vertex, std::uint8_t level, AxisDirection axis_direction);
void setVertex_ItemUVsIndices(Vertex& r_vertex, int u_index, int v_index);
void setVertex_OverlayUVsIndices(Vertex& r_vertex, int u_index, int v_index);

void setPrimitive_ArtificialLight(Primitive& r_primitive, std::uint8_t red, std::uint8_t green, std::uint8_t blue);
void setPrimitive_NaturalLight_One(Primitive& r_primitive, std::uint8_t level, AxisDirection axis_direction);
void setPrimitive_NaturalLight_All(Primitive& r_primitive, std::uint8_t l_xPos, std::uint8_t l_xNeg, std::uint8_t l_yPos, std::uint8_t l_yNeg, std::uint8_t l_zPos, std::uint8_t l_zNeg);
void setPrimitive_NaturalLight_AffectedBy(Primitive& r_primitive, bool is_affected_by_natural_light);
void setPrimitive_WorldFace(Primitive& r_primitive, AxisDirection axis_direction);
void setPrimitive_VoxelverseTint(Primitive& r_primitive, TintName tint_name);
//   setPrimitive_BasicTint is stored in engine/

inline std::map<TintName, std::uint8_t> TintName_To_TintIndex_Map = {
    {TintName::NONE, 0},
    {TintName::White, 1},
    {TintName::LightGray, 2},
    {TintName::DarkGray, 3},
    {TintName::Black, 4},
};

/*

Data 1:
1 artificial r
2 artificial g
3 artificial b
4 natural +x
5 natural -x
6 natural +y
7 natural -y
8 natural +z

Data 2:
7 natural -z
10 tint index
11 tint index
12 world face / sunlight effects
13 additional overlay u index (1-16)
14 additional overlay v index (1-16)
15 item overlay u index (1-16)
16 item overlay v index (1-16)

item overlays are for items. additional overlays are for special cases like grass side textures overlayed on dirt. 
if the tint index refers to either of the grass colors, then the additional overlay will recieve the tint instead.
this is determined on the GPU

There are 255 possible tint colors, which have their set indices mapped to the respective preset color on the GPU.

Predetermined Tint Colors:
white
light gray
dark gray
black
-
red
orange
yellow
green
cyan
azure
blue
purple
magenta
-
pink (light red)
crimson (dark red)
navy (dark blue)
beige (light orange)
brown (dark orange)
evergreen (dark green)
olive (dark yellow)
-
// only the overlay gets the tint if the index any is these:
lush grass - for grass side overlay
dull grass
dead grass
soft wood color - for tree rings
medium wood color
hard wood color
*/
