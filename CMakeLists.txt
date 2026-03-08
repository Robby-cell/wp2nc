cmake_minimum_required(VERSION 3.20)
project(WebPConverter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# -------------------------
# libwebp
# -------------------------

FetchContent_Declare(
    libwebp
    GIT_REPOSITORY https://chromium.googlesource.com/webm/libwebp
    GIT_TAG main
)

FetchContent_MakeAvailable(libwebp)

set(SDL_STATIC ON)
FetchContent_Declare(
    SDL
    GIT_REPOSITORY https://github.com/libsdl-org/SDL
    GIT_TAG release-3.4.2
)

FetchContent_MakeAvailable(SDL)

# -------------------------
# stb
# -------------------------

find_path(STB_INCLUDE_DIR stb_image_write.h)

if(NOT STB_INCLUDE_DIR)

    FetchContent_Declare(
        stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG master
    )

    FetchContent_MakeAvailable(stb)

    set(STB_INCLUDE_DIR ${stb_SOURCE_DIR})

endif()

# -------------------------
# executable
# -------------------------

add_executable(webp_converter
    src/main.cpp

    src/cli/cli-app.cpp
    src/gui/sdl-app.cpp

    src/core/image-converter.cpp

    src/util/file.cpp
)

target_include_directories(webp_converter
PRIVATE
    include
    ${STB_INCLUDE_DIR}
)

target_link_libraries(webp_converter
PRIVATE
    webp
    SDL3::SDL3-static
)
