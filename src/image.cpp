#include "gfx/image.hpp"

#include <fstream>
#include <stdexcept>

namespace gfx {

void write_ppm(const std::string& filename, const Image& image) {
    static_assert(sizeof(Pixel) == 3);

    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        throw std::runtime_error("failed to open " + filename);
    }

    out << "P6\n" << image.width << ' ' << image.height << "\n255\n";
    out.write(reinterpret_cast<const char*>(image.pixels.data()),
              image.pixels.size() * sizeof(Pixel));
}

}  // namespace gfx
