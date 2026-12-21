// stb_image's implementation, in its own file so that CMake can compile it
// optimized even in Debug builds (decoding large PNGs unoptimized is very slow)
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
