#include "gfx/geometry.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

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

ClipVertex transform_vertex(const Vertex3D& v, const Mat4& mvp) {
    Vec3 p = v.position;

    return ClipVertex{
        mvp * Vec4{p.x, p.y, p.z, 1.0f},
        v.color,
    };
}

ClipVertex intersect_near(const ClipVertex& a, const ClipVertex& b) {
    float t = a.position.z / (a.position.z - b.position.z);

    Vec4 position{
        std::lerp(a.position.x, b.position.x, t),
        std::lerp(a.position.y, b.position.y, t),
        0.0f,
        std::lerp(a.position.w, b.position.w, t),
    };

    auto lerp_channel = [t](unsigned char a, unsigned char b) {
        return static_cast<unsigned char>(std::lround(std::lerp(float(a), float(b), t)));
    };

    Pixel color{
        lerp_channel(a.color.r, b.color.r),
        lerp_channel(a.color.g, b.color.g),
        lerp_channel(a.color.b, b.color.b),
    };

    return ClipVertex{position, color};
}

std::vector<ClipVertex> clip_near(const std::vector<ClipVertex>& polygon) {
    std::vector<ClipVertex> result;

    if (polygon.empty())
        return result;

    result.reserve(polygon.size() + 1);

    for (size_t i = 0; i < polygon.size(); ++i) {
        const ClipVertex& a = polygon[i];
        const ClipVertex& b = polygon[(i + 1) % polygon.size()];

        float za = a.position.z;
        float zb = b.position.z;

        // Does the edge cross the near plane?
        if ((za < 0 && zb > 0) || (za > 0 && zb < 0)) {
            result.push_back(intersect_near(a, b));
        }

        // Keep the destination vertex if it is inside.
        if (zb >= 0.0f) {
            result.push_back(b);
        }
    }

    return result;
}

Vertex project_clip_vertex(const ClipVertex& v, int width, int height) {
    Vec3 ndc = perspective_divide(v.position);

    return Vertex{
        Vec2{
            (ndc.x + 1.0f) * 0.5f * width,
            (1.0f - ndc.y) * 0.5f * height,
        },
        v.color,
        ndc.z,
    };
}

std::vector<Triangle> clip_and_project_triangle(const Triangle3D& t, const Mat4& mvp, int width,
                                                int height) {
    std::vector<ClipVertex> polygon{
        transform_vertex(t.a, mvp),
        transform_vertex(t.b, mvp),
        transform_vertex(t.c, mvp),
    };

    auto clipped = clip_near(polygon);

    std::vector<Triangle> result;

    if (clipped.size() < 3)
        return result;

    std::vector<Vertex> projected;
    projected.reserve(clipped.size());

    for (const auto& v : clipped) {
        projected.push_back(project_clip_vertex(v, width, height));
    }

    // Fan triangulation
    for (size_t i = 1; i + 1 < projected.size(); ++i) {
        Triangle tri{
            projected[0],
            projected[i],
            projected[i + 1],
        };

        tri.bbox = compute_bbox(tri);
        result.push_back(tri);
    }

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
