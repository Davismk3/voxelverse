#pragma once

#include "chunk.hpp"

#include "../../app_config.hpp"

#include "../common_world/world.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_utility/utility_queries.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_generate.hpp"  // Line slightly edited by Claude Code. (Entry 52)
#include "../common_world/world_generate/point_cave.hpp"  // Line slightly edited by Claude Code. (Entry 52)

struct SampledData {
    float n_sample;
    float height_sample;
    float du_height_sample;
    float dv_height_sample;
    float slope_sample;
    Climate climate_sample;
    ClimateFields climate_fields;
    MaterialFields material_sample;
    float river_distance_sample;
    float hotspot_sample;
    RandomFields random_sample;
};

inline constexpr int sampled_length = ((CHUNK_SIZE - 1) / NOISE_SAMPLE_STEP + 1) + (((CHUNK_SIZE - 1) % NOISE_SAMPLE_STEP != 0) ? 1 : 0);
template <typename T> using SampleGrid = std::array<std::array<std::array<T, sampled_length>, sampled_length>, sampled_length>;

struct GeneratedChunk {
    ChunkAllCubeStates cubes;
    ChunkStructurePositionData structures;
};

struct ChunkAllSampledData {
    std::array<SampledData, CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE> sampled_data;

    static int index(int x, int y, int z) {
        return  x * CHUNK_SIZE * CHUNK_SIZE + y * CHUNK_SIZE + z;
    }

    SampledData& at(int x, int y, int z) {
        return sampled_data[index(x, y, z)];
    }

    SampledData& at(Vector3I cube_chunk_position) {
        return at(cube_chunk_position.x, cube_chunk_position.y, cube_chunk_position.z);
    }
};

GeneratedChunk generateChunk(ChunkId& chunk, World& world, ChunkCoordinateAxes& chunk_coord_axes, GlobalScreenData& g_screen_data);
CubeId generateCube(SampledData& r_sampled_data, CubeId& r_cube_id, World& r_world, CubeState& r_cube_data_unique, ChunkMaterialStatus& r_chunk_material_status, Vector3I cube_world_position, bool& r_expose_if_air);
