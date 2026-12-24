#include <cuda_runtime.h>

#include <algorithm>
#include <cfloat>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Vec2 {
    float x, y;
};

struct Pixel {
    unsigned char r, g, b;
};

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

constexpr int W = 512;
constexpr int H = 512;

void check(cudaError_t err) {
    if (err != cudaSuccess) {
        std::cerr << cudaGetErrorString(err) << '\n';
        std::exit(1);
    }
}

// Signed 2D cross product.
__host__ __device__ float edge(Vec2 a, Vec2 b, Vec2 p) {
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

BoundingBox compute_bbox(const Triangle& t) {
    Vec2 a = t.a.position;
    Vec2 b = t.b.position;
    Vec2 c = t.c.position;

    return {
        std::min({a.x, b.x, c.x}),
        std::min({a.y, b.y, c.y}),
        std::max({a.x, b.x, c.x}),
        std::max({a.y, b.y, c.y}),
    };
}

void compute_bboxes(std::vector<Triangle>& triangles) {
    for (auto& t : triangles) {
        t.bbox = compute_bbox(t);
    }
}

__host__ __device__ Pixel interpolate(Pixel a, Pixel b, Pixel c, float wa, float wb, float wc) {
    return Pixel{static_cast<unsigned char>(wa * a.r + wb * b.r + wc * c.r),
                 static_cast<unsigned char>(wa * a.g + wb * b.g + wc * c.g),
                 static_cast<unsigned char>(wa * a.b + wb * b.b + wc * c.b)};
}

__host__ __device__ bool shade_triangle(Vec2 p, const Triangle& t, Pixel& color,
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

__host__ __device__ Pixel shade(int x, int y, const Triangle* triangles, int n) {
    Vec2 p{x + 0.5f, y + 0.5f};
    Pixel color{23, 23, 23};
    float closest_depth = FLT_MAX;

    for (int i = 0; i < n; ++i) {
        shade_triangle(p, triangles[i], color, closest_depth);
    }

    return color;
}

void rasterize_cpu(Pixel* framebuffer, const Triangle* triangles, int n) {
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            framebuffer[y * W + x] = shade(x, y, triangles, n);
        }
    }
}

__global__ void rasterize_gpu(Pixel* framebuffer, const Triangle* triangles, int n) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= W || y >= H)
        return;

    framebuffer[y * W + x] = shade(x, y, triangles, n);
}

void write_ppm(const std::string& filename, const std::vector<Pixel>& framebuffer) {
    static_assert(sizeof(Pixel) == 3);

    std::ofstream out(filename, std::ios::binary);
    out << "P6\n" << W << ' ' << H << "\n255\n";

    out.write(reinterpret_cast<const char*>(framebuffer.data()),
              framebuffer.size() * sizeof(Pixel));
}

int main(int argc, char** argv) {
    std::string mode = argc > 1 ? argv[1] : "gpu";

    std::vector<Triangle> triangles{
        Triangle{
            Vertex{Vec2{64, 64}, Pixel{255, 0, 0}, 0.25f},
            Vertex{Vec2{448, 128}, Pixel{0, 255, 0}, 0.25f},
            Vertex{Vec2{160, 448}, Pixel{0, 0, 255}, 0.25f},
        },
        Triangle{
            Vertex{Vec2{280, 40}, Pixel{255, 220, 40}, 0.55f},
            Vertex{Vec2{500, 300}, Pixel{255, 80, 40}, 0.55f},
            Vertex{Vec2{240, 280}, Pixel{255, 240, 180}, 0.55f},
        },
        Triangle{
            Vertex{Vec2{40, 300}, Pixel{40, 220, 255}, 0.45f},
            Vertex{Vec2{220, 260}, Pixel{180, 80, 255}, 0.45f},
            Vertex{Vec2{120, 500}, Pixel{40, 80, 180}, 0.45f},
        },
    };

    compute_bboxes(triangles);

    int n = static_cast<int>(triangles.size());
    std::vector<Pixel> framebuffer(W * H);

    if (mode == "cpu") {
        rasterize_cpu(framebuffer.data(), triangles.data(), n);
    } else {
        Pixel* d_framebuffer;
        Triangle* d_triangles;
        size_t framebuffer_bytes = W * H * sizeof(Pixel);
        size_t triangle_bytes = triangles.size() * sizeof(Triangle);

        check(cudaMalloc(&d_framebuffer, framebuffer_bytes));
        check(cudaMalloc(&d_triangles, triangle_bytes));
        check(cudaMemcpy(d_triangles, triangles.data(), triangle_bytes, cudaMemcpyHostToDevice));

        dim3 block(16, 16);
        dim3 grid((W + block.x - 1) / block.x, (H + block.y - 1) / block.y);

        rasterize_gpu<<<grid, block>>>(d_framebuffer, d_triangles, n);

        check(cudaGetLastError());
        check(cudaDeviceSynchronize());

        check(cudaMemcpy(framebuffer.data(), d_framebuffer, framebuffer_bytes,
                         cudaMemcpyDeviceToHost));

        check(cudaFree(d_triangles));
        check(cudaFree(d_framebuffer));
    }

    std::filesystem::create_directories("out");
    write_ppm("out/" + mode + ".ppm", framebuffer);
}
