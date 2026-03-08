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
    src/gui/gui-app.cpp

    src/core/image-converter.cpp

    src/util/file-util.cpp
)

target_include_directories(webp_converter
PRIVATE
    include
    ${STB_INCLUDE_DIR}
)

target_link_libraries(webp_converter
PRIVATE
    webp
)
