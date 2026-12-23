#pragma once

#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>

inline std::filesystem::path directory() {
    // Saves sit next to the game in app/app_assets/saves, so players can share and import worlds. The working folder is set to the game's folder at startup (chdirToExecutableDirectory in single_main.cpp), so this relative path works on every platform.  // Line added by Claude Code. (Entry 50)
    return std::filesystem::current_path() / "app" / "app_assets" / "saves";  // Line added by Claude Code. (Entry 50)
/* #ifdef _WIN32 */  // Line removed by Claude Code. (Entry 50)
    /* const wchar_t* local_app_data = _wgetenv(L"LOCALAPPDATA"); */  // Line removed by Claude Code. (Entry 50)

    /* if (local_app_data == nullptr) { */  // Line removed by Claude Code. (Entry 50)
        /* throw std::runtime_error( */  // Line removed by Claude Code. (Entry 50)
            /* "Could not determine the local application-data directory" */  // Line removed by Claude Code. (Entry 50)
        /* ); */  // Line removed by Claude Code. (Entry 50)
    /* } */  // Line removed by Claude Code. (Entry 50)

    /* return std::filesystem::path(local_app_data) */  // Line removed by Claude Code. (Entry 50)
        /* / L"Voxelverse" */  // Line removed by Claude Code. (Entry 50)
        /* / L"saves"; */  // Line removed by Claude Code. (Entry 50)

/* #elif defined(__APPLE__) */  // Line removed by Claude Code. (Entry 50)
    /* const char* user_home = std::getenv("HOME"); */  // Line removed by Claude Code. (Entry 50)

    /* if (user_home == nullptr) { */  // Line removed by Claude Code. (Entry 50)
        /* throw std::runtime_error( */  // Line removed by Claude Code. (Entry 50)
            /* "Could not determine the user's home directory" */  // Line removed by Claude Code. (Entry 50)
        /* ); */  // Line removed by Claude Code. (Entry 50)
    /* } */  // Line removed by Claude Code. (Entry 50)

    /* return std::filesystem::path(user_home) */  // Line removed by Claude Code. (Entry 50)
        /* / "Library" */  // Line removed by Claude Code. (Entry 50)
        /* / "Application Support" */  // Line removed by Claude Code. (Entry 50)
        /* / "Voxelverse" */  // Line removed by Claude Code. (Entry 50)
        /* / "saves"; */  // Line removed by Claude Code. (Entry 50)

/* #else */  // Line removed by Claude Code. (Entry 50)
    /* const char* data_home = std::getenv("XDG_DATA_HOME"); */  // Line removed by Claude Code. (Entry 50)

    /* if (data_home != nullptr) { */  // Line removed by Claude Code. (Entry 50)
        /* return std::filesystem::path(data_home) */  // Line removed by Claude Code. (Entry 50)
            /* / "Voxelverse" */  // Line removed by Claude Code. (Entry 50)
            /* / "saves"; */  // Line removed by Claude Code. (Entry 50)
    /* } */  // Line removed by Claude Code. (Entry 50)

    /* const char* user_home = std::getenv("HOME"); */  // Line removed by Claude Code. (Entry 50)

    /* if (user_home == nullptr) { */  // Line removed by Claude Code. (Entry 50)
        /* throw std::runtime_error( */  // Line removed by Claude Code. (Entry 50)
            /* "Could not determine the user's data directory" */  // Line removed by Claude Code. (Entry 50)
        /* ); */  // Line removed by Claude Code. (Entry 50)
    /* } */  // Line removed by Claude Code. (Entry 50)

    /* return std::filesystem::path(user_home) */  // Line removed by Claude Code. (Entry 50)
        /* / ".local" */  // Line removed by Claude Code. (Entry 50)
        /* / "share" */  // Line removed by Claude Code. (Entry 50)
        /* / "Voxelverse" */  // Line removed by Claude Code. (Entry 50)
        /* / "saves"; */  // Line removed by Claude Code. (Entry 50)
/* #endif */  // Line removed by Claude Code. (Entry 50)
}

inline std::filesystem::path pathLevel(const std::string& level_name) {
    return directory() / (level_name + ".dat");
}

inline void ensureDirectoryExists() {
    std::filesystem::create_directories(directory());
}

inline std::filesystem::path lodDirectory() {
    return directory().parent_path() / "lods";
}

inline std::filesystem::path pathLOD(const std::string& world_name) {
    return lodDirectory() / (world_name + ".png");
}

inline void ensureLodDirectoryExists() {
    std::filesystem::create_directories(lodDirectory());
}
