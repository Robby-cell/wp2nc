#include <wp2nc/cli/cli-app.hpp>
#include <wp2nc/gui/sdl-app.hpp>

int main(int argc, char **argv) {
  if (argc > 1) {
    wp2nc::CLIApp app;
    return app.Run(argc, argv);
  } else {
    wp2nc::SDLApp app;
    return app.Run();
  }
}
