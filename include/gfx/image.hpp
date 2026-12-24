#pragma once

#include <string>
#include <vector>

namespace gfx {

struct Pixel {
    unsigned char r, g, b;
};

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
