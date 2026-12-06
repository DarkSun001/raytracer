# ADR 0004: Use stb_image_write for JPEG output

## Status
Accepted

## Context
The client's preview tool now needs JPEG instead of PNG. Candidates
considered, same reasoning as ADR 0001 (PNG library choice):

- **libjpeg / libjpeg-turbo**: the reference encoders, but depend on a
  system package (`libjpeg-dev` or equivalent) that has to be
  installed and version-matched in every environment — the exact
  problem the dev container (ADR 0003) exists to avoid.
- **stb_image_write** (`nothings/stb`): single-header, no system
  dependency, already ships a `stbi_write_jpg` function with a quality
  parameter. Its sibling header `stb_image.h` can decode JPEG/PNG,
  which we reuse in tests to verify a written file reads back
  correctly, as the m2 grading criteria ask for.

## Decision
Fetch `stb` via CMake `FetchContent` (same pattern as Catch2/lodepng),
and add a new `JpegImageWriter` implementing the existing
`ImageWriter` interface (`include/raytracer/image_writer.h`) — the
Strategy pattern from ADR 0001 is exactly why this needed zero changes
to `Image`, `Scene`, `render`, or `PngImageWriter`.

Both `stb_image_write.h` and `stb_image.h` are included from a single
translation unit, `src/stb_image_impl.cpp`, which defines
`STB_IMAGE_WRITE_IMPLEMENTATION` and `STB_IMAGE_IMPLEMENTATION` before
including them (the standard stb usage pattern: exactly one `.cpp`
provides the function bodies, every other file just declares them by
including the header without the macro).

## Consequences
- `main` now writes `output.jpg` via `JpegImageWriter` instead of
  `output.png` via `PngImageWriter`; `PngImageWriter` is untouched and
  still available — nothing forces every caller onto one format.
- JPEG is lossy: `tests/jpeg_image_writer_tests.cpp` checks decoded
  pixels are *close* to the original (tolerance-based), not
  bit-identical, and uses a solid-colour test image to avoid
  compression artifacts dominating the comparison.
- Like ADR 0001's lodepng, `stb`'s `GIT_TAG` is pinned to `master` for
  now; should be pinned to a commit hash before relying on this build
  being reproducible long-term.
