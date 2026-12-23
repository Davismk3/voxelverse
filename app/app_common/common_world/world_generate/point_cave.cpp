#include "point_cave.hpp"

float generateCaveOld(Vector3I point, World& r_world) {
    float value = (brownianNoise(point.x, point.y, point.z, r_world.world_parameters.seed, 2, 0.01f, 2.0f, 0.05) + 1.0f) / 2.0f;
    return value * value;
}

bool generateCave(Vector3I point, World& r_world) {
    const int seed = r_world.world_parameters.seed;
    const float x = point.x;
    const float y = point.y * 1.6f;   // vertical squash → flatter tunnels
    const float z = point.z;

    // --- Spaghetti: intersection of two "near zero" sheets = tube ---
    float a = brownianNoise(x, y, z, seed + 101, 2, 0.5f, 2.0f, 0.012f);
    float b = brownianNoise(x, y, z, seed + 202, 2, 0.5f, 2.0f, 0.012f);
    const float tunnel_radius = 0.03f;          // bigger = fatter tunnels
    bool spaghetti = (a * a + b * b) < tunnel_radius * tunnel_radius;

    // --- Cheese: big caverns where a low-freq field is high ---
    float c = brownianNoise(x, y * 1.3f, z, seed + 303, 3, 0.5f, 2.0f, 0.006f);
    bool cheese = c > 0.6f;                      // lower = more/larger caverns

    return spaghetti || cheese;
}
