cmake_minimum_required(VERSION 3.21)

project(PixelPlanets VERSION 0.0.7 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# This CMakeLists.txt lives in other/; app/ and engine/ are one level up at
# the actual project root.
set(PIXEL_PLANETS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")

# Re-run CMake automatically when source files are added or removed.
file(GLOB_RECURSE GAME_SINGLE_SOURCES CONFIGURE_DEPENDS
    "${PIXEL_PLANETS_ROOT}/app/app_single/*.cpp"
    "${PIXEL_PLANETS_ROOT}/app/app_single/*.hpp"
    "${PIXEL_PLANETS_ROOT}/engine/*.cpp"
    "${PIXEL_PLANETS_ROOT}/engine/*.hpp"
)

# Track the runtime-compiled engine shaders as project sources so shader-only
# additions and removals cause CMake to regenerate the build system.
file(GLOB_RECURSE ENGINE_SHADER_SOURCES CONFIGURE_DEPENDS
    "${PIXEL_PLANETS_ROOT}/engine/engine_assets/*.vert"
    "${PIXEL_PLANETS_ROOT}/engine/engine_assets/*.frag"
    "${PIXEL_PLANETS_ROOT}/engine/engine_assets/*.glsl"
)

set(VOXEL_ENGINE_VENDOR_DIR
    "${PIXEL_PLANETS_ROOT}/app/app_vendor"  # Line significantly edited by Claude Code. (Entry 54) (glad and stb are now vendored in the repo instead of read from a folder outside it)
    CACHE PATH "Directory containing the glad and stb dependencies"
)

set(GLAD_SOURCE "${VOXEL_ENGINE_VENDOR_DIR}/glad/src/gl.c")
if(NOT EXISTS "${GLAD_SOURCE}")
    message(FATAL_ERROR
        "GLAD was not found at ${GLAD_SOURCE}. "
        "Set VOXEL_ENGINE_VENDOR_DIR to the correct vendor directory."
    )
endif()

# Use an installed GLFW 3 if one is found (e.g. Homebrew, vcpkg, a Linux  # Line added by Claude Code. (Entry 54)
# package); otherwise download and build GLFW 3.4 from source.  # Line added by Claude Code. (Entry 54)
find_package(glfw3 CONFIG QUIET)  # Line added by Claude Code. (Entry 54) (moved up from below so the fallback can run before add_executable)
if(NOT glfw3_FOUND)  # Line added by Claude Code. (Entry 54)
    include(FetchContent)  # Line added by Claude Code. (Entry 54) (same GLFW fetch as the Windows test build)
    FetchContent_Declare(  # Line added by Claude Code. (Entry 54)
        glfw3  # Line added by Claude Code. (Entry 54)
        GIT_REPOSITORY https://github.com/glfw/glfw.git  # Line added by Claude Code. (Entry 54)
        GIT_TAG 3.4  # Line added by Claude Code. (Entry 54)
        GIT_SHALLOW TRUE  # Line added by Claude Code. (Entry 54)
    )  # Line added by Claude Code. (Entry 54)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)  # Line added by Claude Code. (Entry 54)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)  # Line added by Claude Code. (Entry 54)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)  # Line added by Claude Code. (Entry 54)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)  # Line added by Claude Code. (Entry 54)
    FetchContent_MakeAvailable(glfw3)  # Line added by Claude Code. (Entry 54)
endif()  # Line added by Claude Code. (Entry 54)

add_executable(game_single
    ${GAME_SINGLE_SOURCES}
    ${ENGINE_SHADER_SOURCES}
    "${GLAD_SOURCE}"
)

if(APPLE)
    option(PIXELPLANETS_APP_BUNDLE "Build game_single as a macOS app bundle" OFF)
    if(PIXELPLANETS_APP_BUNDLE)
        set_target_properties(game_single PROPERTIES
            MACOSX_BUNDLE TRUE
            MACOSX_BUNDLE_BUNDLE_NAME "Pixel Planets"
            MACOSX_BUNDLE_GUI_IDENTIFIER "com.pixelplanets.game"
            MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
            MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        )
    endif()
endif()

set_source_files_properties(${ENGINE_SHADER_SOURCES} PROPERTIES
    HEADER_FILE_ONLY TRUE
)

# Shaders are compiled by OpenGL at runtime. Refresh their build-directory
# copies on every build so editing only a shader is immediately reflected.
add_custom_target(copy_engine_shaders ALL
    COMMAND "${CMAKE_COMMAND}" -E make_directory
            "$<TARGET_FILE_DIR:game_single>/engine/engine_assets"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${PIXEL_PLANETS_ROOT}/engine/engine_assets"
            "$<TARGET_FILE_DIR:game_single>/engine/engine_assets"
    DEPENDS ${ENGINE_SHADER_SOURCES}
    COMMENT "Copying engine shaders"
    VERBATIM
)

add_dependencies(game_single copy_engine_shaders)

target_include_directories(game_single PRIVATE
    "${PIXEL_PLANETS_ROOT}"
    "${VOXEL_ENGINE_VENDOR_DIR}/glad/include"
    "${VOXEL_ENGINE_VENDOR_DIR}/stb"
)

# find_package(glfw3 CONFIG REQUIRED)  # Line removed by Claude Code. (Entry 54) (moved above add_executable, with a download fallback)
find_package(OpenGL REQUIRED)

# target_link_libraries(game_single PRIVATE  # Line removed by Claude Code. (Entry 54) (the Cocoa/IOKit frameworks only exist on macOS; split per platform below)
#     glfw  # Line removed by Claude Code. (Entry 54)
#     OpenGL::GL  # Line removed by Claude Code. (Entry 54)
#     "-framework Cocoa"  # Line removed by Claude Code. (Entry 54)
#     "-framework IOKit"  # Line removed by Claude Code. (Entry 54)
# )  # Line removed by Claude Code. (Entry 54)
target_link_libraries(game_single PRIVATE glfw OpenGL::GL)  # Line added by Claude Code. (Entry 54)
if(APPLE)  # Line added by Claude Code. (Entry 54)
    target_link_libraries(game_single PRIVATE "-framework Cocoa" "-framework IOKit")  # Line added by Claude Code. (Entry 54)
elseif(WIN32)  # Line added by Claude Code. (Entry 54)
    target_link_libraries(game_single PRIVATE gdi32)  # Line added by Claude Code. (Entry 54) (as in the Windows test build)
    # NOGDI/WIN32_LEAN_AND_MEAN keep <windows.h> from colliding with names  # Line added by Claude Code. (Entry 54)
    # such as Polygon and Rectangle (copied from the Windows test build).  # Line added by Claude Code. (Entry 54)
    target_compile_definitions(game_single PRIVATE NOGDI WIN32_LEAN_AND_MEAN)  # Line added by Claude Code. (Entry 54)
else()  # Line added by Claude Code. (Entry 54)
    target_link_libraries(game_single PRIVATE ${CMAKE_DL_LIBS})  # Line added by Claude Code. (Entry 54) (Linux: glad's loader needs libdl on older glibc)
endif()  # Line added by Claude Code. (Entry 54)

if(APPLE AND glfw3_FOUND)  # Line slightly edited by Claude Code. (Entry 54) (bundling only applies to an installed glfw dylib; a downloaded GLFW is linked statically)
    # Resolve the bundled GLFW dylib next to the executable.
    set_target_properties(game_single PROPERTIES
        BUILD_WITH_INSTALL_RPATH TRUE
        INSTALL_RPATH "@executable_path"
    )

    add_custom_command(TARGET game_single POST_BUILD
        COMMAND "${CMAKE_COMMAND}"
            "-DGAME_FILE=$<TARGET_FILE:game_single>"
            "-DGLFW_FILE=$<TARGET_FILE:glfw>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/BundleGlfw.cmake"
        COMMENT "Bundling glfw dylib next to the executable for portable distribution"
        VERBATIM
    )
endif()

# Preserve the game-asset paths currently used when running from build/.
add_custom_command(TARGET game_single POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${PIXEL_PLANETS_ROOT}/app/app_assets"
            "$<TARGET_FILE_DIR:game_single>/app/app_assets"
    COMMENT "Copying game assets"
    VERBATIM
)
