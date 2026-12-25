#pragma once

#include <vector>

#include "gfx/geometry.hpp"
#include "gfx/math.hpp"

namespace gfx {

ClipVertex transform_vertex(const ObjectVertex& v, const Mat4& mvp);
ClipVertex intersect_near(const ClipVertex& a, const ClipVertex& b);
std::vector<ClipVertex> clip_near(const std::vector<ClipVertex>& polygon);
ScreenVertex project_clip_vertex(const ClipVertex& v, int width, int height);
std::vector<ScreenTriangle> clip_and_project_triangle(const ObjectTriangle& t, const Mat4& mvp,
                                                      int width, int height);

}  // namespace gfx
