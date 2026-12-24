#include "gfx/geometry.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace gfx {

BoundingBox compute_bbox(const Triangle& t) {
    Vec2 a = t.a.position;
    Vec2 b = t.b.position;
    Vec2 c = t.c.position;

    return {
        std::min({a.x, b.x, c.x}),
        std::min({a.y, b.y, c.y}),
        std::max({a.x, b.x, c.x}),
        std::max({a.y, b.y, c.y}),
    };
}

void compute_bboxes(Triangle* triangles, int n) {
    for (int i = 0; i < n; ++i) {
        triangles[i].bbox = compute_bbox(triangles[i]);
    }
}

Vertex project_vertex(const Vertex3D& v, int width, int height, float fov_y) {
    constexpr float near = 0.1f;

    Vec3 p = v.position;

    if (p.z <= near)
        throw std::invalid_argument("Vertex outside near plane");

    float focal = height / (2.0f * std::tan(fov_y * 0.5f));

    return Vertex{
        Vec2{width * 0.5f + focal * p.x / p.z, height * 0.5f - focal * p.y / p.z},
        v.color,
        1.0f - near / p.z,
    };
}

Triangle project_triangle(const Triangle3D& t, int width, int height, float fov_y) {
    Triangle result{
        project_vertex(t.a, width, height, fov_y),
        project_vertex(t.b, width, height, fov_y),
        project_vertex(t.c, width, height, fov_y),
    };

    result.bbox = compute_bbox(result);

    return result;
}

}  // namespace gfx
