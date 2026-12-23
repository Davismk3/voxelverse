#include "utility_aabb.hpp"

void AABB::expand(double dx, double dy, double dz) {  // Line slightly edited by Claude Code. (Entry 7)
    if (dx < 0.0F) p0.x += dx;
    else if (dx > 0.0F)  p1.x += dx;

    if(dy < 0.0F) p0.y += dy;
    else if (dy > 0.0F) p1.y += dy;

    if (dz < 0.0F) p0.z += dz;
    else if (dz > 0.0F) p1.z += dz;
}

void AABB::shrink(double dx, double dy, double dz) {  // Line slightly edited by Claude Code. (Entry 7)
    if (dx < 0.0F) p0.x -= dx;
    else if (dx > 0.0F)  p1.x -= dx;

    if(dy < 0.0F) p0.y -= dy;
    else if (dy > 0.0F) p1.y -= dy;

    if (dz < 0.0F) p0.z -= dz;
    else if (dz > 0.0F) p1.z -= dz;
}

void AABB::grow(double dx, double dy, double dz) {  // Line slightly edited by Claude Code. (Entry 7)
    p0.x -= dx;
    p0.y -= dy;
    p0.z -= dz;

    p1.x += dx;
    p1.y += dy;
    p1.z += dz;

}

void AABB::move(double dx, double dy, double dz) {  // Line significantly edited by Claude Code. (Entry 7)
    p0.x += dx;
    p0.y += dy;
    p0.z += dz;

    p1.x += dx;
    p1.y += dy;
    p1.z += dz;

}

double AABB::clipXCollide(AABB other_aabb, double dx) {  // Line significantly edited by Claude Code. (Entry 7)

    // Y,Z Overlap
    if (other_aabb.p1.y > p0.y && other_aabb.p0.y < p1.y) {
        if (other_aabb.p1.z > p0.z && other_aabb.p0.z < p1.z) {
            double gap;  // Line significantly edited by Claude Code. (Entry 7)

            // Moving +X, Not Overlapping, Gap < dx
            if (dx > 0.0f && other_aabb.p1.x <= p0.x && (gap = p0.x - other_aabb.p1.x - eps) < dx) {
                dx = gap;
            }

            // Moving -X, Not Overlapping, Gap > dx
            if (dx < 0.0f && other_aabb.p0.x >= p1.x && (gap = p1.x - other_aabb.p0.x + eps) > dx) {
                dx = gap;
            }
        }
    }
    return dx;
}

double AABB::clipYCollide(AABB other_aabb, double dy) {  // Line significantly edited by Claude Code. (Entry 7)

    // X,Z Overlap
    if (other_aabb.p1.x > p0.x && other_aabb.p0.x < p1.x) {
        if (other_aabb.p1.z > p0.z && other_aabb.p0.z < p1.z) {
            double gap;  // Line significantly edited by Claude Code. (Entry 7)

            // Moving +Y, Not Overlapping, Gap < dy
            if (dy > 0.0f && other_aabb.p1.y <= p0.y && (gap = p0.y - other_aabb.p1.y - eps) < dy) {
                dy = gap;
            }

            // Moving -Y, Not Overlapping, Gap > dy
            if (dy < 0.0f && other_aabb.p0.y >= p1.y && (gap = p1.y - other_aabb.p0.y + eps) > dy) {
                dy = gap;
            }
        }
    }
    return dy;
}

double AABB::clipZCollide(AABB other_aabb, double dz) {  // Line significantly edited by Claude Code. (Entry 7)

    // X,Y Overlap
    if (other_aabb.p1.x > p0.x && other_aabb.p0.x < p1.x) {
        if (other_aabb.p1.y > p0.y && other_aabb.p0.y < p1.y) {
            double gap;  // Line significantly edited by Claude Code. (Entry 7)

            // Moving +Z, Not Overlapping, Gap < dz
            if (dz > 0.0f && other_aabb.p1.z <= p0.z && (gap = p0.z - other_aabb.p1.z - eps) < dz) {
                dz = gap;
            }

            // Moving -Z, Not Overlapping, Gap > dz
            if (dz < 0.0f && other_aabb.p0.z >= p1.z && (gap = p1.z - other_aabb.p0.z + eps) > dz) {
                dz = gap;
            }
        }
    }
    return dz;
}

bool AABB::intersects(AABB other_aabb) {
    return (
        other_aabb.p1.x > p0.x && other_aabb.p0.x < p1.x &&
        other_aabb.p1.y > p0.y && other_aabb.p0.y < p1.y &&
        other_aabb.p1.z > p0.z && other_aabb.p0.z < p1.z
    );
}

bool AABB::contains(Vector3D point) {
    // must be > all p0, but < all p1
    return (
        point.x > p0.x && point.y > p0.y && point.z > p0.z &&
        point.x < p1.x && point.y < p1.y && point.z < p1.z
    );
}

float AABB::size() {
    return (p1.x - p0.x + p1.y - p0.y + p1.z - p0.z) / 3.0f;
}

