#pragma once

#include "../../../engine/engine_utility/vector.hpp"

// Move this to engine_v2/?

// Translated From https://github.com/ManiaDevelopment/Minecraft-Classic-Forever/blob/master/src/main/java/com/mojang/minecraft/phys/AABB.java
struct AABB {
    Vector3D p0;
    Vector3D p1;
    double eps = 1e-6;  // Line significantly edited by Claude Code. (Entry 7) (1e-8 was smaller than float rounding of the sweep result)

    AABB(Vector3D p0_, Vector3D p1_) {
        p0 = p0_;
        p1 = p1_;
    }

    void expand(double dx, double dy, double dz);  // Expands the AABB along a given dx,dy,dz direction. Expansion is directional, so a separate shrink() is needed for shrinking.  // Line slightly edited by Claude Code. (Entry 7)
    void shrink(double dx, double dy, double dz);  // Shrinks the AABB along a given dx,dy,dz direction. Shrinking is directional, so a separate expand() is needed for expanding.  // Line slightly edited by Claude Code. (Entry 7)
    void grow(double dx, double dy, double dz);  // Grows/Shrinks the AABB by dx,dy,dz amount. Sign determines growth or shrink.    // Line slightly edited by Claude Code. (Entry 7)
    void move(double dx, double dy, double dz);  // Moves the AABB along a given dx,dy,dz direction.  // Line significantly edited by Claude Code. (Entry 7)

    double clipXCollide(AABB other_aabb, double dx);  // Returns the largest valid dx this AABB can make before colliding with another AABB.  // Line significantly edited by Claude Code. (Entry 7)
    double clipYCollide(AABB other_aabb, double dx);  // Returns the largest valid dy this AABB can make before colliding with another AABB.  // Line significantly edited by Claude Code. (Entry 7)
    double clipZCollide(AABB other_aabb, double dx);  // Returns the largest valid dz this AABB can make before colliding with another AABB.  // Line significantly edited by Claude Code. (Entry 7)

    bool intersects(AABB other_aabb);  // Does this AABB intersect with another AABB?
    bool contains(Vector3D point);  // Does this AABB contain a point?

    float size();  // Returns the size of this AABB.

};
