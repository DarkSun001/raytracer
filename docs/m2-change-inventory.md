# M2 change inventory

Per the m2 grading criteria: every file touched since the `m1` tag,
and why. `m1` itself was not modified — this is all new commits on
top of it.

## New files (pure additions, nothing existing depended on their absence)

- `include/raytracer/triangle.h`, `src/triangle.cpp`,
  `tests/triangle_tests.cpp` — the new `Triangle` shape. Implements
  the existing `Shape` interface exactly like `Sphere`/`Plane`; no
  change to `Shape`, `Hit`, `Scene`, or `render` was needed.
- `include/raytracer/jpeg_image_writer.h`, `src/jpeg_image_writer.cpp`,
  `src/stb_image_impl.cpp`, `tests/jpeg_image_writer_tests.cpp` — the
  new `JpegImageWriter`. Implements the existing `ImageWriter`
  interface exactly like `PngImageWriter`; no change to `ImageWriter`,
  `Image`, or `PngImageWriter` was needed.
- `docs/adr/0004-jpeg-output-library.md` — library choice (stb vs
  libjpeg), mirroring ADR 0001's reasoning for PNG.
- `docs/m2-change-inventory.md` — this file.

## Modified files (and why each one had to change)

- `include/raytracer/vector.h`, `src/vector.cpp`,
  `tests/vector_tests.cpp` — added `Vector::cross()`. Möller–Trumbore
  triangle intersection and the triangle's surface normal both need a
  cross product, and `Vector` had none. Purely additive: every
  existing method and every existing test is untouched.
- `CMakeLists.txt` — registered `triangle.cpp`, `jpeg_image_writer.cpp`,
  `stb_image_impl.cpp`, their test files, and a `FetchContent` block
  for `stb` (mirroring the existing `lodepng` block). No existing
  target's sources or flags were changed, only extended.
- `src/main.cpp` — added a `Triangle` to the demo scene and swapped
  `PngImageWriter` for `JpegImageWriter` (client now wants JPEG for
  the preview tool). `Sphere`, `Plane`, `Camera`, `Scene` construction
  is untouched.
- `.gitignore` — added `output.jpg` alongside the existing
  `output.png` entry.

## Untouched since m1

`Shape`, `Hit`, `Material`, `Ray`, `Scene`, `Camera`, `Image`,
`ImageWriter`, `Sphere`, `Plane`, `PngImageWriter`, `render.{h,cpp}`,
`shading.{h,cpp}`, `colour.{h,cpp}` — the open/closed design from m1
(Shape and ImageWriter as interfaces, Material composed onto shapes)
absorbed both new client requests as pure additions.
