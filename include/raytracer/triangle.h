#pragma once

#include "raytracer/material.h"
#include "raytracer/shape.h"
#include "raytracer/vector.h"

namespace raytracer {

// A flat triangle given by three vertices, wound so that
// (v1 - v0) x (v2 - v0) points towards the outward-facing side.
class Triangle : public Shape {
public:
    Triangle(const Vector& v0, const Vector& v1, const Vector& v2, const Material& material);

    std::optional<Hit> intersect(const Ray& ray) const override;

private:
    Vector v0_;
    Vector v1_;
    Vector v2_;
    Material material_;
};

} // namespace raytracer
