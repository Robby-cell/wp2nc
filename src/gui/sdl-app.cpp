#include <wp2nc/gui/sdl-app.hpp>

// wp2nc
#include <wp2nc/core/image-converter.hpp>
#include <wp2nc/file.hpp>

// Std
#include <cstddef>
#include <filesystem>
#include <iostream>

// SDL
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

namespace wp2nc {

int SDLApp::Run() {
  if (SDL_Init(SDL_INIT_VIDEO) != true) {
    std::cout << "SDL init failed\n";
    return 1;
  }

  auto *window =
      SDL_CreateWindow("WebP Converter", 800, 600, SDL_WINDOW_RESIZABLE);

  bool running = true;

  while (running) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
      switch (event.type) {

      case SDL_EVENT_QUIT:
        running = false;
        break;

      case SDL_EVENT_DROP_FILE: {
        std::string file = event.drop.data;

        std::filesystem::path path(file);

        if (path.extension() == ".webp") {
          auto out = path.replace_extension(".png");
          auto contents = ReadFile(out);

          ImageConverter::ConvertWebPToPNG(
              {reinterpret_cast<const std::byte *>(contents.data()),
               contents.size()},
              out);

          std::cout << "Converted: " << out << "\n";
        }

        // SDL_free(event.drop.data);
        break;
      }
      }
    }

    SDL_Delay(16);
  }

  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}

} // namespace wp2nc
