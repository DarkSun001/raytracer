#pragma once

#include "raytracer/image_writer.h"

namespace raytracer {

// Adapter around stb_image_write's JPEG encoder: translates our domain
// Image into the byte buffer its API expects. See docs/adr/0004.
class JpegImageWriter : public ImageWriter {
public:
    explicit JpegImageWriter(int quality = 90);

    bool save(const Image& image, const std::string& filename) const override;

private:
    int quality_;
};

} // namespace raytracer
