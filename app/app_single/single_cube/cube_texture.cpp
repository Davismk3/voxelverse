#include "cube_texture.hpp"

AtlasPositionUV getAtlasTextureUVs(const CubeTexture& cube_texture) {
    //std::cout << "issue is here, 13 texture \n";
    int texture_index = CubeTexture_To_TextureIndex.at(cube_texture);
    constexpr int tiles_per_row = ATLAS_RESOLUTION / TEXTURE_RESOLUTION;  // 16
    return {texture_index % tiles_per_row, texture_index / tiles_per_row};
}
