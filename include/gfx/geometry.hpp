#pragma once

#include "gfx/image.hpp"
#include "gfx/math.hpp"

namespace gfx {

struct ScreenVertex {
    Vec2 position;
    Color color;
    float depth;
};

struct BoundingBox {
    float min_x, min_y;
    float max_x, max_y;
};

struct ScreenTriangle {
    ScreenVertex a, b, c;
    BoundingBox bbox;
};

struct ObjectVertex {
    Vec3 position;
    Color color;
};

struct ObjectTriangle {
    ObjectVertex a, b, c;
};

struct ClipVertex {
    Vec4 position;
    Color color;
};

BoundingBox compute_bbox(const ScreenTriangle& t);
void compute_bboxes(ScreenTriangle* triangles, int n);
bool is_back_face(const ScreenTriangle& t);

}  // namespace gfx
