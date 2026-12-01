cmake_minimum_required(VERSION 3.16)
project(RZXFantasyAdventure C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(raylib QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
    )
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(rzx-fantasy-adventure src/main.c)
target_link_libraries(rzx-fantasy-adventure PRIVATE raylib)

if (APPLE)
    target_link_libraries(rzx-fantasy-adventure PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
elseif (UNIX AND NOT ANDROID)
    target_link_libraries(rzx-fantasy-adventure PRIVATE m pthread dl rt X11)
endif()
