# =============================================================================
#  SPACE EXPLORE - build script
#
#  CMake reads this file and generates a project for your compiler
#  (Visual Studio, MinGW, Ninja, ...). You never edit the generated files,
#  only this one.
#
#  Quick start (from the project folder):
#      cmake -B build
#      cmake --build build --config Release
#  The game is then in build/Release/space_explore.exe (Visual Studio)
#  or build/space_explore.exe (MinGW / Ninja).
# =============================================================================

cmake_minimum_required(VERSION 3.24)

project(SpaceExplore
    VERSION 0.1.0
    DESCRIPTION "A 3D space shuttle game written in C++17 with raylib"
    LANGUAGES C CXX)   # C is needed because raylib itself is written in C

# --- Language standard --------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)          # use C++17 features
set(CMAKE_CXX_STANDARD_REQUIRED ON) # fail instead of silently using an older standard
set(CMAKE_CXX_EXTENSIONS OFF)       # plain standard C++, no compiler-specific extras

# Default to an optimised build when using single-configuration generators.
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# --- raylib: downloaded and built automatically --------------------------------
# FetchContent downloads raylib the first time you configure (internet needed
# once). After that it is cached inside the build folder.
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# We only want the library, not raylib's own examples and games.
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

# raylib leaves JPG image loading switched off by default. Planet textures are
# usually .jpg, so we switch on "customize build" and enable JPG.
set(CUSTOMIZE_BUILD        ON CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_JPG ON CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_BMP ON CACHE BOOL "" FORCE)  # needed by raylib's clipboard support on Windows

FetchContent_Declare(
    raylib
    URL      https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SYSTEM   # treat raylib headers as "system" headers: their warnings are not ours
)
# raylib's own build script uses an old-style setting that makes CMake print a
# "deprecation" warning. It is harmless and not about our code, so we hide it.
set(CMAKE_WARN_DEPRECATED OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

# --- Our game ------------------------------------------------------------------
# Every .cpp file under src/ is part of the game. CONFIGURE_DEPENDS makes CMake
# notice new files automatically when you build.
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE GAME_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")

add_executable(space_explore ${GAME_SOURCES} ${GAME_HEADERS})

# Lets us write #include "core/Game.h" instead of long relative paths.
target_include_directories(space_explore PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(space_explore PRIVATE raylib)

# Turn on lots of compiler warnings for OUR code (not raylib's).
# Warnings often point at real bugs, so the project is kept at zero warnings.
if(MSVC)
    target_compile_options(space_explore PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(space_explore PRIVATE -Wall -Wextra -Wpedantic)
endif()

# MinGW: put the C++ runtime inside the .exe, so it runs on any Windows PC
# without needing MinGW's DLL files next to it.
if(MINGW)
    target_link_options(space_explore PRIVATE -static)
endif()

# Makes "space_explore" the project Visual Studio runs when you press F5.
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT space_explore)

# --- Assets ----------------------------------------------------------------------
# Copy the assets/ folder next to the .exe on EVERY build (not only when the code
# changes), so a model or texture you drop in is picked up straight away.
add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:space_explore>/assets"
    COMMENT "Copying assets next to the executable")
add_dependencies(space_explore copy_assets)
