#pragma once

#include "cube.hpp"
#include "cube_texture.hpp"
#include "cube_parameters.hpp"
#include "cube_state.hpp"

#include "../../app_config.hpp"
#include "../common_utility/utility_structs.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../engine/engine_utility/vector.hpp"
#include "../../../engine/engine_render/primitive.hpp"

struct FaceUVs {
    Vector2F first;
    Vector2F second;
    Vector2F third;
    Vector2F fourth;
};

enum class SlopedFaceType {
    NotSloped,
    yPos,
    yNeg
};

Primitive cubeFacePrimitives(Vector3I& cube_position, AxisDirection cube_face, const CubeParameters& cube_data_shared, CubeState& cube_data_unique, AxisDirection world_face);
Primitive slopeFacePrimitives(Vector3I& cube_position, AxisDirection cube_face, const CubeParameters& cube_data_shared, CubeState& cube_data_unique);
