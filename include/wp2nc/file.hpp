#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>

namespace wp2nc {

static std::vector<uint8_t> ReadFile(const std::filesystem::path &path) {
  std::ifstream file(path, std::ios::binary);

  return std::vector<uint8_t>(std::istreambuf_iterator<char>(file), {});
}

static void WriteFile(const std::filesystem::path &path, const char *ptr,
                      size_t count) {
  std::ofstream file(path, std::ios::binary);
  file.write(ptr, count);
}

} // namespace wp2nc
