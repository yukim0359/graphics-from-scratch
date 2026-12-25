#include <cuda_runtime.h>

#include <cstdlib>
#include <iostream>

#include "gfx/rasterizer.hpp"
#include "rasterizer/common.hpp"

namespace gfx {
namespace {

void check(cudaError_t err) {
    if (err != cudaSuccess) {
        std::cerr << cudaGetErrorString(err) << '\n';
        std::exit(1);
    }
}

__global__ void rasterize_gpu(Pixel* framebuffer, int width, int height,
                              const ScreenTriangle* triangles, int n) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height)
        return;

    framebuffer[y * width + x] = to_pixel(shade(x, y, triangles, n));
}

}  // namespace

void rasterize_cuda(Image& image, const ScreenTriangle* triangles, int n) {
    Pixel* d_framebuffer = nullptr;
    ScreenTriangle* d_triangles = nullptr;
    size_t framebuffer_bytes = image.pixels.size() * sizeof(Pixel);
    size_t triangle_bytes = static_cast<size_t>(n) * sizeof(ScreenTriangle);

    check(cudaMalloc(&d_framebuffer, framebuffer_bytes));
    check(cudaMalloc(&d_triangles, triangle_bytes));
    check(cudaMemcpy(d_triangles, triangles, triangle_bytes, cudaMemcpyHostToDevice));

    dim3 block(16, 16);
    dim3 grid((image.width + block.x - 1) / block.x, (image.height + block.y - 1) / block.y);

    rasterize_gpu<<<grid, block>>>(d_framebuffer, image.width, image.height, d_triangles, n);

    check(cudaGetLastError());
    check(cudaDeviceSynchronize());

    check(
        cudaMemcpy(image.pixels.data(), d_framebuffer, framebuffer_bytes, cudaMemcpyDeviceToHost));

    check(cudaFree(d_triangles));
    check(cudaFree(d_framebuffer));
}

}  // namespace gfx
