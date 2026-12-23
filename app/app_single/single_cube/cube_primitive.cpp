#include "cube_primitive.hpp"

namespace {
    
    // Directional Cube Handling
    CubeTexture getCubeFaceTexture(const CubeParameters& r_cube_parameters, CubeState& r_cube_state, AxisDirection cube_face, bool is_sloped) {
        
        // Spotlight Special Handling
        /*if (r_cube_parameters.cube_id == CubeId::Spotlight || r_cube_parameters.cube_id == CubeId::Spotlight_Red) {

            switch (getDirection(r_cube_state)) {
            case AxisDirection::xPos:
                if (cube_face == AxisDirection::xPos) return r_cube_parameters.cube_texture[2].value();
                else return r_cube_parameters.cube_texture[0].value();
                break;
            case AxisDirection::xNeg:
                if (cube_face == AxisDirection::xNeg) return r_cube_parameters.cube_texture[2].value();
                else return r_cube_parameters.cube_texture[0].value();
                break;
            case AxisDirection::yPos:
                if (cube_face == AxisDirection::yPos) return r_cube_parameters.cube_texture[2].value();
                else return r_cube_parameters.cube_texture[0].value();
                break;
            case AxisDirection::yNeg:
                if (cube_face == AxisDirection::yNeg) return r_cube_parameters.cube_texture[2].value();
                else return r_cube_parameters.cube_texture[0].value();
                break;
            case AxisDirection::zPos:
                if (cube_face == AxisDirection::zPos) return r_cube_parameters.cube_texture[2].value();
                else return r_cube_parameters.cube_texture[0].value();
                break;
            case AxisDirection::zNeg:
                if (cube_face == AxisDirection::zNeg) return r_cube_parameters.cube_texture[2].value();
                else return r_cube_parameters.cube_texture[0].value();
                break;
            default: break;
            }
        }
        */
        if (is_sloped) return r_cube_parameters.cube_texture[0].value();

        // General Top-Bottom Directionality
        switch (getDirection(r_cube_state)) {
        case AxisDirection::xPos:
            if (cube_face == AxisDirection::xPos) return r_cube_parameters.cube_texture[0].value();
            else if (cube_face == AxisDirection::xNeg) return r_cube_parameters.cube_texture[1].value();
            else return r_cube_parameters.cube_texture[2].value();
            break;
        case AxisDirection::xNeg:
            if (cube_face == AxisDirection::xPos) return r_cube_parameters.cube_texture[1].value();
            else if (cube_face == AxisDirection::xNeg) return r_cube_parameters.cube_texture[0].value();
            else return r_cube_parameters.cube_texture[2].value();
            break;
        case AxisDirection::yPos:
            if (cube_face == AxisDirection::yPos) return r_cube_parameters.cube_texture[0].value();
            else if (cube_face == AxisDirection::yNeg) return r_cube_parameters.cube_texture[1].value();
            else return r_cube_parameters.cube_texture[2].value();
            break;
        case AxisDirection::yNeg:
            if (cube_face == AxisDirection::yPos) return r_cube_parameters.cube_texture[1].value();
            else if (cube_face == AxisDirection::yNeg) return r_cube_parameters.cube_texture[0].value();
            else return r_cube_parameters.cube_texture[2].value();
            break;
        case AxisDirection::zPos:
            if (cube_face == AxisDirection::zPos) return r_cube_parameters.cube_texture[0].value();
            else if (cube_face == AxisDirection::zNeg) return r_cube_parameters.cube_texture[1].value();
            else return r_cube_parameters.cube_texture[2].value();
            break;
        case AxisDirection::zNeg:
            if (cube_face == AxisDirection::zPos) return r_cube_parameters.cube_texture[1].value();
            else if (cube_face == AxisDirection::zNeg) return r_cube_parameters.cube_texture[0].value();
            else return r_cube_parameters.cube_texture[2].value();
            break;
        default: break;
        }
    }

    FaceUVs resolveUVs(const CubeParameters& r_cube_parameters, CubeState& r_cube_state, AxisDirection cube_face, FaceUVs initial_face_uvs) {
        switch (getDirection(r_cube_state)) {
        case AxisDirection::xPos: return {initial_face_uvs.first, initial_face_uvs.second, initial_face_uvs.third, initial_face_uvs.fourth};
        case AxisDirection::xNeg: return {initial_face_uvs.third, initial_face_uvs.fourth, initial_face_uvs.first, initial_face_uvs.second};
        case AxisDirection::yPos: return {initial_face_uvs.fourth, initial_face_uvs.first, initial_face_uvs.second, initial_face_uvs.third};
        case AxisDirection::yNeg: return {initial_face_uvs.second, initial_face_uvs.third, initial_face_uvs.fourth, initial_face_uvs.first};
        case AxisDirection::zPos:
            if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) return {initial_face_uvs.fourth, initial_face_uvs.first, initial_face_uvs.second, initial_face_uvs.third};
            if (cube_face == AxisDirection::zPos || cube_face == AxisDirection::zNeg) return {initial_face_uvs.third, initial_face_uvs.second, initial_face_uvs.first, initial_face_uvs.fourth};
            return {initial_face_uvs.first, initial_face_uvs.second, initial_face_uvs.third, initial_face_uvs.fourth};
        case AxisDirection::zNeg:
            if (cube_face == AxisDirection::yPos || cube_face == AxisDirection::yNeg) return {initial_face_uvs.second, initial_face_uvs.third, initial_face_uvs.fourth, initial_face_uvs.first};
            if (cube_face == AxisDirection::xPos || cube_face == AxisDirection::xNeg) return {initial_face_uvs.third, initial_face_uvs.fourth, initial_face_uvs.first, initial_face_uvs.second};
            return {initial_face_uvs.fourth, initial_face_uvs.first, initial_face_uvs.second, initial_face_uvs.third};
        default: return {initial_face_uvs.fourth, initial_face_uvs.first, initial_face_uvs.second, initial_face_uvs.third};
        }
    }

    Vector2F midpointUV(const Vector2F& a, const Vector2F& b) {
        return {
            (a.u + b.u) * 0.5f,
            (a.v + b.v) * 0.5f
        };
    }

    FaceUVs cropHalfCubeUVs(FaceUVs uvs, AxisDirection cube_face, AxisDirection cube_direction) {
        const FaceUVs original = uvs;

        // X faces use Z horizontally and Y vertically.
        if (
            cube_face == AxisDirection::xPos ||
            cube_face == AxisDirection::xNeg
        ) {
            if (cube_direction == AxisDirection::yPos) {             // +Y shortened
                uvs.fourth = midpointUV(original.first, original.fourth);
                uvs.third  = midpointUV(original.second, original.third);
            } else if (cube_direction == AxisDirection::yNeg) {      // -Y shortened
                uvs.first  = midpointUV(original.first, original.fourth);
                uvs.second = midpointUV(original.second, original.third);
            } else if (cube_direction == AxisDirection::zPos) {      // +Z shortened
                uvs.second = midpointUV(original.first, original.second);
                uvs.third  = midpointUV(original.fourth, original.third);
            } else if (cube_direction == AxisDirection::zNeg) {      // -Z shortened
                uvs.first  = midpointUV(original.first, original.second);
                uvs.fourth = midpointUV(original.fourth, original.third);
            }
        }

        // Y faces use X horizontally and Z vertically.
        else if (
            cube_face == AxisDirection::yPos ||
            cube_face == AxisDirection::yNeg
        ) {
            if (cube_direction == AxisDirection::xPos) {             // +X shortened
                uvs.second = midpointUV(original.first, original.second);
                uvs.third  = midpointUV(original.fourth, original.third);
            } else if (cube_direction == AxisDirection::xNeg) {      // -X shortened
                uvs.first  = midpointUV(original.first, original.second);
                uvs.fourth = midpointUV(original.fourth, original.third);
            } else if (cube_direction == AxisDirection::zPos) {      // +Z shortened
                uvs.fourth = midpointUV(original.first, original.fourth);
                uvs.third  = midpointUV(original.second, original.third);
            } else if (cube_direction == AxisDirection::zNeg) {      // -Z shortened
                uvs.first  = midpointUV(original.first, original.fourth);
                uvs.second = midpointUV(original.second, original.third);
            }
        }

        // Z faces use X horizontally and Y vertically.
        else {
            if (cube_direction == AxisDirection::xPos) {             // +X shortened
                uvs.second = midpointUV(original.first, original.second);
                uvs.third  = midpointUV(original.fourth, original.third);
            } else if (cube_direction == AxisDirection::xNeg) {      // -X shortened
                uvs.first  = midpointUV(original.first, original.second);
                uvs.fourth = midpointUV(original.fourth, original.third);
            } else if (cube_direction == AxisDirection::yPos) {      // +Y shortened
                uvs.fourth = midpointUV(original.first, original.fourth);
                uvs.third  = midpointUV(original.second, original.third);
            } else if (cube_direction == AxisDirection::yNeg) {      // -Y shortened
                uvs.first  = midpointUV(original.first, original.fourth);
                uvs.second = midpointUV(original.second, original.third);
            }
        }

        return uvs;
    }

    void setOverlayPrimitives(const CubeParameters& r_cube_parameters, CubeState& r_cube_state, AxisDirection& world_face, AxisDirection& cube_face, Vertex& bottom_left, Vertex& bottom_right, Vertex& top_right, Vertex& top_left) {

        // Grass
        if (r_cube_parameters.overlay == Overlay::GrassSide && world_face != cube_face) {
            FaceUVs faceuvs = {{1, 14}, {1, 15}, {0, 15}, {0, 14}};
            if (getOppositeAxisDirection(world_face) == cube_face) {
                faceuvs = {{1, 14}, {1, 14}, {1, 14}, {1, 14}}; // very very very ad hoc way to ensure this face doens't get an overlay OR a tint
            }
            FaceUVs grass_uvs = resolveUVs(r_cube_parameters, r_cube_state, cube_face, faceuvs);

            setVertex_OverlayUVsIndices(bottom_left, grass_uvs.first.u, grass_uvs.first.v);
            setVertex_OverlayUVsIndices(bottom_right, grass_uvs.second.u, grass_uvs.second.v);
            setVertex_OverlayUVsIndices(top_right, grass_uvs.third.u, grass_uvs.third.v);
            setVertex_OverlayUVsIndices(top_left, grass_uvs.fourth.u, grass_uvs.fourth.v);
        }

        // Log
        if (r_cube_parameters.overlay == Overlay::LogTop) {
            FaceUVs faceuvs = {{2, 14}, {2, 15}, {1, 15}, {1, 14}};
            if (world_face != cube_face && getOppositeAxisDirection(world_face) != cube_face) {
                faceuvs = {{1, 14}, {1, 14}, {1, 14}, {1, 14}};
            }
            FaceUVs log_uvs = resolveUVs(r_cube_parameters, r_cube_state, cube_face, faceuvs);
            
            setVertex_OverlayUVsIndices(bottom_left, log_uvs.first.u, log_uvs.first.v);
            setVertex_OverlayUVsIndices(bottom_right, log_uvs.second.u, log_uvs.second.v);
            setVertex_OverlayUVsIndices(top_right, log_uvs.third.u, log_uvs.third.v);
            setVertex_OverlayUVsIndices(top_left, log_uvs.fourth.u, log_uvs.fourth.v);
        }

        // Spotlight
        if (r_cube_parameters.overlay == Overlay::SpotlightBulb) {
            FaceUVs faceuvs = {{4, 14}, {4, 15}, {3, 15}, {3, 14}};
            if (cube_face != getDirection(r_cube_state)) {
                faceuvs = {{1, 14}, {1, 14}, {1, 14}, {1, 14}};
            }
            FaceUVs log_uvs = resolveUVs(r_cube_parameters, r_cube_state, cube_face, faceuvs);
            
            setVertex_OverlayUVsIndices(bottom_left, log_uvs.first.u, log_uvs.first.v);
            setVertex_OverlayUVsIndices(bottom_right, log_uvs.second.u, log_uvs.second.v);
            setVertex_OverlayUVsIndices(top_right, log_uvs.third.u, log_uvs.third.v);
            setVertex_OverlayUVsIndices(top_left, log_uvs.fourth.u, log_uvs.fourth.v);
        }
    }

    void setItemPrimitives(const CubeParameters& r_cube_parameters, CubeState& r_cube_state, AxisDirection& world_face, AxisDirection& cube_face, Vertex& bottom_left, Vertex& bottom_right, Vertex& top_right, Vertex& top_left) {

        // items on top of blocks only
        if (world_face == cube_face) { 

            // Shell
            if (getItem(r_cube_state) == 2) {
                FaceUVs faceuvs = {{2, 14}, {2, 15}, {1, 15}, {1, 14}};
                FaceUVs shell_uvs = resolveUVs(r_cube_parameters, r_cube_state, cube_face, faceuvs);

                setVertex_ItemUVsIndices(bottom_left, shell_uvs.first.u, shell_uvs.first.v);
                setVertex_ItemUVsIndices(bottom_right, shell_uvs.second.u, shell_uvs.second.v);
                setVertex_ItemUVsIndices(top_right, shell_uvs.third.u, shell_uvs.third.v);
                setVertex_ItemUVsIndices(top_left, shell_uvs.fourth.u, shell_uvs.fourth.v);
            }

            // Rock
            if (getItem(r_cube_state) == 1) {
                FaceUVs faceuvs = {{1, 14}, {1, 15}, {0, 15}, {0, 14}};
                FaceUVs shell_uvs = resolveUVs(r_cube_parameters, r_cube_state, cube_face, faceuvs);

                setVertex_ItemUVsIndices(bottom_left, shell_uvs.first.u, shell_uvs.first.v);
                setVertex_ItemUVsIndices(bottom_right, shell_uvs.second.u, shell_uvs.second.v);
                setVertex_ItemUVsIndices(top_right, shell_uvs.third.u, shell_uvs.third.v);
                setVertex_ItemUVsIndices(top_left, shell_uvs.fourth.u, shell_uvs.fourth.v);
            }
        }
    }

}

Primitive cubeFacePrimitives(Vector3I& cube_position, AxisDirection cube_face, const CubeParameters& r_cube_parameters, CubeState& r_cube_state, AxisDirection world_face) {
    Primitive cube_face_primitives;

    AxisDirection cube_direction = getDirection(r_cube_state);

    // (u,v)
    CubeTexture cube_texture = getCubeFaceTexture(r_cube_parameters, r_cube_state, cube_face, false);
    // -
    AtlasPositionUV cube_texture_uv = getAtlasTextureUVs(cube_texture);
    float u0 = cube_texture_uv.u * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float v0 = 1.0f - cube_texture_uv.v * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float u1 = (cube_texture_uv.u + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float v1 = 1.0f - (cube_texture_uv.v + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    // -
    FaceUVs initial_uvs = {{u1, v1}, {u1, v0}, {u0, v0}, {u0, v1}};
    FaceUVs resolved_uvs = resolveUVs(r_cube_parameters, r_cube_state, cube_face, initial_uvs);

    // (x,y,z)
    float x = cube_position.x;
    float y = cube_position.y;
    float z = cube_position.z;
    // -
    float xPos_offset = 0.5f;
    float xNeg_offset = 0.5f;
    float yPos_offset = 0.5f;
    float yNeg_offset = 0.5f;
    float zPos_offset = 0.5f;
    float zNeg_offset = 0.5f; 
    // -
    if (r_cube_parameters.is_half) {
        resolved_uvs = cropHalfCubeUVs(resolved_uvs, cube_face, cube_direction);
        switch (cube_direction) {
        case AxisDirection::xPos: xPos_offset = 0.0f; break;
        case AxisDirection::xNeg: xNeg_offset = 0.0f; break;
        case AxisDirection::yPos: yPos_offset = 0.0f; break;
        case AxisDirection::yNeg: yNeg_offset = 0.0f; break;
        case AxisDirection::zPos: zPos_offset = 0.0f; break;
        case AxisDirection::zNeg: zNeg_offset = 0.0f; break;
        default: break;
        }
    }
    // -
    float xPos = xPos_offset + x;
    float xNeg = x - xNeg_offset;
    float yPos = yPos_offset + y;
    float yNeg = y - yNeg_offset;
    float zPos = zPos_offset + z;
    float zNeg = z - zNeg_offset;

    // Vertices (x,y,z) (u,v) 
    Vertex bottom_left;
    Vertex bottom_right;
    Vertex top_right;
    Vertex top_left;
    // -
    // order of quad inputs matters for face culling. correct order determined experimentally...
    // this block of code is a mess. it could probably be cleaned up to half its size.
    // for now, only make slopes facing xpos direction
    switch (cube_face) {
    case AxisDirection::xPos:
        bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
        bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
        top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
        top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
        // Item & Overlay (u,v)
        if (r_cube_parameters.overlay != Overlay::NONE) setOverlayPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        setItemPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        // -
        return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
    case AxisDirection::xNeg:
        bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
        bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
        top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
        top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
        // Item & Overlay (u,v)
        if (r_cube_parameters.overlay != Overlay::NONE) setOverlayPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        setItemPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        // -
        return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
    case AxisDirection::yPos:
        bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v}; //  - yPos_offset_uv * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION)
        bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
        top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
        top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
        // Item & Overlay (u,v)
        if (r_cube_parameters.overlay != Overlay::NONE) setOverlayPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        setItemPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        // -
        return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
    case AxisDirection::yNeg:
        bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
        bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
        top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
        top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
        // Item & Overlay (u,v)
        if (r_cube_parameters.overlay != Overlay::NONE) setOverlayPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        setItemPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        // -
        return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
    case AxisDirection::zPos:
        bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
        bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
        top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
        top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
        // Item & Overlay (u,v)
        if (r_cube_parameters.overlay != Overlay::NONE) setOverlayPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        setItemPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        // -
        return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
    default:  // zNeg
        bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
        bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
        top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
        top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
        // Item & Overlay (u,v)
        if (r_cube_parameters.overlay != Overlay::NONE) setOverlayPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        setItemPrimitives(r_cube_parameters, r_cube_state, world_face, cube_face, bottom_left, bottom_right, top_right, top_left);
        // -
        return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
    }
}

Primitive slopeFacePrimitives(Vector3I& cube_position, AxisDirection cube_face, const CubeParameters& r_cube_parameters, CubeState& r_cube_state) {
    Primitive slope_face_primitives;

    // note, there cannot be a yPos or yNeg cube direction defined for sloped blocks!
    SlopeOrientation slope_orientation = getSlopeOrientation(r_cube_state);
    // (u,v)
    CubeTexture cube_texture = getCubeFaceTexture(r_cube_parameters, r_cube_state, cube_face, true);
    // -
    AtlasPositionUV cube_texture_uv = getAtlasTextureUVs(cube_texture);
    float u0 = cube_texture_uv.u * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float v0 = 1.0f - cube_texture_uv.v * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float u1 = (cube_texture_uv.u + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    float v1 = 1.0f - (cube_texture_uv.v + 1) * float(TEXTURE_RESOLUTION) / float(ATLAS_RESOLUTION);
    // -
    FaceUVs initial_uvs = {{u1, v1}, {u1, v0}, {u0, v0}, {u0, v1}};
    FaceUVs resolved_uvs = resolveUVs(r_cube_parameters, r_cube_state, cube_face, initial_uvs);

    // (x,y,z)
    float x = cube_position.x;
    float y = cube_position.y;
    float z = cube_position.z;
    // -
    float xPos = 0.5f + x;
    float xNeg = x - 0.5f;
    float yPos = 0.5f + y;
    float yNeg = y - 0.5f;
    float zPos = 0.5f + z;
    float zNeg = z - 0.5f;

    Vertex bottom_left;
    Vertex bottom_right;
    Vertex top_right;
    Vertex top_left;

    switch (slope_orientation) {

    // CASE 1:
    case SlopeOrientation::yNeg_xNeg:
        switch (cube_face) {
        case AxisDirection::xPos: 
            return Primitive{};
        case AxisDirection::xNeg:  // unchanged back
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yPos: // top sloped part
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::yNeg: // unchanged bottom
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos:
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, top_left, bottom_left);
        default:  // zNeg
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, top_left, bottom_right);
        }
    
    // CASE 2:
    case SlopeOrientation::yNeg_xPos:
        switch (cube_face) {
        case AxisDirection::xPos: 
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
        return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::xNeg:
            return Primitive{};
        case AxisDirection::yPos: // top sloped part
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yNeg: // unchanged bottom
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos:
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, top_right, bottom_left);
        default:  // zNeg
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, top_right, bottom_right);
        }
    
    // CASE 3:
    case SlopeOrientation::yNeg_zNeg:
        switch (cube_face) {
        case AxisDirection::xPos: 
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, top_left, bottom_right);
        case AxisDirection::xNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, top_left, bottom_left);
        case AxisDirection::yPos: // top sloped part
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yNeg: // unchanged bottom
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos:
            return Primitive{};
        default:  // zNeg
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        }
    
    // CASE 4:
    case SlopeOrientation::yPos_xPos:
        switch (cube_face) {
        case AxisDirection::xPos: // unchanged back
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::xNeg:
            return Primitive{};
        case AxisDirection::yPos: // unchanged top
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::yNeg: // sloped part
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos:
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, top_right, top_left);
        default:  // zNeg
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_left, top_right, bottom_right);
        }
    
    // CASE 5:
    case SlopeOrientation::yPos_xNeg:
        switch (cube_face) {
        case AxisDirection::xPos:
            return Primitive{};
        case AxisDirection::xNeg: // unchanged back
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yPos: // unchanged top
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::yNeg: // sloped part
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos:
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_right, top_left, bottom_left);
        default:  // zNeg
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, top_left, top_right);
        }
    
    // CASE 6:
    case SlopeOrientation::yPos_zPos:
        switch (cube_face) {
        case AxisDirection::xPos:
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_left, top_right, bottom_right);
        case AxisDirection::xNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, top_right, top_left);
        case AxisDirection::yPos: // unchanged top
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::yNeg: // sloped part
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos: // unchanged back
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        default:  // zNeg
            return Primitive{};
        }
    
    // CASE 7:
    case SlopeOrientation::yPos_zNeg:
        switch (cube_face) {
        case AxisDirection::xPos:
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, top_left, top_right);
        case AxisDirection::xNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_right, top_left, bottom_left);
        case AxisDirection::yPos: // unchanged top
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::yNeg: // sloped part
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos:
            return Primitive{};
        default:  // zNeg // unchanged back
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        }
    
    // CASE 8:
    case SlopeOrientation::xPos_zPos:
        switch (cube_face) {
        case AxisDirection::xPos: // unchanged back
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::xNeg: // sloped part
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yPos:
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_left, top_right, bottom_right);
        case AxisDirection::yNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, top_right, top_left);
        case AxisDirection::zPos: // unchanged back
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        default:  // zNeg
            return Primitive{};
        }
    
    // CASE 9:
    case SlopeOrientation::xPos_zNeg:
        switch (cube_face) {
        case AxisDirection::xPos: // unchanged back
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::xNeg: // sloped part
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yPos:
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_right, bottom_right, bottom_left);
        case AxisDirection::yNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, bottom_right, top_right);
        case AxisDirection::zPos:
            return Primitive{};
        default:  // zNeg // unchanged back
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        }
    
    // CASE 10:
    case SlopeOrientation::xNeg_zPos:
        switch (cube_face) {
        case AxisDirection::xPos: // sloped part
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::xNeg: // unchanged back
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yPos:
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, top_left, top_right);
        case AxisDirection::yNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_right, top_left, bottom_left);
        case AxisDirection::zPos: // unchanged back
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        default:  // zNeg
            return Primitive{};
        }
    
    // CASE 11:
    case SlopeOrientation::xNeg_zNeg:
        switch (cube_face) {
        case AxisDirection::xPos: // sloped part
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        case AxisDirection::xNeg: // unchanged back
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yPos:
            bottom_left  = {xNeg, yPos, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yPos, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, bottom_left, top_left);
        case AxisDirection::yNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(top_left, bottom_left, bottom_right);
        case AxisDirection::zPos:
            return Primitive{};
        default:  // zNeg // unchanged back
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zNeg, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, top_left, top_right, bottom_right);
        }
    

    //case SlopeOrientation::Up_zPos:
    default:
        switch (cube_face) {
        case AxisDirection::xPos: 
            bottom_left  = {xPos, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_left, top_right, bottom_right);
        case AxisDirection::xNeg:
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yNeg, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xNeg, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return trianglePrimitive(bottom_right, top_right, bottom_left);
        case AxisDirection::yPos: // top sloped part
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xNeg, yPos, zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xPos, yNeg, zNeg, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::yNeg: // unchanged bottom
            bottom_left  = {xNeg, yNeg, zNeg, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg, zNeg, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yNeg, zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yNeg, zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        case AxisDirection::zPos:
            bottom_left  = {xNeg, yNeg,  zPos, resolved_uvs.first.u, resolved_uvs.first.v};
            bottom_right = {xPos, yNeg,  zPos, resolved_uvs.second.u, resolved_uvs.second.v};
            top_right    = {xPos, yPos,  zPos, resolved_uvs.third.u, resolved_uvs.third.v};
            top_left     = {xNeg, yPos,  zPos, resolved_uvs.fourth.u, resolved_uvs.fourth.v};
            return quadrilateralPrimitive(bottom_left, bottom_right, top_right, top_left);
        default:  // zNeg
            return Primitive{};
        }
    }
}
