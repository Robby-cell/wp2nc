#pragma once

#include <cstdint>
#include <filesystem>
#include <wp2nc/owned-slice.hpp>

#include <cstddef>
#include <optional>
#include <span>

namespace wp2nc {

class ImageConverter {
public:
  static std::optional<OwnedSlice<uint8_t>>
  ConvertWebPToPNG(std::span<const std::byte> input);

  static void ConvertWebPToJPG(std::span<const std::byte> input,
                               const std::filesystem::path &path,
                               int quality = 95);
};

} // namespace wp2nc
