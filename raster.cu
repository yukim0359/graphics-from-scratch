#include <cuda_runtime.h>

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

__host__ __device__ Pixel shade(int x, int y, Vec2 a, Vec2 b, Vec2 c) {
    Vec2 p{x + 0.5f, y + 0.5f};

    float area = edge(a, b, c);

    if (area == 0.0f)
        return Pixel{23, 23, 23};

    float wa = edge(b, c, p) / area;
    float wb = edge(c, a, p) / area;
    float wc = edge(a, b, p) / area;

    if (wa < 0.0f || wb < 0.0f || wc < 0.0f)
        return Pixel{23, 23, 23};

    return Pixel{static_cast<unsigned char>(255.0f * wa), static_cast<unsigned char>(255.0f * wb),
                 static_cast<unsigned char>(255.0f * wc)};
}

void rasterize_cpu(Pixel* framebuffer, Vec2 a, Vec2 b, Vec2 c) {
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            framebuffer[y * W + x] = shade(x, y, a, b, c);
        }
    }
}

__global__ void rasterize_gpu(Pixel* framebuffer, Vec2 a, Vec2 b, Vec2 c) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= W || y >= H)
        return;

    framebuffer[y * W + x] = shade(x, y, a, b, c);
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

    Vec2 a{64, 64};
    Vec2 b{448, 128};
    Vec2 c{160, 448};

    std::vector<Pixel> framebuffer(W * H);

    if (mode == "cpu") {
        rasterize_cpu(framebuffer.data(), a, b, c);
    } else {
        Pixel* d_framebuffer;
        size_t bytes = W * H * sizeof(Pixel);

        check(cudaMalloc(&d_framebuffer, bytes));

        dim3 block(16, 16);
        dim3 grid((W + block.x - 1) / block.x, (H + block.y - 1) / block.y);

        rasterize_gpu<<<grid, block>>>(d_framebuffer, a, b, c);

        check(cudaGetLastError());
        check(cudaDeviceSynchronize());

        check(cudaMemcpy(framebuffer.data(), d_framebuffer, bytes, cudaMemcpyDeviceToHost));

        check(cudaFree(d_framebuffer));
    }

    std::filesystem::create_directories("out");
    write_ppm("out/" + mode + ".ppm", framebuffer);
}
