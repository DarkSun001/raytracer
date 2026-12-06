#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <cstdlib>

#include "raytracer/colour.h"
#include "raytracer/image.h"
#include "raytracer/jpeg_image_writer.h"
#include "stb_image.h"

using namespace raytracer;

namespace {
// JPEG is lossy, so a round-tripped channel is only expected to be
// close to the original, not bit-identical.
bool approximately(unsigned char actual, unsigned char expected, int tolerance = 12) {
    return std::abs(static_cast<int>(actual) - static_cast<int>(expected)) <= tolerance;
}
}

TEST_CASE("JpegImageWriter writes a file that can be decoded back", "[jpeg]") {
    const int width = 16;
    const int height = 16;
    Image image(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            image.set(x, y, Colour(0.8, 0.1, 0.1)); // solid colour: survives lossy compression well
        }
    }

    const std::string path = "jpeg_writer_test_output.jpg";
    const JpegImageWriter writer(95);
    REQUIRE(writer.save(image, path));

    int decoded_width = 0;
    int decoded_height = 0;
    int decoded_channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &decoded_width, &decoded_height, &decoded_channels, 3);
    REQUIRE(pixels != nullptr);

    REQUIRE(decoded_width == width);
    REQUIRE(decoded_height == height);

    const RgbByte expected = Colour(0.8, 0.1, 0.1).to_bytes();
    const unsigned char* centre_pixel = pixels + (3 * (height / 2 * width + width / 2));
    REQUIRE(approximately(centre_pixel[0], expected.r));
    REQUIRE(approximately(centre_pixel[1], expected.g));
    REQUIRE(approximately(centre_pixel[2], expected.b));

    stbi_image_free(pixels);
    std::remove(path.c_str());
}
