#pragma once

// wp2nc
#include <wp2nc/owned-slice.hpp>

// Std
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>

namespace wp2nc {

class ImageConverter {
public:
  static std::optional<OwnedSlice<uint8_t>>
  ConvertWebPToPNGMemory(std::span<const std::byte> input);

  static void ConvertWebPToPNG(std::span<const std::byte> input,
                               const std::filesystem::path &path);

  static void ConvertWebPToJPG(std::span<const std::byte> input,
                               const std::filesystem::path &path,
                               int quality = 95);
};

} // namespace wp2nc
