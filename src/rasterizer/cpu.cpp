#include "gfx/rasterizer.hpp"
#include "rasterizer/common.hpp"

namespace gfx {

void rasterize_cpu(Image& image, const ScreenTriangle* triangles, int n) {
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            image.pixels[y * image.width + x] = to_pixel(shade(x, y, triangles, n));
        }
    }
}

}  // namespace gfx
