#pragma once

#include "gfx/image.hpp"
#include "gfx/math.hpp"

namespace gfx {

struct Vertex {
    Vec2 position;
    Pixel color;
    float depth;
};

struct BoundingBox {
    float min_x, min_y;
    float max_x, max_y;
};

struct Triangle {
    Vertex a, b, c;
    BoundingBox bbox;
};

BoundingBox compute_bbox(const Triangle& t);
void compute_bboxes(Triangle* triangles, int n);

}  // namespace gfx
