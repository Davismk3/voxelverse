#include "chunk_mesh.hpp"

namespace {

    void smoothLighting(AxisDirection cube_face, Primitive& r_face_primitive, Vector3I cube_world_position, Vector3I neighbor_cube_world_position, AxisDirection world_face, uint8_t level, uint8_t original_level, World& r_world) {
        /*smoothLighting(Primitive& r_face_primitive, Vector3I cube_world_position, Vector3I neighbor_cube_world_position, FaceCheck& r_face_check, AxisDirection world_face, AxisDirection cube_face, World& r_world) {
        int bottom_left = 0;*/
        bool ignore_0 = false;
        bool ignore_1 = false;
        bool ignore_2 = false;
        bool ignore_3 = false;

        std::array<Vector3I, 4> neighbors_of_neighbor;
        std::array<Vector2I, 4> vertex_indices; 
        if (cube_face == AxisDirection::xPos || cube_face == AxisDirection::xNeg) {
            neighbors_of_neighbor = {Vector3I{0, 1, 0}, Vector3I{0, -1, 0}, Vector3I{0, 0, 1}, Vector3I{0, 0, -1}};
            /* for each face check, select the indices that share the same offset as above */
            if (cube_face == AxisDirection::xPos) vertex_indices = {Vector2I{1, 2}, Vector2I{0, 3}, Vector2I{2, 3}, Vector2I{0, 1}};
            else vertex_indices = {Vector2I{2, 3}, Vector2I{0, 1}, Vector2I{1, 2}, Vector2I{0, 3}};
        } else if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) {
            neighbors_of_neighbor = {Vector3I{1, 0, 0}, Vector3I{-1, 0, 0}, Vector3I{0, 0, 1}, Vector3I{0, 0, -1}};
            if (cube_face == AxisDirection::yPos) vertex_indices = {Vector2I{2, 3}, Vector2I{0, 1}, Vector2I{1, 2}, Vector2I{0, 3}};
            else vertex_indices = {Vector2I{1, 2}, Vector2I{0, 3}, Vector2I{2, 3}, Vector2I{0, 1}};
        } else {
            neighbors_of_neighbor = {Vector3I{0, 1, 0}, Vector3I{0, -1, 0}, Vector3I{1, 0, 0}, Vector3I{-1, 0, 0}};
            if (cube_face == AxisDirection::zPos) vertex_indices = {Vector2I{2, 3}, Vector2I{0, 1}, Vector2I{1, 2}, Vector2I{0, 3}};
            else vertex_indices = {Vector2I{1, 2}, Vector2I{0, 3}, Vector2I{2, 3}, Vector2I{0, 1}};
        }

        // Per-Vertex Occlusion: Michael attempted this himself (darken/relight passes, commented out below) and was close; Claude Code's per-vertex side/side/corner method is more efficient and intuitive.  // Line added by Claude Code. (Entry 26)
        auto isSolid = [&](Vector3I p) {
            return solid_table[size_t(cubeId_From_PositionInWorld(p, r_world))];
        };
        // -
        // the two in-plane axes for this face (unit offsets)
        Vector3I axis_a, axis_b;
        if (cube_face == AxisDirection::xPos || cube_face == AxisDirection::xNeg) { axis_a = {0, 1, 0}; axis_b = {0, 0, 1}; }
        else if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) { axis_a = {1, 0, 0}; axis_b = {0, 0, 1}; }
        else { axis_a = {1, 0, 0}; axis_b = {0, 1, 0}; }
        // -
        auto signAlong = [&](const Vertex& v, Vector3I axis) {
            float d = (v.x - cube_world_position.x) * axis.x
                    + (v.y - cube_world_position.y) * axis.y
                    + (v.z - cube_world_position.z) * axis.z;
            return d > 0.0f ? 1 : -1;
        };
        // -
        // Sloped Face Detection: a face whose normal has two non-zero axes is a sloped face  // Line added by Claude Code. (Entry 30)
        Vector3I slope_normal = {0, 0, 0};  // Line added by Claude Code. (Entry 30)
        if (r_face_primitive.vertices.size() >= 3) {  // Line added by Claude Code. (Entry 30)
            const Vertex& v0 = r_face_primitive.vertices[0]; const Vertex& v1 = r_face_primitive.vertices[1]; const Vertex& v2 = r_face_primitive.vertices[2];  // Line added by Claude Code. (Entry 30)
            float e1x = v1.x - v0.x, e1y = v1.y - v0.y, e1z = v1.z - v0.z, e2x = v2.x - v0.x, e2y = v2.y - v0.y, e2z = v2.z - v0.z;  // Line added by Claude Code. (Entry 30)
            float nx = e1y * e2z - e1z * e2y, ny = e1z * e2x - e1x * e2z, nz = e1x * e2y - e1y * e2x;  // Line added by Claude Code. (Entry 30) (outward normal, counter-clockwise winding)
            slope_normal = {(nx > 0.01f) - (nx < -0.01f), (ny > 0.01f) - (ny < -0.01f), (nz > 0.01f) - (nz < -0.01f)};  // Line added by Claude Code. (Entry 30) (sign of each axis)
        }  // Line added by Claude Code. (Entry 30)
        bool face_is_sloped = (slope_normal.x != 0) + (slope_normal.y != 0) + (slope_normal.z != 0) >= 2;  // Line added by Claude Code. (Entry 30)
        // -
        for (Vertex& vertex : r_face_primitive.vertices) {
            // Sample Cell: sloped faces sample the cell each vertex actually touches (nudge outward along the normal, round to a cell), instead of the one cube_face neighbor  // Line added by Claude Code. (Entry 30)
            Vector3I base = neighbor_cube_world_position;  // Line added by Claude Code. (Entry 30)
            if (face_is_sloped) base = Vector3I{  // Line added by Claude Code. (Entry 30) (the axis along the slope edge stays at the cube's own coordinate)
                slope_normal.x == 0 ? cube_world_position.x : int(std::round(vertex.x + 0.35f * slope_normal.x)),  // Line added by Claude Code. (Entry 30)
                slope_normal.y == 0 ? cube_world_position.y : int(std::round(vertex.y + 0.35f * slope_normal.y)),  // Line added by Claude Code. (Entry 30)
                slope_normal.z == 0 ? cube_world_position.z : int(std::round(vertex.z + 0.35f * slope_normal.z))};  // Line added by Claude Code. (Entry 30)
            Vector3I a = axis_a * signAlong(vertex, axis_a);
            Vector3I b = axis_b * signAlong(vertex, axis_b);
            int side1  = isSolid(base + a);  // Line slightly edited by Claude Code. (Entry 30) (neighbor_cube_world_position -> base)
            int side2  = isSolid(base + b);  // Line slightly edited by Claude Code. (Entry 30) (neighbor_cube_world_position -> base)
            int corner = isSolid(base + a + b);  // Line slightly edited by Claude Code. (Entry 30) (neighbor_cube_world_position -> base)
            int occlusion = (side1 && side2) ? 3 : side1 + side2 + corner;
            if (face_is_sloped && isSolid(base)) occlusion = 3;  // Line added by Claude Code. (Entry 30) (sample cell itself is solid: the vertex sits in a crevice)
            int vertex_level = std::max(int(original_level) - occlusion * level, int(MINIMUM_LIGHT_LEVEL));
            setVertex_NaturalLight_One(vertex, vertex_level, world_face);
        }


        // Michael's Original Attempt (kept for reference)  // Line added by Claude Code. (Entry 26)
        /*// darken
        for (int i = 0; i < neighbors_of_neighbor.size(); i++) {
            Vector3I face = neighbors_of_neighbor[i];
            iterate over blocks neighboring the neighbor
            Vector3I neighbor_neighbor_cube_world_position = neighbor_cube_world_position + face;
            CubeId neighbor_neighbor_cube_id = cubeId_From_PositionInWorld(neighbor_neighbor_cube_world_position, r_world);
            if (neighbor_neighbor_cube_id == CubeId::Air) continue;
            CubeParameters neighbor_neighbor_cube_parameters = cubeParameters_From_CubeId(neighbor_neighbor_cube_id);
            if (neighbor_neighbor_cube_parameters.is_liquid) continue;

            setVertex_NaturalLight_One(r_face_primitive.vertices[vertex_indices[i].u], level, world_face);
            setVertex_NaturalLight_One(r_face_primitive.vertices[vertex_indices[i].v], level, world_face);
        }

        // relight
        for (int i = 0; i < neighbors_of_neighbor.size(); i++) {
            Vector3I face = neighbors_of_neighbor[i];
             iterate over blocks neighboring the neighbor
            Vector3I neighbor_neighbor_cube_world_position = neighbor_cube_world_position + face;
            CubeId neighbor_neighbor_cube_id = cubeId_From_PositionInWorld(neighbor_neighbor_cube_world_position, r_world);
            CubeParameters neighbor_neighbor_cube_parameters = cubeParameters_From_CubeId(neighbor_neighbor_cube_id);
            
            if (neighbor_neighbor_cube_id == CubeId::Air || neighbor_neighbor_cube_parameters.is_liquid) {
                Vector3I next_to_original_cube_world_position = cube_world_position + face;
                if (worldPositionIsInWorld(next_to_original_cube_world_position, r_world)) {
                    CubeId next_to_original_cube_id = cubeId_From_PositionInWorld(next_to_original_cube_world_position, r_world);
                    CubeParameters next_to_original_cube_parameters = cubeParameters_From_CubeId(next_to_original_cube_id);
                    if (next_to_original_cube_id == CubeId::Air || next_to_original_cube_parameters.is_liquid) {
                        setVertex_NaturalLight_One(r_face_primitive.vertices[vertex_indices[i].u], original_level, world_face);
                        setVertex_NaturalLight_One(r_face_primitive.vertices[vertex_indices[i].v], original_level, world_face);
                    }
                }
            }
        }
    */
    
    }

    void createAndAppendPrimitives(World& world, Vector3I cube_world_position, Vector3I neighbor_cube_world_position, AxisDirection cube_face, const CubeParameters& cube_data_shared, CubeState& r_cube_data_unique, CubeState& r_neighbor_cube_data_unique, ChunkPrimitive& s_chunk_primitive) {
        AxisDirection world_face = worldFace_From_PositionInWorld(neighbor_cube_world_position);
        Primitive face_primitive;
        
        // Build Primitives
        if (getSlope(r_cube_data_unique)) face_primitive = slopeFacePrimitives(cube_world_position, cube_face, cube_data_shared, r_cube_data_unique);
        else face_primitive = cubeFacePrimitives(cube_world_position, cube_face, cube_data_shared, r_cube_data_unique, world_face);

        // Tint
        setPrimitive_VoxelverseTint(face_primitive, cube_data_shared.tint);

        // Slope Light Source: a slope's slanted face is built on the cube face opposite its first full face, but it also opens into the cell opposite its second full face; when the cube-face cell is opaque, light the slanted face from that open cell instead  // Line added by Claude Code. (Entry 44)
        CubeState* p_light_cube_data_unique = &r_neighbor_cube_data_unique;  // Line added by Claude Code. (Entry 44)
        if (getSlope(r_cube_data_unique)) {  // Line added by Claude Code. (Entry 44)
            AxisDirections axis_directions = getAxisDirections_From_SlopeOrientation(getSlopeOrientation(r_cube_data_unique));  // Line added by Claude Code. (Entry 44)
            const CubeParameters& neighbor_cube_parameters = cubeParameters_From_CubeId(r_neighbor_cube_data_unique.cube_id);  // Line added by Claude Code. (Entry 44)
            bool neighbor_is_opaque = !neighbor_cube_parameters.is_translucent && !neighbor_cube_parameters.is_alpha;  // Line added by Claude Code. (Entry 44)
            if (cube_face == getOppositeAxisDirection(axis_directions.first) && neighbor_is_opaque) {  // Line added by Claude Code. (Entry 44)
                Vector3I open_cube_world_position = cube_world_position + getVector3I_From_AxisDirection(getOppositeAxisDirection(axis_directions.second));  // Line added by Claude Code. (Entry 44)
                CubeState* p_open_cube_data_unique = p_cubeDataUnique_From_PositionInWorld(open_cube_world_position, world);  // Line added by Claude Code. (Entry 44) (nullptr if outside the world or its chunk isn't loaded)
                if (p_open_cube_data_unique != nullptr) p_light_cube_data_unique = p_open_cube_data_unique;  // Line added by Claude Code. (Entry 44)
            }  // Line added by Claude Code. (Entry 44)
        }  // Line added by Claude Code. (Entry 44)
        CubeState& r_light_cube_data_unique = *p_light_cube_data_unique;  // Line added by Claude Code. (Entry 44)

        // Cube Does Not Emit Light
        if (!cubeEmitsLight(cube_data_shared)) {

            // Side Lighting
            std::uint8_t side_lighting_attentuation = 0;
            if (!cube_data_shared.is_liquid) {
                switch (world_face) {
                case AxisDirection::xPos:
                    if (cube_face == AxisDirection::zPos || cube_face == AxisDirection::zNeg) side_lighting_attentuation = 1;
                    else if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) side_lighting_attentuation = 2;
                    break;
                case AxisDirection::xNeg:
                    if (cube_face == AxisDirection::zPos || cube_face == AxisDirection::zNeg) side_lighting_attentuation = 2;
                    else if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) side_lighting_attentuation = 1;
                    break;
                case AxisDirection::yPos:
                    if (cube_face == AxisDirection::zPos || cube_face == AxisDirection::zNeg) side_lighting_attentuation = 1;
                    else if (cube_face == AxisDirection::xPos || cube_face == AxisDirection::xNeg) side_lighting_attentuation = 2;
                    break;
                case AxisDirection::yNeg:
                    if (cube_face == AxisDirection::zPos || cube_face == AxisDirection::zNeg) side_lighting_attentuation = 2;
                    else if (cube_face == AxisDirection::xPos || cube_face == AxisDirection::xNeg) side_lighting_attentuation = 1;
                    break;
                case AxisDirection::zPos:
                    if (cube_face == AxisDirection::xPos || cube_face == AxisDirection::xNeg) side_lighting_attentuation = 1;
                    else if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) side_lighting_attentuation = 2;
                    break;
                case AxisDirection::zNeg:
                    if (cube_face == AxisDirection::xPos || cube_face == AxisDirection::xNeg) side_lighting_attentuation = 2;
                    else if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) side_lighting_attentuation = 1;
                    break;
                default: break;
                }
            }
            auto attenuatedNaturalLight = [side_lighting_attentuation](CubeState& r_neighbor_cube_data_unique, AxisDirection world_face) {
                return std::uint8_t(std::max(int(getNaturalLight(r_neighbor_cube_data_unique, world_face) - side_lighting_attentuation), int(MINIMUM_LIGHT_LEVEL)));
            };

            // Artificial Lighting
            /* Vector4I artificial_light = getArtificialLight(r_neighbor_cube_data_unique); */  // Line removed by Claude Code. (Entry 44)
            Vector4I artificial_light = getArtificialLight(r_light_cube_data_unique);  // Line significantly edited by Claude Code. (Entry 44)
            int red = artificial_light.x; int green = artificial_light.y; int blue = artificial_light.z; int black = artificial_light.w;
            if (cube_data_shared.is_fluorescent && black > 0) {
                uint8_t b = std::max(std::min(int(MAX_LIGHTING_LEVEL), black), blue);
                /* setArtificialLight_Blue(r_neighbor_cube_data_unique, b); */  // Line removed by Claude Code. (Entry 44)
                setArtificialLight_Blue(r_light_cube_data_unique, b);  // Line significantly edited by Claude Code. (Entry 44)
            }
            setPrimitive_ArtificialLight(face_primitive, red, green, blue);
        
            // Natural Lighting 
            setPrimitive_NaturalLight_AffectedBy(face_primitive, true);

            int smooth_light_attenuation_value = cube_data_shared.is_shiney ? 1 : 1;

            setPrimitive_NaturalLight_All(
                face_primitive,
                /* attenuatedNaturalLight(r_neighbor_cube_data_unique, AxisDirection::xPos), */  // Line removed by Claude Code. (Entry 44)
                attenuatedNaturalLight(r_light_cube_data_unique, AxisDirection::xPos),  // Line significantly edited by Claude Code. (Entry 44)
                /* attenuatedNaturalLight(r_neighbor_cube_data_unique, AxisDirection::xNeg), */  // Line removed by Claude Code. (Entry 44)
                attenuatedNaturalLight(r_light_cube_data_unique, AxisDirection::xNeg),  // Line significantly edited by Claude Code. (Entry 44)
                /* attenuatedNaturalLight(r_neighbor_cube_data_unique, AxisDirection::yPos), */  // Line removed by Claude Code. (Entry 44)
                attenuatedNaturalLight(r_light_cube_data_unique, AxisDirection::yPos),  // Line significantly edited by Claude Code. (Entry 44)
                /* attenuatedNaturalLight(r_neighbor_cube_data_unique, AxisDirection::yNeg), */  // Line removed by Claude Code. (Entry 44)
                attenuatedNaturalLight(r_light_cube_data_unique, AxisDirection::yNeg),  // Line significantly edited by Claude Code. (Entry 44)
                /* attenuatedNaturalLight(r_neighbor_cube_data_unique, AxisDirection::zPos), */  // Line removed by Claude Code. (Entry 44)
                attenuatedNaturalLight(r_light_cube_data_unique, AxisDirection::zPos),  // Line significantly edited by Claude Code. (Entry 44)
                /* attenuatedNaturalLight(r_neighbor_cube_data_unique, AxisDirection::zNeg) */  // Line removed by Claude Code. (Entry 44)
                attenuatedNaturalLight(r_light_cube_data_unique, AxisDirection::zNeg)  // Line significantly edited by Claude Code. (Entry 44)
            );

            // Smooth Light
            if (SMOOTH_LIGHTING) {
                /* uint8_t original_level = getNaturalLight(r_neighbor_cube_data_unique, world_face); */  // Line removed by Claude Code. (Entry 44)
                uint8_t original_level = getNaturalLight(r_light_cube_data_unique, world_face);  // Line significantly edited by Claude Code. (Entry 44)
                smoothLighting(cube_face, face_primitive, cube_world_position, neighbor_cube_world_position, world_face, smooth_light_attenuation_value, original_level, world);
            }
        }

        // Cube's World Face
        setPrimitive_WorldFace(face_primitive, world_face);

        if (cube_data_shared.is_translucent) s_chunk_primitive.chunk_primitive_translucent.appendPrimitive(face_primitive);
        else s_chunk_primitive.chunk_primitive_opaque.appendPrimitive(face_primitive);
    }

    const ChunkAllCubeStates* findChunkCubeDataUnique(const ChunkId& neighbor_chunk, World& world) {
        auto it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(neighbor_chunk);
        if (it == world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) return nullptr;
        return &it->second;
    };

    std::array<ChunkAllCubeStates*, 27> buildChunkNeighborhood(const ChunkId& chunk_id, World& world) {
        std::array<ChunkAllCubeStates*, 27> neighborhood{};
        for (int xi = -1; xi <= 1; xi++) {
            for (int yi = -1; yi <= 1; yi++) {
                for (int zi = -1; zi <= 1; zi++) {
                    // xi = -1 -> y = -1 -> z = -1
                    //-1, -1, (-1, 0, 1)
                    ChunkId neighbor_chunk = ChunkId{chunk_id.value + Vector3I{xi, yi, zi}};
                    auto it = world.world_state.ChunkId_To_ChunkAllCubeStates_Map.find(neighbor_chunk);
                    if (it != world.world_state.ChunkId_To_ChunkAllCubeStates_Map.end()) neighborhood[(xi + 1) * 9 + (yi + 1) * 3 + (zi + 1)] = &it->second;
                }
            }
        }
        return neighborhood;
    }

}

void meshChunk(ChunkId& chunk, World& world) {

    // Initialize
    ChunkPrimitive s_chunk_primitive;
    ChunkAllCubeStates& r_chunk_all_cube_data_unique = world.world_state.ChunkId_To_ChunkAllCubeStates_Map[chunk];
    std::array<ChunkAllCubeStates*, 27> p_neighborhood_chunk_cube_states = buildChunkNeighborhood(chunk, world);

    // No-Neighbor Culling Step
    for (int i_x = 0; i_x < CHUNK_SIZE; ++i_x) {
        for (int i_y = 0; i_y < CHUNK_SIZE; ++i_y) {
            for (int i_z = 0; i_z < CHUNK_SIZE; ++i_z) {
                
                // Pull Cube Data
                Vector3I            cube_chunk_position = {i_x, i_y, i_z};
                CubeState&          r_cube_state = r_chunk_all_cube_data_unique.at(cube_chunk_position);
                if (r_cube_state.cube_id == CubeId::Air) continue;  // cube is air early exit
                CubeParameters&     r_cube_parameters = cubeParameters_From_CubeId(r_cube_state.cube_id);

                // Iterate Neighbors
                for (Vector3I offset : NEIGHBORS_FACE) {

                    Vector3I        neighbor_cube_chunk_position = cube_chunk_position + offset;
                    Vector3I        cube_world_position = cubePositionInWorld_From_CubePositionInChunk(cube_chunk_position, chunk);
                    Vector3I        neighbor_cube_world_position = cube_world_position + offset;
                    ChunkId         neighbor_chunk = {chunk.value + offset};
                    AxisDirection   cube_face = getAxisDirection_From_Vector3I(offset);
                    
                    CubeState*      p_neighbor_cube_state = nullptr;
                    CubeParameters* p_neighbor_cube_parameters = nullptr;
                    
                    bool neighbor_cube_in_another_chunk = !cubeIsInChunk(neighbor_cube_chunk_position);
                    bool cube_is_not_slope = !getSlope(r_cube_state);
                    bool cube_has_no_texture = !r_cube_parameters.cube_texture[0];
                    bool cube_not_opaque = r_cube_parameters.is_alpha || r_cube_parameters.is_translucent;

                    if (neighbor_cube_in_another_chunk) {
                        world.world_state.chunk_needs_meshing.insert(neighbor_chunk);
                        neighbor_cube_chunk_position = cubePositionInChunk_From_CubePositionInWorld(neighbor_cube_world_position);

                        // Pull Neighbor Cube Data
                        ChunkAllCubeStates* p_neighbor_chunk_cube_states = p_neighborhood_chunk_cube_states[(offset.x + 1) * 9 + (offset.y + 1) * 3 + (offset.z + 1)];
                        if (p_neighbor_chunk_cube_states == nullptr) continue;
                        p_neighbor_cube_state = &(p_neighbor_chunk_cube_states->at(neighbor_cube_chunk_position));
                        if (p_neighbor_cube_state == nullptr) continue;
                        p_neighbor_cube_parameters = &cubeParameters_From_CubeId(p_neighbor_cube_state->cube_id);
                        if (p_neighbor_cube_parameters == nullptr) continue;

                        // Booleans
                        bool neighbor_is_opaque = !p_neighbor_cube_parameters->is_translucent && !p_neighbor_cube_parameters->is_alpha;
                        bool neighbor_is_half = p_neighbor_cube_parameters->is_half;
                        bool neighbor_is_not_slope = !getSlope(*p_neighbor_cube_state);
                        bool cube_is_half_of_neighbor = r_cube_parameters.cube_id == p_neighbor_cube_parameters->half_version_id;
                        bool cube_is_neighbor = r_cube_state.cube_id == p_neighbor_cube_state->cube_id;
                        bool above_is_half_variant = neighbor_is_half && cube_face == worldFace_From_PositionInWorld(cube_world_position) ? true : false;
                        bool cull_interior_non_opaque_cubes = (cube_is_neighbor || above_is_half_variant) && cube_not_opaque;

                        /* if ((neighbor_is_opaque && neighbor_is_not_slope) || cube_has_no_texture || cube_is_half_of_neighbor || cull_interior_non_opaque_cubes) continue; */  // Line removed by Claude Code. (Entry 44)
                        if ((neighbor_is_opaque && neighbor_is_not_slope && cube_is_not_slope) || cube_has_no_texture || cube_is_half_of_neighbor || cull_interior_non_opaque_cubes) continue;  // Line significantly edited by Claude Code. (Entry 44) (a slope's faces were culled against solid blocks across chunk borders; now matches the interior branch)

                        if (!neighbor_is_not_slope && neighbor_is_opaque) {  // Line added by Claude Code. (Entry 44) (same as the interior branch: cull against a neighboring slope's full faces)
                            AxisDirections axis_directions = getAxisDirections_From_SlopeOrientation(getSlopeOrientation(*p_neighbor_cube_state));  // Line added by Claude Code. (Entry 44)
                            if (getOppositeAxisDirection(axis_directions.first) == cube_face || getOppositeAxisDirection(axis_directions.second) == cube_face) continue;  // Line added by Claude Code. (Entry 44)
                        }  // Line added by Claude Code. (Entry 44)

                        createAndAppendPrimitives(world, cube_world_position, neighbor_cube_world_position, cube_face, r_cube_parameters, r_cube_state, *p_neighbor_cube_state, s_chunk_primitive);

                        world.world_state.dirty_geometry_chunks.erase(chunk);
                        world.world_state.dirty_lighting_chunks.erase(chunk);

                        world.world_state.dirty_geometry_chunks.erase(neighbor_chunk);
                        world.world_state.dirty_lighting_chunks.erase(neighbor_chunk);

                    } else {

                        // Pull Neighbor Cube Data
                        CubeState&              r_neighbor_cube_state = r_chunk_all_cube_data_unique.at(neighbor_cube_chunk_position);
                        const CubeParameters&   neighbor_cube_parameters = cubeParameters_From_CubeId(r_neighbor_cube_state.cube_id);

                        // Booleans
                        bool neighbor_is_opaque = !neighbor_cube_parameters.is_translucent && !neighbor_cube_parameters.is_alpha;
                        bool neighbor_is_half = neighbor_cube_parameters.is_half;
                        bool neighbor_is_not_slope = !getSlope(r_neighbor_cube_state);
                        bool cube_is_half_of_neighbor = r_cube_parameters.cube_id == neighbor_cube_parameters.half_version_id;
                        bool cube_is_neighbor = r_cube_state.cube_id == r_neighbor_cube_state.cube_id;
                        bool above_is_half_variant = neighbor_is_half && cube_face == worldFace_From_PositionInWorld(cube_world_position) ? true : false;
                        bool cull_interior_non_opaque_cubes = (cube_is_neighbor || above_is_half_variant) && cube_not_opaque;
                        bool neighbor_is_slope = !neighbor_is_not_slope;

                        if ((neighbor_is_opaque && neighbor_is_not_slope && cube_is_not_slope) || cube_has_no_texture || cube_is_half_of_neighbor || cull_interior_non_opaque_cubes) continue;

                        if (neighbor_is_slope && neighbor_is_opaque) {
                            AxisDirections axis_directions = getAxisDirections_From_SlopeOrientation(getSlopeOrientation(r_neighbor_cube_state));
                            if (getOppositeAxisDirection(axis_directions.first) == cube_face || getOppositeAxisDirection(axis_directions.second) == cube_face) continue;
                        }

                        createAndAppendPrimitives(world, cube_world_position, neighbor_cube_world_position, cube_face, r_cube_parameters, r_cube_state, r_neighbor_cube_state, s_chunk_primitive);
                    }
                }
            }
        }
    }
    world.world_state.ChunkId_To_Mesh_Map[chunk].chunk_mesh_opaque.meshClear();
    world.world_state.ChunkId_To_Mesh_Map[chunk].chunk_mesh_translucent.meshClear();

    world.world_state.ChunkId_To_Mesh_Map.at(chunk).chunk_mesh_opaque.meshAppendPrimitives(s_chunk_primitive.chunk_primitive_opaque);
    world.world_state.ChunkId_To_Mesh_Map.at(chunk).chunk_mesh_translucent.meshAppendPrimitives(s_chunk_primitive.chunk_primitive_translucent);

    world.world_state.ChunkId_To_Mesh_Map.at(chunk).chunk_mesh_opaque.meshUpload();
    world.world_state.ChunkId_To_Mesh_Map.at(chunk).chunk_mesh_translucent.meshUpload();

    world.world_state.dirty_geometry_chunks.erase(chunk);
    world.world_state.dirty_lighting_chunks.erase(chunk);
}
