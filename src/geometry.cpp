#include "gfx/geometry.hpp"

#include <algorithm>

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

}  // namespace gfx
