#pragma once

#include <vector>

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

struct Vertex3D {
    Vec3 position;
    Pixel color;
};

struct Triangle3D {
    Vertex3D a, b, c;
};

struct ClipVertex {
    Vec4 position;
    Pixel color;
};

BoundingBox compute_bbox(const Triangle& t);
void compute_bboxes(Triangle* triangles, int n);

ClipVertex transform_vertex(const Vertex3D& v, const Mat4& mvp);
ClipVertex intersect_near(const ClipVertex& a, const ClipVertex& b);
std::vector<ClipVertex> clip_near(const std::vector<ClipVertex>& polygon);
Vertex project_clip_vertex(const ClipVertex& v, int width, int height);
std::vector<Triangle> clip_and_project_triangle(const Triangle3D& t, const Mat4& mvp, int width,
                                                int height);
bool is_back_face(const Triangle& t);

}  // namespace gfx
