#pragma once

#include <string>
#include <vector>

#include "gfx/config.hpp"

namespace gfx {

struct Color {
    float r, g, b;
};

struct Pixel {
    unsigned char r, g, b;
};

GFX_HOST_DEVICE inline unsigned char to_channel(float v) {
    if (v < 0.0f)
        v = 0.0f;
    if (v > 255.0f)
        v = 255.0f;
    return static_cast<unsigned char>(v + 0.5f);
}

GFX_HOST_DEVICE inline Pixel to_pixel(Color c) {
    return Pixel{to_channel(c.r), to_channel(c.g), to_channel(c.b)};
}

struct Image {
    int width = 0;
    int height = 0;
    std::vector<Pixel> pixels;
};

inline Image make_image(int width, int height) {
    return Image{width, height, std::vector<Pixel>(static_cast<size_t>(width * height))};
}

void write_ppm(const std::string& filename, const Image& image);

}  // namespace gfx
