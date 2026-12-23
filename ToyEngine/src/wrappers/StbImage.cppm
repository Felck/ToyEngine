module;

#include <stb_image.h>

export module StbImage;

export using stbi_uc = ::stbi_uc;

export using ::stbi_load;
export using ::stbi_image_free;

export namespace STBI {
inline constexpr int RGB_ALPHA = STBI_rgb_alpha;
}  // namespace STBI