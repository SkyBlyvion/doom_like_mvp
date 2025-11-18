cmake_minimum_required(VERSION 3.16)

project(doom_like_mvp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 1) On essaie de trouver une raylib déjà installée sur le système
set(RAYLIB_VERSION 5.0)
find_package(raylib ${RAYLIB_VERSION} QUIET)

# 2) Sinon on la télécharge et on la build automatiquement
if (NOT raylib_FOUND)
    include(FetchContent)

    FetchContent_Declare(
        raylib
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
    )

    FetchContent_GetProperties(raylib)
    if (NOT raylib_POPULATED)
        set(FETCHCONTENT_QUIET OFF)
        FetchContent_Populate(raylib)

        # On ne build pas les exemples / jeux de raylib
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
        set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

        add_subdirectory(${raylib_SOURCE_DIR} ${raylib_BINARY_DIR})
    endif()
endif()

add_executable(doom_like
    src/main.cpp
)

target_link_libraries(doom_like PRIVATE raylib)

# Sous Linux, on link aussi libm (sin, cos, etc.)
if (UNIX AND NOT APPLE)
    target_link_libraries(doom_like PRIVATE m)
endif()
