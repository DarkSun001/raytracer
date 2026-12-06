#include "raytracer/jpeg_image_writer.h"

#include <vector>

#include "stb_image_write.h"

namespace raytracer {

JpegImageWriter::JpegImageWriter(int quality) : quality_(quality) {}

bool JpegImageWriter::save(const Image& image, const std::string& filename) const {
    std::vector<unsigned char> pixels;
    pixels.reserve(static_cast<size_t>(image.width()) * image.height() * 3);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const RgbByte rgb = image.get(x, y).to_bytes();
            pixels.push_back(rgb.r);
            pixels.push_back(rgb.g);
            pixels.push_back(rgb.b);
        }
    }

    const int result = stbi_write_jpg(
        filename.c_str(), image.width(), image.height(), /*channels=*/3, pixels.data(), quality_);
    return result != 0;
}

} // namespace raytracer
