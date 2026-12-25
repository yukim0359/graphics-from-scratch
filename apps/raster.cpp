#include <filesystem>
#include <numbers>
#include <string>
#include <vector>

#include "gfx/geometry.hpp"
#include "gfx/image.hpp"
#include "gfx/math.hpp"
#include "gfx/pipeline.hpp"
#include "gfx/rasterizer.hpp"

namespace {

constexpr int kWidth = 512;
constexpr int kHeight = 512;

}  // namespace

int main(int argc, char** argv) {
    std::string mode = argc > 1 ? argv[1] : "gpu";

    std::vector<gfx::Vec3> positions{
        {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
        {-1, -1, 1},  {1, -1, 1},  {1, 1, 1},  {-1, 1, 1},
    };

    gfx::Mat4 model = gfx::translation(0, 0, 2.5f) * gfx::rotation_x(0.4f) * gfx::rotation_y(0.6f);
    gfx::Mat4 view = gfx::view_matrix(gfx::Vec3{0.0f, 0.0f, 0.0f}, 0.0f, 0.0f);

    constexpr int indices[12][3] = {
        {0, 2, 1}, {0, 3, 2}, {4, 5, 6}, {4, 6, 7}, {0, 4, 7}, {0, 7, 3},
        {1, 2, 6}, {1, 6, 5}, {0, 1, 5}, {0, 5, 4}, {3, 7, 6}, {3, 6, 2},
    };

    constexpr gfx::Color face_colors[6] = {
        {220, 60, 60},  {60, 180, 80},  {70, 110, 220},
        {230, 190, 50}, {200, 80, 200}, {50, 190, 200},
    };

    std::vector<gfx::ObjectTriangle> triangles_3d;
    triangles_3d.reserve(12);
    for (int i = 0; i < 12; ++i) {
        gfx::Color color = face_colors[i / 2];
        triangles_3d.push_back(gfx::ObjectTriangle{
            gfx::ObjectVertex{positions[indices[i][0]], color},
            gfx::ObjectVertex{positions[indices[i][1]], color},
            gfx::ObjectVertex{positions[indices[i][2]], color},
        });
    }

    constexpr float fov_y = std::numbers::pi_v<float> / 3.0f;
    constexpr float aspect = float(kWidth) / float(kHeight);
    constexpr float near = 0.1f;

    gfx::Mat4 projection = gfx::perspective(fov_y, aspect, near);
    gfx::Mat4 mvp = projection * view * model;

    std::vector<gfx::ScreenTriangle> triangles;
    triangles.reserve(triangles_3d.size());

    for (const auto& t : triangles_3d) {
        auto projected = gfx::clip_and_project_triangle(t, mvp, kWidth, kHeight);

        for (const auto& tri : projected) {
            if (!gfx::is_back_face(tri)) {
                triangles.push_back(tri);
            }
        }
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
