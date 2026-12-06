#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "raytracer/colour.h"
#include "raytracer/triangle.h"

using namespace raytracer;
using Catch::Approx;

namespace {
Material make_material() {
    return Material{Colour(0.2, 0.3, 0.9)};
}

// A triangle in the z = -5 plane, in front of the camera at the origin,
// spanning roughly x in [-1, 1], y in [-1, 1].
Triangle make_triangle() {
    return Triangle(
        Vector(-1.0, -1.0, -5.0),
        Vector(1.0, -1.0, -5.0),
        Vector(0.0, 1.0, -5.0),
        make_material());
}
}

TEST_CASE("Ray through the centroid hits the triangle", "[triangle]") {
    const Triangle triangle = make_triangle();
    const Ray ray(Vector(0.0, -0.33333, 0.0), Vector(0.0, 0.0, -1.0));

    const auto hit = triangle.intersect(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == Approx(5.0));
    REQUIRE(hit->point == Vector(0.0, -0.33333, -5.0));
}

TEST_CASE("Ray outside the triangle's edges misses it", "[triangle]") {
    const Triangle triangle = make_triangle();
    const Ray ray(Vector(5.0, 5.0, 0.0), Vector(0.0, 0.0, -1.0));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("Triangle behind the ray origin is not hit", "[triangle]") {
    const Triangle triangle = make_triangle();
    const Ray ray(Vector(0.0, 0.0, -10.0), Vector(0.0, 0.0, -1.0));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("Ray parallel to the triangle's plane misses it", "[triangle]") {
    const Triangle triangle = make_triangle();
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(1.0, 0.0, 0.0));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("Hit normal follows the v0,v1,v2 winding order", "[triangle]") {
    const Triangle triangle = make_triangle();
    const Ray ray(Vector(0.0, -0.33333, 0.0), Vector(0.0, 0.0, -1.0));

    const auto hit = triangle.intersect(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->normal == Vector(0.0, 0.0, 1.0));
}
