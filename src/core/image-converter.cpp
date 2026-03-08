#include <wp2nc/core/image-converter.hpp>

// wp2nc
#include <wp2nc/owned-slice.hpp>

#include <webp/decode.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

// Std
#include <cstdint>
#include <filesystem>
#include <optional>

namespace wp2nc {

std::optional<OwnedSlice<uint8_t>>
ImageConverter::ConvertWebPToPNGMemory(std::span<const std::byte> input) {
  auto data = input;

  int w = 0;
  int h = 0;

  uint8_t *img = WebPDecodeRGBA(reinterpret_cast<const uint8_t *>(data.data()),
                                data.size(), &w, &h);

  if (!img) {
    return std::nullopt;
  }

  int len = 0;
  auto ptr = stbi_write_png_to_mem(img, w * 4, w, h, 4, &len);

  WebPFree(img);

  return OwnedSlice(ptr, static_cast<size_t>(len));
}

void ImageConverter::ConvertWebPToPNG(std::span<const std::byte> input,
                                      const std::filesystem::path &path) {
  auto data = input;

  int w = 0;
  int h = 0;

  uint8_t *img = WebPDecodeRGBA(reinterpret_cast<const uint8_t *>(data.data()),
                                data.size(), &w, &h);

  if (!img) {
    return;
  }

  auto out = path.generic_string();
  stbi_write_png(out.c_str(), w, h, 4, img, w * 4);

  WebPFree(img);
}

void ImageConverter::ConvertWebPToJPG(std::span<const std::byte> input,
                                      const std::filesystem::path &path,
                                      int quality) {

  auto data = input;

  int w, h;

  uint8_t *img = WebPDecodeRGBA(reinterpret_cast<const uint8_t *>(data.data()),
                                data.size(), &w, &h);

  if (!img) {
    return;
  }

  auto output = path.generic_string();
  /* No save to memory */
  stbi_write_jpg(output.c_str(), w, h, 4, img, quality);

  WebPFree(img);
}

} // namespace wp2nc
