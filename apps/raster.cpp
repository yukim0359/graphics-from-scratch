#include <filesystem>
#include <string>
#include <vector>

#include "gfx/geometry.hpp"
#include "gfx/image.hpp"
#include "gfx/rasterizer.hpp"

namespace {

constexpr int kWidth = 512;
constexpr int kHeight = 512;

std::vector<gfx::Triangle> make_overlapping_scene() {
    return {
        gfx::Triangle{
            gfx::Vertex{gfx::Vec2{64, 64}, gfx::Pixel{255, 0, 0}, 0.25f},
            gfx::Vertex{gfx::Vec2{448, 128}, gfx::Pixel{0, 255, 0}, 0.25f},
            gfx::Vertex{gfx::Vec2{160, 448}, gfx::Pixel{0, 0, 255}, 0.25f},
        },
        gfx::Triangle{
            gfx::Vertex{gfx::Vec2{280, 40}, gfx::Pixel{255, 220, 40}, 0.55f},
            gfx::Vertex{gfx::Vec2{500, 300}, gfx::Pixel{255, 80, 40}, 0.55f},
            gfx::Vertex{gfx::Vec2{240, 280}, gfx::Pixel{255, 240, 180}, 0.55f},
        },
        gfx::Triangle{
            gfx::Vertex{gfx::Vec2{40, 300}, gfx::Pixel{40, 220, 255}, 0.45f},
            gfx::Vertex{gfx::Vec2{220, 260}, gfx::Pixel{180, 80, 255}, 0.45f},
            gfx::Vertex{gfx::Vec2{120, 500}, gfx::Pixel{40, 80, 180}, 0.45f},
        },
    };
}

}  // namespace

int main(int argc, char** argv) {
    std::string mode = argc > 1 ? argv[1] : "gpu";

    auto triangles = make_overlapping_scene();
    gfx::compute_bboxes(triangles.data(), static_cast<int>(triangles.size()));

    gfx::Image image = gfx::make_image(kWidth, kHeight);

    if (mode == "cpu") {
        gfx::rasterize_cpu(image, triangles.data(), static_cast<int>(triangles.size()));
    } else {
        gfx::rasterize_cuda(image, triangles.data(), static_cast<int>(triangles.size()));
    }

    std::filesystem::create_directories("out");
    gfx::write_ppm("out/" + mode + ".ppm", image);
}
