#include "utility_primitive.hpp"

void setPrimitive_ArtificialLight(Primitive& r_primitive, std::uint8_t red, std::uint8_t green, std::uint8_t blue) {
    constexpr std::uint32_t mask = 0x00000FFFu;  // 0 -> 0000, F -> 1111, hence 32
    
    const std::uint32_t packed = 
    ((static_cast<std::uint32_t>(red) & 0xFu) << 0) |  // the first four bits belong to r
    ((static_cast<std::uint32_t>(green) & 0xFu) << 4) |  // the next four bits belong to g
    ((static_cast<std::uint32_t>(blue) & 0xFu) << 8);  // the "|" ORs are logically the same as adding together
    
    for (std::size_t i = 0; i < r_primitive.vertices.size(); ++i) {
        std::uint32_t cleared_artificial = r_primitive.vertices[i].data1 & ~mask;  // the mask is 0 where the artificial is, 1 elsewhere, so the artificial is cleared
        r_primitive.vertices[i].data1 = cleared_artificial | packed;  // add the packed to the cleared artificial spot, now we have full artificial_and_tint
    }
}

void setPrimitive_NaturalLight_One(Primitive& r_primitive, std::uint8_t level, AxisDirection axis_direction) {
    std::uint32_t mask;
    std::uint32_t packed;

    // Packing Helper
    auto packingHelper1 = [](std::uint32_t packed, std::vector<Vertex>& r_vertices, std::uint32_t& mask) {
        for (std::size_t i = 0; i < r_vertices.size(); ++i) {
            r_vertices[i].data1 = (r_vertices[i].data1 & ~mask) | packed;
        }
    };
    auto packingHelper2 = [](std::uint32_t packed, std::vector<Vertex>& r_vertices, std::uint32_t& mask) {
        for (std::size_t i = 0; i < r_vertices.size(); ++i) {
            r_vertices[i].data2 = (r_vertices[i].data2 & ~mask) | packed;
        }
    };

    switch (axis_direction) {
    case AxisDirection::xPos:
        mask = 0x0000F000u;  // location of xPos bits
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 12);  // cast to int32, keep only the first four bits, shift to right spot
        packingHelper1(packed, r_primitive.vertices, mask);
        break;
    case AxisDirection::xNeg:
        mask = 0x000F0000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 16);
        packingHelper1(packed, r_primitive.vertices, mask);
        break;
    case AxisDirection::yPos:
        mask = 0x00F00000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 20);
        packingHelper1(packed, r_primitive.vertices, mask);
        break;
    case AxisDirection::yNeg:
        mask = 0x0F000000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 24);
        packingHelper1(packed, r_primitive.vertices, mask);
        break;
    case AxisDirection::zPos:
        mask = 0xF0000000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 28);
        packingHelper1(packed, r_primitive.vertices, mask);
        break;
    case AxisDirection::zNeg:
        mask = 0x0000000Fu;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 0);
        packingHelper2(packed, r_primitive.vertices, mask);
        break;
    default: break;
    }
}

void setPrimitive_NaturalLight_All(Primitive& r_primitive, std::uint8_t l_xPos, std::uint8_t l_xNeg, std::uint8_t l_yPos, std::uint8_t l_yNeg, std::uint8_t l_zPos, std::uint8_t l_zNeg) {
    std::uint32_t mask1 = 0xFFFFF000u;
    std::uint32_t mask2 = 0x0000000Fu;

    std::uint32_t packed1 = 
    ((static_cast<std::uint32_t>(l_xPos) & 0xFu) << 12) |
    ((static_cast<std::uint32_t>(l_xNeg) & 0xFu) << 16) |
    ((static_cast<std::uint32_t>(l_yPos) & 0xFu) << 20) |
    ((static_cast<std::uint32_t>(l_yNeg) & 0xFu) << 24) |
    ((static_cast<std::uint32_t>(l_zPos) & 0xFu) << 28);
    std::uint32_t packed2 = 
    ((static_cast<std::uint32_t>(l_zNeg) & 0xFu) << 0);

    for (std::size_t i = 0; i < r_primitive.vertices.size(); ++i) {
        r_primitive.vertices[i].data1 = (r_primitive.vertices[i].data1 & ~mask1) | packed1;
        r_primitive.vertices[i].data2 = (r_primitive.vertices[i].data2 & ~mask2) | packed2;
    }
}

void setPrimitive_VoxelverseTint(Primitive& r_primitive, TintName tint_name) {
    constexpr std::uint32_t mask = 0x00000FF0u;

    const std::uint32_t packed = 
    ((static_cast<std::uint32_t>(tint_name) & 0xFFu) << 4);
    
    for (std::size_t i = 0; i < r_primitive.vertices.size(); ++i) {
        r_primitive.vertices[i].data2 = (r_primitive.vertices[i].data2 & ~mask) | packed;
    }
}

void setPrimitive_NaturalLight_AffectedBy(Primitive& r_primitive, bool is_affected_by_natural_light) {
    constexpr std::uint32_t mask = 0x0000F000u;

    for (std::size_t i = 0; i < r_primitive.vertices.size(); ++i) {
        std::uint32_t dual       = (r_primitive.vertices[i].data2 >> 12) & 0xFu;
        std::uint32_t world_face = dual % 7;                       // keep existing face
        std::uint32_t affected   = is_affected_by_natural_light ? 1u : 0u;

        const std::uint32_t packed = ((world_face + 7u * affected) & 0xFu) << 12;
        r_primitive.vertices[i].data2 = (r_primitive.vertices[i].data2 & ~mask) | packed;
    }
}

void setPrimitive_WorldFace(Primitive& r_primitive, AxisDirection world_face) {
    constexpr std::uint32_t mask = 0x0000F000u;

    for (std::size_t i = 0; i < r_primitive.vertices.size(); ++i) {
        std::uint32_t dual     = (r_primitive.vertices[i].data2 >> 12) & 0xFu;
        std::uint32_t affected = dual / 7;                         // keep existing flag
        std::uint32_t face     = static_cast<std::uint32_t>(world_face);

        const std::uint32_t packed = ((face + 7u * affected) & 0xFu) << 12;
        r_primitive.vertices[i].data2 = (r_primitive.vertices[i].data2 & ~mask) | packed;
    }
}

void setVertex_OverlayUVsIndices(Vertex& r_vertex, int u_index, int v_index) {
    constexpr std::uint32_t mask = 0x00FF0000u;

    const std::uint32_t packed = 
    ((static_cast<std::uint32_t>(u_index) & 0xFu) << 16) |
    ((static_cast<std::uint32_t>(v_index) & 0xFu) << 20);

    r_vertex.data2 = (r_vertex.data2 & ~mask) | packed;  
}

void setVertex_ItemUVsIndices(Vertex& r_vertex, int u_index, int v_index) {
    constexpr std::uint32_t mask = 0xFF000000u;

    const std::uint32_t packed = 
    ((static_cast<std::uint32_t>(u_index) & 0xFu) << 24) |
    ((static_cast<std::uint32_t>(v_index) & 0xFu) << 28);

    r_vertex.data2 = (r_vertex.data2 & ~mask) | packed;
}
void setVertex_NaturalLight_All(Vertex& r_vertex, std::uint8_t l_xPos, std::uint8_t l_xNeg, std::uint8_t l_yPos, std::uint8_t l_yNeg, std::uint8_t l_zPos, std::uint8_t l_zNeg) {
    std::uint32_t mask1 = 0xFFFFF000u;
    std::uint32_t mask2 = 0x0000000Fu;

    std::uint32_t packed1 = 
    ((static_cast<std::uint32_t>(l_xPos) & 0xFu) << 12) |
    ((static_cast<std::uint32_t>(l_xNeg) & 0xFu) << 16) |
    ((static_cast<std::uint32_t>(l_yPos) & 0xFu) << 20) |
    ((static_cast<std::uint32_t>(l_yNeg) & 0xFu) << 24) |
    ((static_cast<std::uint32_t>(l_zPos) & 0xFu) << 28);
    std::uint32_t packed2 = 
    ((static_cast<std::uint32_t>(l_zNeg) & 0xFu) << 0);

    r_vertex.data1 = (r_vertex.data1 & ~mask1) | packed1;
    r_vertex.data2 = (r_vertex.data2 & ~mask2) | packed2;
}

void setVertex_NaturalLight_One(Vertex& r_vertex, std::uint8_t level, AxisDirection axis_direction) {
    std::uint32_t mask;
    std::uint32_t packed;

    // Packing Helper
    auto packingHelper1 = [](std::uint32_t packed, Vertex& r_vertex, std::uint32_t& mask) {
        r_vertex.data1 = (r_vertex.data1 & ~mask) | packed;
    };
    auto packingHelper2 = [](std::uint32_t packed, Vertex& r_vertex, std::uint32_t& mask) {
        r_vertex.data2 = (r_vertex.data2 & ~mask) | packed;
    };

    switch (axis_direction) {
    case AxisDirection::xPos:
        mask = 0x0000F000u;  // location of xPos bits
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 12);  // cast to int32, keep only the first four bits, shift to right spot
        packingHelper1(packed, r_vertex, mask);
        break;
    case AxisDirection::xNeg:
        mask = 0x000F0000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 16);
        packingHelper1(packed, r_vertex, mask);
        break;
    case AxisDirection::yPos:
        mask = 0x00F00000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 20);
        packingHelper1(packed, r_vertex, mask);
        break;
    case AxisDirection::yNeg:
        mask = 0x0F000000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 24);
        packingHelper1(packed, r_vertex, mask);
        break;
    case AxisDirection::zPos:
        mask = 0xF0000000u;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 28);
        packingHelper1(packed, r_vertex, mask);
        break;
    case AxisDirection::zNeg:
        mask = 0x0000000Fu;
        packed = ((static_cast<std::uint32_t>(level) & 0xFu) << 0);
        packingHelper2(packed, r_vertex, mask);
        break;
    default: break;
    }
}
