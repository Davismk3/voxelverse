#pragma once

#include "../../app_config.hpp"

#include "../common_cube/cube_parameters.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_player/player.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_utility/quaternion.hpp"

#include "utility_structs.hpp"

#include <vector>
#include <array>
#include <optional>

struct RayCastCube {
    std::optional<Vector3I> cube_position;
    Vector3I last_empty_cube_position;
    std::optional<CubeId> cube_id;
};

struct ChunkCoordinateAxes {
    std::array<int, CHUNK_SIZE> x_values;
    std::array<int, CHUNK_SIZE> y_values;
    std::array<int, CHUNK_SIZE> z_values;
};

inline static constexpr Vector3I NEIGHBORS_FACE[] = {
    {1, 0, 0},
    {-1, 0, 0},
    {0, 1, 0},
    {0, -1, 0},
    {0, 0, 1},
    {0, 0, -1}
};

// The indices of this array correspond to the indices of NEIGHBORS_FACE.
inline static constexpr AxisDirection WORLD_FACES[] = {
    AxisDirection::xPos,
    AxisDirection::xNeg,
    AxisDirection::yPos,
    AxisDirection::yNeg,
    AxisDirection::zPos,
    AxisDirection::zNeg
};

inline static constexpr Vector3I NEIGHBORS_EDGE[] = {
    {1, 1, 0},
    {1, -1, 0},
    {-1, 1, 0},
    {-1, -1, 0},

    {0, 1, 1},
    {0, 1, -1},
    {0, -1, 1},
    {0, -1, -1},

    {1, 0, 1},
    {1, 0, -1},
    {-1, 0, 1},
    {-1, 0, -1}
};

inline static constexpr Vector3I NEIGHBORS_VERTX[] = {
    {1, 1, 1},

    {1, 1, -1},
    {1, -1, -1},

    {-1, -1, -1},

    {-1, -1, 1},
    {-1, 1, 1},

    {-1, 1, -1},
    {1, -1, 1},
};

inline static constexpr Vector3I NEIGHBORS_ALL[] = {
    {1, 0, 0},
    {-1, 0, 0},
    {0, 1, 0},
    {0, -1, 0},
    {0, 0, 1},
    {0, 0, -1},

    {1, 1, 0},
    {1, -1, 0},
    {-1, 1, 0},
    {-1, -1, 0},

    {0, 1, 1},
    {0, 1, -1},
    {0, -1, 1},
    {0, -1, -1},

    {1, 0, 1},
    {1, 0, -1},
    {-1, 0, 1},
    {-1, 0, -1},

    {1, 1, 1},

    {1, 1, -1},
    {1, -1, -1},

    {-1, -1, -1},

    {-1, -1, 1},
    {-1, 1, 1},

    {-1, 1, -1},
    {1, -1, 1},
};

struct IlluminatedFaces {
    AxisDirection face_1;
    AxisDirection face_2;
};

template <typename T> bool worldPositionIsInWorld(Vector3<T> world_position, World& r_world);
bool chunkIsInWorld(ChunkId chunk_id, World& r_world);
bool cubeEmitsLight(const CubeParameters& cube_parameters);
bool cubeIsSpotlight(const CubeParameters& cube_parameters);
bool cubeIsOnChunkBorder(Vector3I cube_chunk_position);
bool cubeIsInChunk(Vector3I cube_chunk_position);

template <typename T> ChunkId chunkId_From_PositionInWorld(Vector3<T> world_position);

Vector3I cubePositionInChunk_From_CubePositionInWorld(Vector3I cube_world_position);  
Vector3I cubePositionInWorld_From_CubePositionInChunk(Vector3I cube_chunk_position, ChunkId chunk_id);

template <typename T> Vector3I cubePositionInWorld_From_PositionInWorld(Vector3<T> world_position);
template <typename T> CubeId cubeId_From_PositionInWorld(Vector3<T> world_position, World& r_world);

CubeParameters& cubeParameters_From_CubeId(CubeId cube_id);
template <typename T> CubeState* p_cubeDataUnique_From_PositionInWorld(Vector3<T> world_position, World& r_world);

std::vector<ChunkId> touchingNeighborChunkIds_From_CubeWorldPosition(Vector3I cube_world_position);
template <typename T> AxisDirection worldFace_From_PositionInWorld(Vector3<T> world_position);
template <typename T> std::array<AxisDirection, 3> AllWorldFaces_From_PositionInWorld(Vector3<T> world_position);

std::uint8_t naturalLevel_From_NaturalLevelPacked(std::uint8_t natural_level_packed, AxisDirection world_face);
std::uint8_t naturalLevelPacked_From_NaturalLevels(std::uint8_t positive_level, std::uint8_t negative_level);
void setNaturalStaticLevel(std::uint8_t& natural_level_packed, AxisDirection world_face, std::uint8_t light_level);

template <typename T> Vector3I gravityDirection_From_PositionInWorld(Vector3<T> world_position, World& r_world);
template <typename T> Vector3I mantleProjectedPositionInWorld_From_PositionInWorld(Vector3<T> world_position, World& r_world);

template <typename T> Vector3<T> levelPosition_From_WorldPosition(Vector3<T> world_position, World& r_world);
template <typename T> Vector3<T> worldPosition_From_LevelPosition(Vector3<T> level_position, World& r_world);
template <typename T> float polarPositionInWorld_From_PositionInWorld(Vector3<T> world_position);
template <typename T> Vector3<T> surfacePositionInWorld_From_PositionInWorld(Vector3<T> world_position);
template <typename T> Vector3<T> positionInWorld_From_SurfacePositionInWorld(Vector3<T> surface_position);

QuaternionD getWorldRotationQuat(World& r_world);
Vector3D levelDirection_From_WorldDirection(Vector3D level_direction, World& r_world);
Vector3D WorldDirection_From_LevelDirection(Vector3D level_direction, World& r_world);

std::uint32_t seed_From_SeedString(std::string string);
std::string levelDirectionString_From_LevelDirection(Vector3D level_direction);
std::string worldDirectionString_From_WorldDirection(Vector3D level_direction, World& r_world);

ChunkCoordinateAxes chunkWorldCoordsArray(ChunkId& chunk_id, World& r_world);

bool levelPositionIsInFrustrum(Vector3D object_level_position, float tan_vertical_fov, float tan_horizontal_fov, Player& r_player);
RayCastCube rayCastCube(World& r_world, Vector3D world_position, Vector3D direction, int distance, double step);

AxisDirection getOppositeAxisDirection(AxisDirection axis_direction);
Vector3I getVector3I_From_AxisDirection(AxisDirection axis_direction);
AxisDirection getAxisDirection_From_Vector3I(Vector3I offset);
float getAltitudeFraction(Vector3I world_position, AxisDirection world_face, World& r_world);

SlopeOrientation getSlopeOrientation_From_AxisDirections(AxisDirection d1, AxisDirection d2);
AxisDirections getAxisDirections_From_SlopeOrientation(SlopeOrientation slope_orientation);
