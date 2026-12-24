#include <filesystem>
#include <numbers>
#include <string>
#include <vector>

#include "gfx/geometry.hpp"
#include "gfx/image.hpp"
#include "gfx/rasterizer.hpp"

namespace {

constexpr int kWidth = 512;
constexpr int kHeight = 512;

}  // namespace

int main(int argc, char** argv) {
    std::string mode = argc > 1 ? argv[1] : "gpu";

    std::vector<gfx::Triangle3D> triangles_3d{
        gfx::Triangle3D{
            gfx::Vertex3D{gfx::Vec3{-1.0f, -1.0f, 3.0f}, gfx::Pixel{255, 0, 0}},
            gfx::Vertex3D{gfx::Vec3{1.0f, -1.0f, 3.0f}, gfx::Pixel{0, 255, 0}},
            gfx::Vertex3D{gfx::Vec3{0.0f, 1.0f, 3.0f}, gfx::Pixel{0, 0, 255}},
        },
    };

    constexpr float fov_y = std::numbers::pi_v<float> / 3.0f;

    std::vector<gfx::Triangle> triangles;
    triangles.reserve(triangles_3d.size());

    for (const auto& t : triangles_3d) {
        triangles.push_back(gfx::project_triangle(t, kWidth, kHeight, fov_y));
    }

    gfx::Image image = gfx::make_image(kWidth, kHeight);

    if (mode == "cpu") {
        gfx::rasterize_cpu(image, triangles.data(), static_cast<int>(triangles.size()));
    } else {
        gfx::rasterize_cuda(image, triangles.data(), static_cast<int>(triangles.size()));
    }

    std::filesystem::create_directories("out");
    gfx::write_ppm("out/" + mode + ".ppm", image);
}
