#include "gfx/geometry.hpp"

#include <algorithm>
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

Vertex project_vertex(const Vertex3D& v, const Mat4& mvp, int width, int height) {
    Vec3 p = v.position;

    // Object space -> Clip space
    Vec4 clip = mvp * Vec4{p.x, p.y, p.z, 1.0f};

    if (clip.w <= 0.0f || clip.z < 0.0f)
        throw std::invalid_argument("Vertex outside near plane");

    // Clip space -> NDC
    Vec3 ndc = perspective_divide(clip);

    // NDC -> Screen space
    return Vertex{
        Vec2{
            (ndc.x + 1.0f) * 0.5f * width,
            (1.0f - ndc.y) * 0.5f * height,
        },
        v.color,
        ndc.z,
    };
}

Triangle project_triangle(const Triangle3D& t, const Mat4& mvp, int width, int height) {
    Triangle result{
        project_vertex(t.a, mvp, width, height),
        project_vertex(t.b, mvp, width, height),
        project_vertex(t.c, mvp, width, height),
    };

    result.bbox = compute_bbox(result);

    return result;
}

bool is_back_face(const Triangle& t) {
    Vec2 a = t.a.position;
    Vec2 b = t.b.position;
    Vec2 c = t.c.position;

    float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);

    return area <= 0.0f;
}

}  // namespace gfx
