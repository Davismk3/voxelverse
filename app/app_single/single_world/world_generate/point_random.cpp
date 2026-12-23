#include "point_random.hpp"

RandomFields getRandomFields(Point point, World& r_world) {
    RandomFields random_fields;

    random_fields.noise_1 = (brownianNoise(point.x, point.y, point.z, r_world.world_parameters.seed, r_world.world_parameters.random_parameters.octaves_1, 0.5f, 2.0f, r_world.world_parameters.random_parameters.scale_1) + 1.0f) / 2.0f;
    random_fields.noise_2 = (brownianNoise(point.x, point.y, point.z, r_world.world_parameters.seed + 1, r_world.world_parameters.random_parameters.octaves_2, 0.5f, 2.0f, r_world.world_parameters.random_parameters.scale_2) + 1.0f) / 2.0f;
    random_fields.noise_3 = (brownianNoise(point.x, point.y, point.z, r_world.world_parameters.seed + 2, r_world.world_parameters.random_parameters.octaves_3, 0.5f, 2.0f, r_world.world_parameters.random_parameters.scale_3) + 1.0f) / 2.0f;

    random_fields.point_hash = (hash11(point.x, point.y, point.z, r_world.world_parameters.seed) + 1.0f) / 2.0f;

    return random_fields;
}
