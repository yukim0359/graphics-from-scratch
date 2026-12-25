#pragma once

#include "gfx/geometry.hpp"
#include "gfx/image.hpp"

namespace gfx {

void rasterize_cpu(Image& image, const ScreenTriangle* triangles, int n);
void rasterize_cuda(Image& image, const ScreenTriangle* triangles, int n);

}  // namespace gfx
