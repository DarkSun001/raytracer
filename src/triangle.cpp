#include "raytracer/triangle.h"

#include <cmath>

namespace raytracer {

namespace {
constexpr double kMinT = 1e-6;
constexpr double kParallelEpsilon = 1e-9;
}

Triangle::Triangle(const Vector& v0, const Vector& v1, const Vector& v2, const Material& material)
    : v0_(v0), v1_(v1), v2_(v2), material_(material) {}

// Moeller-Trumbore ray-triangle intersection.
// https://www.scratchapixel.com/lessons/3d-basic-rendering/ray-tracing-rendering-a-triangle/moller-trumbore-ray-triangle-intersection.html
std::optional<Hit> Triangle::intersect(const Ray& ray) const {
    const Vector edge1 = v1_ - v0_;
    const Vector edge2 = v2_ - v0_;
    const Vector pvec = ray.direction().cross(edge2);
    const double determinant = edge1.dot(pvec);

    if (std::abs(determinant) < kParallelEpsilon) {
        return std::nullopt; // ray is parallel to the triangle's plane
    }

    const double inverse_determinant = 1.0 / determinant;
    const Vector tvec = ray.origin() - v0_;
    const double u = tvec.dot(pvec) * inverse_determinant;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    const Vector qvec = tvec.cross(edge1);
    const double v = ray.direction().dot(qvec) * inverse_determinant;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    const double t = edge2.dot(qvec) * inverse_determinant;
    if (t < kMinT) {
        return std::nullopt;
    }

    const Vector point = ray.point_at(t);
    const Vector normal = edge1.cross(edge2).normalized();
    return Hit{t, point, normal, material_};
}

} // namespace raytracer
