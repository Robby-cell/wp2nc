#pragma once

// Std
#include <cstdint>
#include <filesystem>
#include <vector>

namespace wp2nc {

std::vector<uint8_t> ReadFile(const std::filesystem::path &path);

void WriteFile(const std::filesystem::path &path, const char *ptr,
               size_t count);

} // namespace wp2nc
