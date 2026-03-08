#include <wp2nc/cli/cli-app.hpp>
#include <wp2nc/core/image-converter.hpp>
#include <wp2nc/file.hpp>

#include <filesystem>
#include <iostream>

namespace wp2nc {

int CLIApp::Run(int argc, char **argv) {
  if (argc < 3) {
    std::cout << "Usage:\n";
    std::cout << "webp_converter input.webp output.png\n";
    return 1;
  }

  std::string input = argv[1];
  std::string output = argv[2];

  if (output.ends_with(".png")) {
    auto in_content = ReadFile(input);
    auto out = ImageConverter::ConvertWebPToPNG(
        {reinterpret_cast<const std::byte *>(in_content.data()),
         in_content.size()});

    auto size = out->size();
    auto ptr = out->Release();

    WriteFile(output, reinterpret_cast<const char *>(ptr), size);
  } else if (output.ends_with(".jpg") || output.ends_with(".jpeg")) {
    auto in_content = ReadFile(input);
    ImageConverter::ConvertWebPToJPG(
        {reinterpret_cast<const std::byte *>(in_content.data()),
         in_content.size()},
        std::filesystem::path{output});
  } else {
    std::cout << "Unsupported output format\n";
    return 1;
  }

  std::cout << "Conversion complete\n";

  return 0;
}

} // namespace wp2nc
