#include "utility_queries.hpp"

template <typename T> bool worldPositionIsInWorld(Vector3<T> world_position, World& r_world) {
    T radius = T(r_world.world_parameters.mantle_radius_cubes + r_world.world_parameters.atmosphere_height_cubes);
    
    return (
        -radius <= world_position.x && world_position.x < radius &&
        -radius <= world_position.y && world_position.y < radius &&
        -radius <= world_position.z && world_position.z < radius
    );
}

bool chunkIsInWorld(ChunkId chunk_id, World& r_world) {
    int radius = r_world.world_parameters.mantle_radius_cubes + r_world.world_parameters.atmosphere_height_cubes;
    return (
        -radius / CHUNK_SIZE <= chunk_id.value.x && chunk_id.value.x < radius / CHUNK_SIZE &&
        -radius / CHUNK_SIZE <= chunk_id.value.y && chunk_id.value.y < radius / CHUNK_SIZE &&
        -radius / CHUNK_SIZE <= chunk_id.value.z && chunk_id.value.z < radius / CHUNK_SIZE
    );
}

bool cubeEmitsLight(const CubeParameters& cube_parameters) {
    return 
    cube_parameters.emission_red_level > 0 || 
    cube_parameters.emission_green_level > 0 || 
    cube_parameters.emission_blue_level > 0 || 
    cube_parameters.emission_black_level > 0;
}

bool cubeIsSpotlight(const CubeParameters& cube_parameters) {
    return cube_parameters.spotlight_range > 0;
}

bool cubeIsOnChunkBorder(Vector3I cube_chunk_position) {
    if (
        cube_chunk_position.x == 0 || cube_chunk_position.x == CHUNK_SIZE - 1 ||
        cube_chunk_position.y == 0 || cube_chunk_position.y == CHUNK_SIZE - 1 ||
        cube_chunk_position.z == 0 || cube_chunk_position.z == CHUNK_SIZE - 1
    ) return true;
    return false;
}

bool cubeIsInChunk(Vector3I cube_chunk_position) {
    if (
        cube_chunk_position.x >= 0 && cube_chunk_position.x < CHUNK_SIZE &&
        cube_chunk_position.y >= 0 && cube_chunk_position.y < CHUNK_SIZE &&
        cube_chunk_position.z >= 0 && cube_chunk_position.z < CHUNK_SIZE
    ) return true;
    return false;
}

template <typename T> ChunkId chunkId_From_PositionInWorld(Vector3<T> world_position) {
    return ChunkId{
        Vector3I{
            floorDivision(static_cast<int>(world_position.x), CHUNK_SIZE),
            floorDivision(static_cast<int>(world_position.y), CHUNK_SIZE),
            floorDivision(static_cast<int>(world_position.z), CHUNK_SIZE)
        }
    };
}

Vector3I cubePositionInChunk_From_CubePositionInWorld(Vector3I cube_world_position) {
    return Vector3I{
        floorModulus(cube_world_position.x, CHUNK_SIZE),
        floorModulus(cube_world_position.y, CHUNK_SIZE),
        floorModulus(cube_world_position.z, CHUNK_SIZE)
    };
}

Vector3I cubePositionInWorld_From_CubePositionInChunk(Vector3I cube_chunk_position, ChunkId chunk_id) {
    return Vector3I{cube_chunk_position + (chunk_id.value * CHUNK_SIZE)};
}

template <typename T> Vector3I cubePositionInWorld_From_PositionInWorld(Vector3<T> world_position) {
    Vector3I cube_world_position = vectorStaticCast<int>(world_position);  // Line slightly edited by Claude Code. (Entry 23) (U must be given explicitly)
    return cube_world_position;
}

template <typename T> CubeId cubeId_From_PositionInWorld(Vector3<T> world_position, World& r_world) {
    if (!worldPositionIsInWorld(world_position, r_world) || r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.empty()) {
        return CubeId::Air;
    }

    ChunkId chunk_id = chunkId_From_PositionInWorld(world_position);

    auto chunk_it = r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk_id);
    if (chunk_it == r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) {
        return CubeId::Air;
    }

    const auto& chunk_all_cube_states = chunk_it->second;

    Vector3I cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(world_position);

    return chunk_all_cube_states.at(cube_chunk_position).cube_id;
}

CubeParameters& cubeParameters_From_CubeId(CubeId cube_id) {
    return CubeId_To_CubeParameters_Map.at(cube_id);
}

template <typename T> CubeState* p_cubeDataUnique_From_PositionInWorld(Vector3<T> world_position, World& r_world) {
    if (!worldPositionIsInWorld(world_position, r_world)) return nullptr;

    ChunkId chunk = chunkId_From_PositionInWorld(world_position);
    auto chunk_it = r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(chunk);
    if (chunk_it == r_world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) return nullptr;

    Vector3I cube_world_position = vectorStaticCast<int>(world_position);  // Line slightly edited by Claude Code. (Entry 23) (U must be given explicitly)
    
    Vector3I cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
    
    return &chunk_it->second.at(cube_chunk_position);
}

std::vector<ChunkId> touchingNeighborChunkIds_From_CubeWorldPosition(Vector3I cube_world_position) {
    ChunkId chunk_id = chunkId_From_PositionInWorld(cube_world_position);
    std::vector<ChunkId> manipulated_chunks;
    manipulated_chunks.push_back(chunk_id);
    Vector3I cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(cube_world_position);
    
    if (cube_chunk_position.x == 0) {
        manipulated_chunks.push_back(ChunkId{chunk_id.value.x - 1, chunk_id.value.y, chunk_id.value.z});
    } else if (cube_chunk_position.x == CHUNK_SIZE - 1) {
        manipulated_chunks.push_back(ChunkId{chunk_id.value.x + 1, chunk_id.value.y, chunk_id.value.z});
    }

    if (cube_chunk_position.y == 0) {
        manipulated_chunks.push_back(ChunkId{chunk_id.value.x, chunk_id.value.y - 1, chunk_id.value.z});
    } else if (cube_chunk_position.y == CHUNK_SIZE - 1) {
        manipulated_chunks.push_back(ChunkId{chunk_id.value.x, chunk_id.value.y + 1, chunk_id.value.z});
    }

    if (cube_chunk_position.z == 0) {
        manipulated_chunks.push_back(ChunkId{chunk_id.value.x, chunk_id.value.y, chunk_id.value.z - 1});
    } else if (cube_chunk_position.z == CHUNK_SIZE - 1) {
        manipulated_chunks.push_back(ChunkId{chunk_id.value.x, chunk_id.value.y, chunk_id.value.z + 1});
    }
    return manipulated_chunks;
}

template <typename T> AxisDirection worldFace_From_PositionInWorld(Vector3<T> world_position) {
    Vector3I int_vect = vectorStaticCast<int>(world_position);  // Line slightly edited by Claude Code. (Entry 23) (U must be given explicitly)

    const int ax = std::abs(int_vect.x);
    const int ay = std::abs(int_vect.y);
    const int az = std::abs(int_vect.z);

    if (ax >= ay && ax >= az) return int_vect.x >= 0 ? AxisDirection::xPos : AxisDirection::xNeg;
    if (ay >= ax && ay >= az) return int_vect.y >= 0 ? AxisDirection::yPos : AxisDirection::yNeg;
    return int_vect.z >= 0 ? AxisDirection::zPos : AxisDirection::zNeg;
}

template <typename T> std::array<AxisDirection, 3> AllWorldFaces_From_PositionInWorld(Vector3<T> world_position) {
    std::array<AxisDirection, 3> illuminated_cube_faces;  // in the order of {x, y, z}
    int buffer = 1;
    Vector3I int_vect = vectorStaticCast(world_position);

    // if the others are much larger, then this is not on xPos
    if (abs(int_vect.y) - abs(int_vect.x) > buffer) illuminated_cube_faces[0] = AxisDirection::NONE; // y is much larger, so not on xpos
    else if (abs(int_vect.z) - abs(int_vect.x) > buffer) illuminated_cube_faces[0] = AxisDirection::NONE;  // z is much larger, so not on xpos
    else {
        if (int_vect.x > 0) illuminated_cube_faces[0] = AxisDirection::xPos;  // neither z,y is much larger, so this chunk is on xPos
        else if (int_vect.x <= 0) illuminated_cube_faces[0] = AxisDirection::xNeg;  // neither z,y is much larger, so this chunk is on xNeg
    }

    if (abs(int_vect.x) - abs(int_vect.y) > buffer) illuminated_cube_faces[1] = AxisDirection::NONE;
    else if (abs(int_vect.z) - abs(int_vect.y) > buffer) illuminated_cube_faces[1] = AxisDirection::NONE;
    else {
        if (int_vect.y > 0) illuminated_cube_faces[1] = AxisDirection::yPos;
        else if (int_vect.y <= 0) illuminated_cube_faces[1] = AxisDirection::yNeg;
    }

    if (abs(int_vect.x) - abs(int_vect.z) > buffer) illuminated_cube_faces[2] = AxisDirection::NONE;
    else if (abs(int_vect.y) - abs(int_vect.z) > buffer) illuminated_cube_faces[2] = AxisDirection::NONE;
    else {
        if (int_vect.z > 0) illuminated_cube_faces[2] = AxisDirection::zPos;
        else if (int_vect.z <= 0) illuminated_cube_faces[2] = AxisDirection::zNeg;
    }

    return illuminated_cube_faces;
}

std::uint8_t naturalLevel_From_NaturalLevelPacked(std::uint8_t natural_level_packed, AxisDirection world_face) {
    const std::uint8_t face_index = static_cast<std::uint8_t>(world_face);
    if (face_index >= 6) return 0;
    const std::uint8_t shift = (face_index % 2) * 4;

    return static_cast<std::uint8_t>((natural_level_packed >> shift) & 0x0F);
}

std::uint8_t naturalLevelPacked_From_NaturalLevels(std::uint8_t positive_level, std::uint8_t negative_level) {
    positive_level = std::min(positive_level, MAX_LIGHTING_LEVEL);
    negative_level = std::min(negative_level, MAX_LIGHTING_LEVEL);

    return static_cast<std::uint8_t>(
        (positive_level & 0x0F) |
        ((negative_level & 0x0F) << 4)
    );
}

void setNaturalStaticLevel(std::uint8_t& natural_level_packed, AxisDirection world_face, std::uint8_t light_level) {
    light_level = std::min(light_level, MAX_LIGHTING_LEVEL);

    const std::uint8_t face_index = static_cast<std::uint8_t>(world_face);
    if (face_index >= 6) return;
    const std::uint8_t shift = (face_index % 2) * 4;
    const std::uint8_t mask = static_cast<std::uint8_t>(0x0F << shift);

    natural_level_packed = static_cast<std::uint8_t>(
        (natural_level_packed & ~mask) |
        (light_level << shift)
    );
}

template <typename T> Vector3I gravityDirection_From_PositionInWorld(Vector3<T> world_position, World& r_world) {
    int x = static_cast<int>(world_position.x);
    int y = static_cast<int>(world_position.y);
    int z = static_cast<int>(world_position.z);

    int ax = std::abs(x);
    int ay = std::abs(y);
    int az = std::abs(z);

    int sx = -1;
    if (x > 0) sx = 1;
    int sy = -1;
    if (y > 0) sy = 1;
    int sz = -1;
    if (z > 0) sz = 1;
    
    if (ax == ay && ay == az) return Vector3I{-sx, -sy, -sz};
    if (ax == ay && ax > az) return Vector3I{-sx, -sy, 0};
    if (ax == az && ax > ay) return Vector3I{-sx, 0, -sz};
    if (ay == az && ay > ax) return Vector3I{0, -sy, -sz};
    if (ax > ay && ax > az) return Vector3I{-sx, 0, 0};
    if (ay > ax && ay > az) return Vector3I{0, -sy, 0};
    if (az > ax && az > ay) return Vector3I{0, 0, -sz};

    return Vector3I{0, -sy, 0};
}

template <typename T> Vector3I mantleProjectedPositionInWorld_From_PositionInWorld(Vector3<T> world_position, World& r_world) {
    Vector3I cube_world_position = vectorStaticCast<int>(world_position);  // Line slightly edited by Claude Code. (Entry 23) (U must be given explicitly)

    int a_x = std::abs(cube_world_position.x);
    int a_y = std::abs(cube_world_position.y);
    int a_z = std::abs(cube_world_position.z);

    int s_x = -r_world.world_parameters.mantle_radius_cubes;
    if (cube_world_position.x >= 0) s_x = r_world.world_parameters.mantle_radius_cubes;
    int s_y = -r_world.world_parameters.mantle_radius_cubes;
    if (cube_world_position.y >= 0) s_y = r_world.world_parameters.mantle_radius_cubes;
    int s_z = -r_world.world_parameters.mantle_radius_cubes;
    if (cube_world_position.z >= 0) s_z = r_world.world_parameters.mantle_radius_cubes;

    int p_x_1 = cube_world_position.x;
    int p_y_1 = cube_world_position.y;
    int p_z_1 = cube_world_position.z;
    int p_x_2 = cube_world_position.x;
    int p_y_2 = cube_world_position.y;
    int p_z_2 = cube_world_position.z;

    float t = 0.0;
    int second = 0;

    // Y-dominant
    if (a_y >= a_x && a_y >= a_z) {
        p_y_1 = s_y;
        if (a_x >= a_z) {
            p_x_2 = s_x;
            second = a_x;
        } else {
            p_z_2 = s_z;
            second = a_z;
        }
        t = 0.5f + (a_y - second) / (2.0f * NOISE_EDGE_BLEND);

    // Z-dominant
    } else if (a_z >= a_x && a_z >= a_y) {
        p_z_1 = s_z;
        if (a_x > a_y) {
            p_x_2 = s_x;
            second = a_x;
        } else {
            p_y_2 = s_y;
            second = a_y;
        }
        t = 0.5f + (a_z - second) / (2.0f * NOISE_EDGE_BLEND);
    
    // X-dominant
    } else {
        p_x_1 = s_x;
        if (a_y >= a_z) {
            p_y_2 = s_y;
            second = a_y;
        } else {
            p_z_2 = s_z;
            second = a_z;
        }
        t = 0.5f + (a_x - second) / (2.0f * NOISE_EDGE_BLEND);
    }

    if (t < 0.0) t = 0.0;
    else if (t > 1.0 || !EDGE_BLEND) t = 1.0;

    int out_x = static_cast<int>(p_x_2 + (p_x_1 - p_x_2) * t);
    int out_y = static_cast<int>(p_y_2 + (p_y_1 - p_y_2) * t);
    int out_z = static_cast<int>(p_z_2 + (p_z_1 - p_z_2) * t);

    return Vector3I{out_x, out_y, out_z};
}

template <typename T> Vector3<T> levelPosition_From_WorldPosition(Vector3<T> world_position, World& r_world) {
    const QuaternionD rotation = getWorldRotationQuat(r_world);
    const Vector3D rotated_position = rotation.quaternionRotateVector(world_position);

    return rotated_position + r_world.world_state.world_level_position;
}

template <typename T> Vector3<T> worldPosition_From_LevelPosition(Vector3<T> level_position, World& r_world) {
    Vector3<T> translation = level_position - r_world.world_state.world_level_position;
    QuaternionD rotation = getWorldRotationQuat(r_world).quaternionInverse();

    return rotation.quaternionRotateVector(translation);
}

template <typename T> float polarPositionInWorld_From_PositionInWorld(Vector3<T> world_position) {
    float x = static_cast<float>(world_position.x);
    float y = static_cast<float>(world_position.y);
    float z = static_cast<float>(world_position.z);

    float ax = std::abs(x);
    float ay = std::abs(y);
    float az = std::abs(z);

    float equatorial_axis = std::max(ax, az);

    // Polar faces
    if (ay >= equatorial_axis) {
        if (ay == 0.0f) return 0.0f;

        float polar = 1.0f - 0.5f * (equatorial_axis / ay);
        return y >= 0.0f ? polar : -polar;
    }

    // Equatorial faces
    if (equatorial_axis == 0.0f) return 0.0f;

    return 0.5f * y / equatorial_axis;
}

template <typename T> Vector3<T> surfacePositionInWorld_From_PositionInWorld(Vector3<T> world_position) {
    float x = static_cast<float>(world_position.x);
    float y = static_cast<float>(world_position.y);
    float z = static_cast<float>(world_position.z);

    float ax = std::abs(x);
    float ay = std::abs(y);
    float az = std::abs(z);

    float n;
    float u;
    float v;

    // North Face (+Y)
    if (ay >= ax && ay >= az && y >= 0) {
        n = y;
        u = z + std::abs(n) * 3;
        v = x + std::abs(n);
        return Vector3<T>{static_cast<T>(u), static_cast<T>(v), static_cast<T>(n)};
    }

    // South Face (-Y)
    if (ay >= ax && ay >= az && y <= 0) {
        n = y;
        u = z + std::abs(n) * 3;
        v = -x + std::abs(n) * 5;
        return Vector3<T>{static_cast<T>(u), static_cast<T>(v), static_cast<T>(n)};
    }

    // West Face (+Z)
    if (az >= ax && az >= ay && z <= 0) {
        n = z;
        u = x + std::abs(n);
        v = -y + std::abs(n) * 3;
        return Vector3<T>{static_cast<T>(u), static_cast<T>(v), static_cast<T>(n)};
    }

    // East Face (-Z)
    if (az >= ax && az >= ay && z >= 0) {
        n = z;
        u = -x + std::abs(n) * 5;
        v = -y + std::abs(n) * 3;
        return Vector3<T>{static_cast<T>(u), static_cast<T>(v), static_cast<T>(n)};
    }
    
    // Main Face (+X)
    if (ax >= ay && ax >= az && x <= 0) {
        n = x;
        u = z + std::abs(n) * 3;
        v = -y + std::abs(n) * 3;
        return Vector3<T>{static_cast<T>(u), static_cast<T>(v), static_cast<T>(n)};
    }

    // Anti Face (-X)
    if (ax >= ay && ax >= az && x >= 0) {
        n = x;
        u = -z + std::abs(n) * 7;
        v = -y + std::abs(n) * 3;
        return Vector3<T>{static_cast<T>(u), static_cast<T>(v), static_cast<T>(n)};
    }
}

template <typename T> Vector3<T> positionInWorld_From_SurfacePositionInWorld(Vector3<T> surface_position) {
    int world_mantle_radius = surface_position.z;
    Vector3<T> world_position;
    // surface coords are practically 2D, but technically 3D: (u, v, n), where n is the constant world mantle radius.

    // take the u,v and determine which world face it is on

    // surface_position.x is in (1, 2*world_mantle_radius * 4)
    // (int(surface_position.x) - 1) is in (0, world_mantle_radius * 4 - 1), this is needed for integer division to not overflow into a fifth sector, which does not exist

    // surface_position.y is in (1, 2*world_mantle_radius * 3)

    // floor division with integers (should be either 0, 1, 2, 3)

    /*
    The world's surface coordinates refer to the cube-world flattened into a cube-net like this:
    1u 2u 3u 4u         axes are u_sector (u) and v_sector (v)
    .. +Y .. ..  1v
    +Z +X -Z -X  2v
    .. -Y .. ..  3v

    surface coordinates should never contain any values that fall within the regions with '..', for all world coordinates.
    */

    int u_sector = (int(surface_position.x) - 1) / (int(surface_position.z) * 2) + 1;  // result is either 1,2,3,4
    int v_sector = (int(surface_position.y) - 1) / (int(surface_position.z) * 2) + 1;  // result is either 1,2,3

    int u_remainder = (int(surface_position.x) - 1) % (surface_position.z * 2) + 1; // is in (1, 2*radius)
    int v_remainder = (int(surface_position.y) - 1) % (surface_position.z * 2) + 1; // is in (1, 2*radius)

    // On North Face
    if (v_sector == 1) {
        world_position.y = surface_position.z;  // y is the radius
        world_position.x = v_remainder - surface_position.z;  // make sure u is x and it should be minus. need to come up with a convention for this first
        world_position.z = -(u_remainder - surface_position.z);
        // u is -z, v is +x
    }

    // On South Face
    else if (v_sector == 3) {
        world_position.y = -surface_position.z;
        world_position.x = -(v_remainder - surface_position.z);
        world_position.z = -(u_remainder - surface_position.z);
    }

    // On Equatorial Face
    else {

        // On Western Face
        if (u_sector == 1) {
            world_position.z = surface_position.z;
            world_position.x = u_remainder - surface_position.z;
            world_position.y = -(v_remainder - surface_position.z);
        }
        
        // On Main Face
        else if (u_sector == 2) {
            world_position.x = surface_position.z;
            world_position.z = -(u_remainder - surface_position.z);
            world_position.y = -(v_remainder - surface_position.z);
        }

        // On Eastern Face
        else if (u_sector == 3) {
            world_position.z = -surface_position.z;
            world_position.x = -(u_remainder - surface_position.z);
            world_position.y = -(v_remainder - surface_position.z);
        }

        // On Antipodean Face
        else {
            world_position.x = -surface_position.z;
            world_position.z = u_remainder - surface_position.z;
            world_position.y = -(v_remainder - surface_position.z);
        }
    }

    return world_position;
}

QuaternionD getWorldRotationQuat(World& r_world) {
    return QuaternionD::axisAngleQuaternion(Vector3D{0.0, 1.0, 0.0}, r_world.world_state.world_rotation_radians);
}

Vector3D levelDirection_From_WorldDirection(Vector3D world_orientation, World& r_world) {
    QuaternionD rotation = getWorldRotationQuat(r_world);
    return rotation.quaternionRotateVector(world_orientation).vectorNormalized();
}

Vector3D WorldDirection_From_LevelDirection(Vector3D level_direction, World& r_world) {
    QuaternionD rotation = getWorldRotationQuat(r_world).quaternionInverse();;
    return rotation.quaternionRotateVector(level_direction).vectorNormalized();
}

std::uint32_t seed_From_SeedString(std::string string) {
    std::uint32_t hash = 2166136261;

    for (unsigned char character : string) {
        hash ^= character;
        hash *= 16777619;
    }
    if (hash > 0) hash *= -1;
    
    return hash;
}

std::string levelDirectionString_From_LevelDirection(Vector3D level_direction) {
    double x = level_direction.x;
    double y = level_direction.y;
    double z = level_direction.z;

    double ax = std::abs(x);
    double ay = std::abs(y);
    double az = std::abs(z);

    std::string sx = "-";
    if (x > 0) sx = "+";
    std::string sy = "-";
    if (y > 0) sy = "+";
    std::string sz = "-";
    if (z > 0) sz = "+";
    
    if (ax > ay && ax > az) return "X" + sx;
    if (ay > ax && ay > az) return "Y" + sy;
    if (az > ax && az > ay) return "Z" + sz;

    return "NA";
}

std::string worldDirectionString_From_WorldDirection(Vector3D level_direction, World& r_world) {
    Vector3D world_direction = WorldDirection_From_LevelDirection(level_direction, r_world);
    return levelDirectionString_From_LevelDirection(world_direction);  // function says level direction, but it works with world direction too
}

std::array<int, CHUNK_SIZE> makeCenteredAxisValues(int start, int end) {
    std::vector<int> values_vector;
    values_vector.reserve(end - start);

    for (int i = start; i < end; ++i) values_vector.push_back(i);

    std::array<int, CHUNK_SIZE> values_array; 

    std::copy(values_vector.begin(), values_vector.end(), values_array.begin());

    return values_array;
}

ChunkCoordinateAxes chunkWorldCoordsArray(ChunkId& chunk_id, World& r_world) {
    int start_x = chunk_id.value.x * CHUNK_SIZE;
    int start_y = chunk_id.value.y * CHUNK_SIZE;
    int start_z = chunk_id.value.z * CHUNK_SIZE;

    auto makeCenteredAxisValues = [](int start, int end) {
        std::vector<int> values_vector;
        values_vector.reserve(end - start);
        for (int i = start; i < end; ++i) values_vector.push_back(i);
        std::array<int, CHUNK_SIZE> values_array; 
        std::copy(values_vector.begin(), values_vector.end(), values_array.begin());
        return values_array;
    };

    return ChunkCoordinateAxes{
        makeCenteredAxisValues(start_x, start_x + CHUNK_SIZE),
        makeCenteredAxisValues(start_y, start_y + CHUNK_SIZE),
        makeCenteredAxisValues(start_z, start_z + CHUNK_SIZE)
    };
}

// In Frustrum
bool levelPositionIsInFrustrum(Vector3D object_level_position, float tan_vertical_fov, float tan_horizontal_fov, Player& r_player) {
    Vector3D player_to_object = object_level_position - r_player.player_state.player_level_position + r_player.player_state.player_look * CHUNK_SIZE * 2;
    
    Vector3D camera_forward = r_player.player_state.player_look.vectorNormalized();

    double forward_dot = dotProduct(player_to_object, camera_forward);
    if (forward_dot <= 0.0f) return false;

    Vector3D camera_right = crossProduct(camera_forward, r_player.player_state.player_up).vectorNormalized();
    Vector3D camera_up = crossProduct(camera_right, camera_forward).vectorNormalized();

    double right_dot = dotProduct(player_to_object, camera_right);
    double up_dot = dotProduct(player_to_object, camera_up);

    return (
        (std::abs(right_dot) <= forward_dot * tan_horizontal_fov + CHUNK_SIZE) &&
        (std::abs(up_dot) <= forward_dot * tan_vertical_fov + CHUNK_SIZE)
    );
}

RayCastCube rayCastCube(World& r_world, Vector3D world_position, Vector3D direction, int distance, double step) {
    Vector3I previous_cube_position;

    std::optional<Vector3I> cube_position;
    std::optional<Vector3I> last_empty_cube_position;
    std::optional<CubeId> cube_id;

    int steps = std::max(1, static_cast<int>(distance / step));

    for (int i = 0; i <= steps; ++i) {
        Vector3D ray_position = world_position + direction * i * step + 0.5;  // 0.5 needed since cubes are 0.5 offset from world integer pos
        cube_position = ray_position.vectorToIntegersFloored();
        
        if (cube_position == previous_cube_position) continue;
        previous_cube_position = *cube_position;

        if (!worldPositionIsInWorld(Vector3I{*cube_position}, r_world)) continue;

        cube_id = cubeId_From_PositionInWorld(Vector3I{*cube_position}, r_world);
        if (cube_id == CubeId::Air) {
            last_empty_cube_position = cube_position;
            continue;
        }
        return {*cube_position, *last_empty_cube_position, *cube_id};
    }
    return {std::nullopt, *last_empty_cube_position, std::nullopt};
}

AxisDirection getOppositeAxisDirection(AxisDirection axis_direction) {
    switch (axis_direction) { 
    case (AxisDirection::xPos): return AxisDirection::xNeg;
    case (AxisDirection::xNeg): return AxisDirection::xPos;
    case (AxisDirection::yPos): return AxisDirection::yNeg;
    case (AxisDirection::yNeg): return AxisDirection::yPos;
    case (AxisDirection::zPos): return AxisDirection::zNeg;
    case (AxisDirection::zNeg): return AxisDirection::zPos;
    default: return AxisDirection::NONE;
    }
}

Vector3I getVector3I_From_AxisDirection(AxisDirection axis_direction) {
    switch (axis_direction) { 
    case (AxisDirection::xPos): return {1, 0, 0};
    case (AxisDirection::xNeg): return {-1, 0, 0};
    case (AxisDirection::yPos): return {0, 1, 0};
    case (AxisDirection::yNeg): return {0, -1, 0};
    case (AxisDirection::zPos): return {0, 0, 1};
    case (AxisDirection::zNeg): return {0, 0, -1};
    default: return {1, 0, 0};
    }
}

AxisDirection getAxisDirection_From_Vector3I(Vector3I offset) {
    if (offset == Vector3I{1, 0, 0}) return AxisDirection::xPos;
    else if (offset == Vector3I{-1, 0, 0}) return AxisDirection::xNeg;
    else if (offset == Vector3I{0, 1, 0}) return AxisDirection::yPos;
    else if (offset == Vector3I{0, -1, 0}) return AxisDirection::yNeg;
    else if (offset == Vector3I{0, 0, 1}) return AxisDirection::zPos;
    else return AxisDirection::zNeg;
}

float getAltitudeFraction(Vector3I world_position, AxisDirection world_face, World& r_world) {
    float height_field = 0.0f;

    switch (world_face) {
    case AxisDirection::xPos: height_field = float(world_position.x); break;
    case AxisDirection::xNeg: height_field = -float(world_position.x); break;
    case AxisDirection::yPos: height_field = float(world_position.y); break;
    case AxisDirection::yNeg: height_field = -float(world_position.y); break;
    case AxisDirection::zPos: height_field = float(world_position.z); break;
    case AxisDirection::zNeg: height_field = -float(world_position.z); break;
    default: height_field = float(world_position.x); break;
    }

    height_field -= float(r_world.world_parameters.mantle_radius_cubes);

    return height_field / r_world.world_parameters.land_height_cubes;
}

SlopeOrientation getSlopeOrientation_From_AxisDirections(AxisDirection d1, AxisDirection d2) {
    if (d1 == AxisDirection::yNeg || d2 == AxisDirection::yNeg) {
        if (d1 == AxisDirection::xPos || d2 == AxisDirection::xPos) return SlopeOrientation::yNeg_xPos;
        else if (d1 == AxisDirection::xNeg || d2 == AxisDirection::xNeg) return SlopeOrientation::yNeg_xNeg;
        else if (d1 == AxisDirection::zPos || d2 == AxisDirection::zPos) return SlopeOrientation::yNeg_zPos;
        else return SlopeOrientation::yNeg_zNeg;
    } else if (d1 == AxisDirection::yPos || d2 == AxisDirection::yPos) {
        if (d1 == AxisDirection::xPos || d2 == AxisDirection::xPos) return SlopeOrientation::yPos_xPos;
        else if (d1 == AxisDirection::xNeg || d2 == AxisDirection::xNeg) return SlopeOrientation::yPos_xNeg;
        else if (d1 == AxisDirection::zPos || d2 == AxisDirection::zPos) return SlopeOrientation::yPos_zPos;
        else return SlopeOrientation::yPos_zNeg;
    } else if (d1 == AxisDirection::xPos || d2 == AxisDirection::xPos) {
        if (d1 == AxisDirection::zPos || d2 == AxisDirection::zPos) return SlopeOrientation::xPos_zPos;
        else return SlopeOrientation::xPos_zNeg;
    } else {
        if (d1 == AxisDirection::zPos || d2 == AxisDirection::zPos) return SlopeOrientation::xNeg_zPos;
        else return SlopeOrientation::xNeg_zNeg;
    }
}

AxisDirections getAxisDirections_From_SlopeOrientation(SlopeOrientation slope_orientation) {
    switch (slope_orientation) {
    case SlopeOrientation::yPos_xPos: return AxisDirections{.first = AxisDirection::yPos, .second = AxisDirection::xPos};
    case SlopeOrientation::yPos_xNeg: return AxisDirections{.first = AxisDirection::yPos, .second = AxisDirection::xNeg};
    case SlopeOrientation::yPos_zPos: return AxisDirections{.first = AxisDirection::yPos, .second = AxisDirection::zPos};
    case SlopeOrientation::yPos_zNeg: return AxisDirections{.first = AxisDirection::yPos, .second = AxisDirection::zNeg};

    case SlopeOrientation::yNeg_xPos: return AxisDirections{.first = AxisDirection::yNeg, .second = AxisDirection::xPos};
    case SlopeOrientation::yNeg_xNeg: return AxisDirections{.first = AxisDirection::yNeg, .second = AxisDirection::xNeg};
    case SlopeOrientation::yNeg_zPos: return AxisDirections{.first = AxisDirection::yNeg, .second = AxisDirection::zPos};
    case SlopeOrientation::yNeg_zNeg: return AxisDirections{.first = AxisDirection::yNeg, .second = AxisDirection::zNeg};

    case SlopeOrientation::xPos_zPos: return AxisDirections{.first = AxisDirection::xPos, .second = AxisDirection::zPos};
    case SlopeOrientation::xPos_zNeg: return AxisDirections{.first = AxisDirection::xPos, .second = AxisDirection::zNeg};
    case SlopeOrientation::xNeg_zPos: return AxisDirections{.first = AxisDirection::xNeg, .second = AxisDirection::zPos};
    default: return AxisDirections{.first = AxisDirection::xNeg, .second = AxisDirection::zNeg};
    }
}

// --- Explicit Template Instances: ---

template bool worldPositionIsInWorld<int>(Vector3<int>, World&);  // Line recommended by Claude Code, implemented by Michael. (Entry 23)
template bool worldPositionIsInWorld<double>(Vector3<double>, World&);  // Line recommended by Claude Code, implemented by Michael. (Entry 23)

template ChunkId chunkId_From_PositionInWorld<int>(Vector3<int>);  // Line recommended by Claude Code, implemented by Michael. (Entry 23)
template ChunkId chunkId_From_PositionInWorld<double>(Vector3<double>);  // Line recommended by Claude Code, implemented by Michael. (Entry 23)

template Vector3I cubePositionInWorld_From_PositionInWorld<double>(Vector3<double>);  // Line added by Claude Code. (Entry 23)
template CubeId cubeId_From_PositionInWorld<int>(Vector3<int>, World&);  // Line added by Claude Code. (Entry 23)
template CubeState* p_cubeDataUnique_From_PositionInWorld<int>(Vector3<int>, World&);  // Line added by Claude Code. (Entry 23)

template AxisDirection worldFace_From_PositionInWorld<int>(Vector3<int>);  // Line added by Claude Code. (Entry 23)
template AxisDirection worldFace_From_PositionInWorld<double>(Vector3<double>);  // Line added by Claude Code. (Entry 23)

template Vector3I gravityDirection_From_PositionInWorld<int>(Vector3<int>, World&);  // Line added by Claude Code. (Entry 23)
template Vector3I gravityDirection_From_PositionInWorld<double>(Vector3<double>, World&);  // Line added by Claude Code. (Entry 23)
template Vector3I mantleProjectedPositionInWorld_From_PositionInWorld<int>(Vector3<int>, World&);  // Line added by Claude Code. (Entry 23)
template Vector3I mantleProjectedPositionInWorld_From_PositionInWorld<double>(Vector3<double>, World&);  // Line added by Claude Code. (Entry 23)

template Vector3<double> levelPosition_From_WorldPosition<double>(Vector3<double>, World&);  // Line recommended by Claude Code, implemented by Michael. (Entry 23)
template Vector3<double> worldPosition_From_LevelPosition<double>(Vector3<double>, World&);  // Line recommended by Claude Code, implemented by Michael. (Entry 23)
template float polarPositionInWorld_From_PositionInWorld<int>(Vector3<int>);  // Line added by Claude Code. (Entry 23)
template float polarPositionInWorld_From_PositionInWorld<double>(Vector3<double>);  // Line added by Claude Code. (Entry 23)
template Vector3<int> positionInWorld_From_SurfacePositionInWorld<int>(Vector3<int>);  // Line added by Claude Code. (Entry 23)

