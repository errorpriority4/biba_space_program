cmake_minimum_required(VERSION 3.16)

project(biba_space_program
        VERSION 0.1.0
        DESCRIPTION "Biba Space Program - a small raylib N-body space sandbox"
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------

# Prefer a system-installed raylib (find_package(raylib CONFIG) or pkg-config).
# If it is not found, fetch and build raylib from source.
find_package(raylib 4.0 QUIET)
if(NOT raylib_FOUND)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(RAYLIB_PC QUIET raylib)
    endif()
endif()

if(NOT raylib_FOUND AND NOT RAYLIB_PC_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(raylib)
    set(RAYLIB_TARGET raylib)
elseif(raylib_FOUND)
    set(RAYLIB_TARGET raylib)
else()
    set(RAYLIB_TARGET ${RAYLIB_PC_LIBRARIES})
endif()

# ---------------------------------------------------------------------------
# Target
# ---------------------------------------------------------------------------

add_executable(biba_space_program
    scripts/render.cpp
    scripts/planet_hub.cpp
    scripts/planet_mesh.cpp
    scripts/gravity_and_move.cpp
    scripts/audio.cpp
    scripts/parser.cpp
)

target_include_directories(biba_space_program PRIVATE scripts)

if(RAYLIB_TARGET)
    target_link_libraries(biba_space_program PRIVATE ${RAYLIB_TARGET})
endif()

if(RAYLIB_PC_FOUND)
    target_include_directories(biba_space_program PRIVATE ${RAYLIB_PC_INCLUDE_DIRS})
    target_link_directories(biba_space_program PRIVATE ${RAYLIB_PC_LIBRARY_DIRS})
    target_link_libraries(biba_space_program PRIVATE ${RAYLIB_PC_LIBRARIES})
endif()

if(UNIX AND NOT APPLE)
    target_link_libraries(biba_space_program PRIVATE m pthread dl rt)
endif()

if(MSVC)
    target_compile_options(biba_space_program PRIVATE /W3)
else()
    target_compile_options(biba_space_program PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

# The game resolves assets (textures/, music/, LOGS.txt) relative to the
# repository root: main() does ChangeDirectory(".."), so it expects to be
# launched from the scripts/ directory. We keep the binary inside the build
# tree and use the `run` target below to launch it from scripts/.
set_target_properties(biba_space_program PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# ---------------------------------------------------------------------------
# Convenience run target: build the game and run it from scripts/
# ---------------------------------------------------------------------------
add_custom_target(run
    COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_SOURCE_DIR}/scripts $<TARGET_FILE:biba_space_program>
    DEPENDS biba_space_program
    COMMENT "Running Biba Space Program from scripts/")
