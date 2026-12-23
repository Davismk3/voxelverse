#pragma once

#include "chunk.hpp"
#include "../single_world/world.hpp"
#include "../single_utility/utility_queries.hpp"
#include "../single_cube/cube_primitive.hpp"

#include <iostream>
#include <queue>
#include <algorithm>

struct ChunkPrimitive {
    Primitive chunk_primitive_opaque;
    Primitive chunk_primitive_translucent;
};

struct FaceCheck {
    int dx;
    int dy;
    int dz;
    AxisDirection face;
};

static constexpr FaceCheck FACE_CHECKS[] = {
    { 1,  0,  0, AxisDirection::xPos},
    {-1,  0,  0, AxisDirection::xNeg},
    { 0,  1,  0, AxisDirection::yPos},
    { 0, -1,  0, AxisDirection::yNeg},
    { 0,  0,  1, AxisDirection::zPos},
    { 0,  0, -1, AxisDirection::zNeg},
};

void meshChunk(ChunkId& chunk, World& world);
