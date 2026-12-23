#pragma once

#include "../../app_config.hpp"
#include "../common_cube/cube.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_cube/cube_state.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../../../engine/engine_render/mesh.hpp"
#include "../../../engine/engine_utility/vector.hpp"

#include <vector>
#include <array>

struct ChunkMaterialStatus {
    bool chunk_is_all_air = true;
    bool chunk_is_all_solid = true;
};

struct ChunkMeshes {
    Mesh chunk_mesh_opaque;
    Mesh chunk_mesh_translucent;
};

struct ChunkId {
    Vector3I value;

    // Equivalent 
    bool operator==(const ChunkId& other) const {
        return value.x == other.value.x && value.y == other.value.y && value.z == other.value.z;
    }
    
    // Not Equivalent 
    bool operator!=(const ChunkId& other) const {
        return value.x != other.value.x || value.y != other.value.y || value.z != other.value.z;
    }

    // Ensures Lexicographic Ordering For Dictionary Usage
    bool operator<(const ChunkId& other) const {
        if (value.x != other.value.x) return value.x < other.value.x;
        if (value.y != other.value.y) return value.y < other.value.y;
        return value.z < other.value.z;
    }
};

struct ChunkAllCubeStates {  // ChunkId -> CubeDataUnique. This is a store for all unique cube data within a given chunk. 
    std::array<CubeState, CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE> unique_data;
    
    // Constructor.
    ChunkAllCubeStates() {
        CubeState exposed_air{};
        setExposure(exposed_air, true);
        unique_data.fill(exposed_air);
    }

    static int index(int x, int y, int z) {
        return 
        x * CHUNK_SIZE * CHUNK_SIZE + 
        y * CHUNK_SIZE + 
        z;
    }

    // Get the CubeDataUnique from a given CubePositionInChunk.
    CubeState& at(int x, int y, int z) {
        return unique_data[index(x, y, z)];
    }

    // Get the CubeDataUnique from a given CubePositionInChunk.
    const CubeState& at(int x, int y, int z) const {
        return unique_data[index(x, y, z)];
    }

    // Get the CubeDataUnique from a given CubePositionInChunk.
    CubeState& at(Vector3I cube_chunk_position) {
        return at(cube_chunk_position.x, cube_chunk_position.y, cube_chunk_position.z);
    }

    // Get the CubeDataUnique from a given CubePositionInChunk.
    const CubeState& at(Vector3I cube_chunk_position) const {
        return at(cube_chunk_position.x, cube_chunk_position.y, cube_chunk_position.z);
    }
};
