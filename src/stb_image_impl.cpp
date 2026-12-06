// Single translation unit providing the stb_image / stb_image_write
// implementations (header-only libraries, one TU must define these
// macros before including them). See docs/adr/0004-jpeg-output-library.md.

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
