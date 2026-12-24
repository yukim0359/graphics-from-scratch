#pragma once

#include <cfloat>

#include "gfx/config.hpp"
#include "gfx/geometry.hpp"
#include "gfx/image.hpp"
#include "gfx/math.hpp"

namespace gfx {

// Signed 2D cross product.
GFX_HOST_DEVICE inline float edge(Vec2 a, Vec2 b, Vec2 p) {
    return cross(b - a, p - a);
}

GFX_HOST_DEVICE inline Pixel interpolate(Pixel a, Pixel b, Pixel c, float wa, float wb, float wc) {
    return Pixel{static_cast<unsigned char>(wa * a.r + wb * b.r + wc * c.r),
                 static_cast<unsigned char>(wa * a.g + wb * b.g + wc * c.g),
                 static_cast<unsigned char>(wa * a.b + wb * b.b + wc * c.b)};
}

GFX_HOST_DEVICE inline bool shade_triangle(Vec2 p, const Triangle& t, Pixel& color,
                                           float& closest_depth) {
    if (p.x < t.bbox.min_x || p.x > t.bbox.max_x || p.y < t.bbox.min_y || p.y > t.bbox.max_y) {
        return false;
    }

    Vec2 a = t.a.position;
    Vec2 b = t.b.position;
    Vec2 c = t.c.position;

    float area = edge(a, b, c);

    if (area == 0.0f)
        return false;

    float wa = edge(b, c, p) / area;
    float wb = edge(c, a, p) / area;
    float wc = edge(a, b, p) / area;

    if (wa < 0.0f || wb < 0.0f || wc < 0.0f)
        return false;

    float depth = wa * t.a.depth + wb * t.b.depth + wc * t.c.depth;

    if (depth >= closest_depth)
        return false;

    closest_depth = depth;
    color = interpolate(t.a.color, t.b.color, t.c.color, wa, wb, wc);
    return true;
}

GFX_HOST_DEVICE inline Pixel shade(int x, int y, const Triangle* triangles, int n) {
    Vec2 p{x + 0.5f, y + 0.5f};
    Pixel color{23, 23, 23};
    float closest_depth = FLT_MAX;

    for (int i = 0; i < n; ++i) {
        shade_triangle(p, triangles[i], color, closest_depth);
    }

    return color;
}

}  // namespace gfx
