#include "single.hpp"

#include <filesystem>
#include <iostream>
#include <string>

#ifdef __APPLE__
    #include <mach-o/dyld.h>
    #include <climits>
    #include <cstring>
    #include <unistd.h>
    #include <spawn.h>
    #include <sys/wait.h>
    #include <dlfcn.h>  // Line added by Claude Code. (Entry 51) (dlopen/dlsym for the Security framework's translocation functions)
#elif defined(_WIN32)
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
    #include <cstdio>
#elif defined(__linux__)
    #include <climits>
    #include <cstring>
    #include <unistd.h>
#endif

#ifdef __APPLE__
extern char** environ;
#endif

namespace {

    #ifdef _WIN32
    LONG WINAPI reportUnhandledStructuredException(EXCEPTION_POINTERS* exception_info) {
        const auto module_base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
        const auto fault_address = reinterpret_cast<std::uintptr_t>(exception_info->ExceptionRecord->ExceptionAddress);
        
        std::uintptr_t caller_address = 0;
        if (exception_info->ContextRecord) {
            const auto stack_pointer = reinterpret_cast<std::uintptr_t*>(exception_info->ContextRecord->Rsp);
            caller_address = *stack_pointer;
        }

        char message[512];
        int length = std::snprintf(
            message, sizeof(message),
            "A fatal error occurred.\n\n"
            "Exception code: 0x%08lX\n"
            "Crash address: 0x%llX\n"
            "Caller offset (into PixelPlanets.exe): 0x%llX",
            exception_info->ExceptionRecord->ExceptionCode,
            static_cast<unsigned long long>(fault_address),
            static_cast<unsigned long long>(caller_address - module_base)
        );

        if (exception_info->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION
            && exception_info->ExceptionRecord->NumberParameters >= 2
            && length > 0 && static_cast<size_t>(length) < sizeof(message)) {
            std::snprintf(
                message + length, sizeof(message) - length,
                "\nAccessed address: 0x%llX",
                static_cast<unsigned long long>(exception_info->ExceptionRecord->ExceptionInformation[1])
            );
        }

        MessageBoxA(nullptr, message, "Pixel Planets - Fatal Error", MB_ICONERROR | MB_OK);

        return EXCEPTION_EXECUTE_HANDLER;
    }
    #endif

    void showFatalErrorDialog(const std::string& message) {

        #ifdef _WIN32
        MessageBoxA(nullptr, message.c_str(), "Pixel Planets - Fatal Error", MB_ICONERROR | MB_OK);
        
        #elif defined(__APPLE__)
        std::string escaped;
        escaped.reserve(message.size());
        for (char c : message) {
            if (c == '\n') { escaped += ' '; continue; }
            if (c == '"' || c == '\\') escaped += '\\';
            escaped += c;
        }

        const std::string script =
            "display dialog \"" + escaped + "\" "
            "with title \"Pixel Planets - Fatal Error\" "
            "buttons {\"OK\"} default button 1 with icon stop";

        const char* argv[] = {"osascript", "-e", script.c_str(), nullptr};
        pid_t pid = 0;
        if (posix_spawnp(&pid, "osascript", nullptr, nullptr, const_cast<char* const*>(argv), environ) == 0) {
            int status = 0;
            waitpid(pid, &status, 0);
        }

        #else
        std::cerr << message << std::endl;

        #endif
    }

    #ifdef __APPLE__  // Line added by Claude Code. (Entry 51)
    // Original App Path: macOS runs a downloaded app that hasn't been moved from a hidden read-only copy (App Translocation), where the folders beside the real .app can't be seen.  // Line added by Claude Code. (Entry 51)
    // The Security framework can report the original location; its SecTranslocate functions aren't in the public headers, so they're looked up at runtime. Returns app_path unchanged if it isn't translocated or the lookup fails.  // Line added by Claude Code. (Entry 51)
    std::string originalAppPath(const std::string& app_path) {  // Line added by Claude Code. (Entry 51)
        // CoreFoundation types as plain pointers: including CoreFoundation.h would pull in MacTypes.h, whose Point clashes with the project's Point  // Line added by Claude Code. (Entry 51)
        using URL = const void*;  // Line added by Claude Code. (Entry 51)
        using CreateURLFunction = URL (*)(const void*, const unsigned char*, long, unsigned char);  // Line added by Claude Code. (Entry 51) (CFURLCreateFromFileSystemRepresentation)
        using GetPathFunction = unsigned char (*)(URL, unsigned char, unsigned char*, long);  // Line added by Claude Code. (Entry 51) (CFURLGetFileSystemRepresentation)
        using ReleaseFunction = void (*)(const void*);  // Line added by Claude Code. (Entry 51) (CFRelease)
        using IsTranslocatedFunction = unsigned char (*)(URL, bool*, void*);  // Line added by Claude Code. (Entry 51) (SecTranslocateIsTranslocatedURL)
        using OriginalPathFunction = URL (*)(URL, void*);  // Line added by Claude Code. (Entry 51) (SecTranslocateCreateOriginalPathForURL)
        void* core_foundation = dlopen("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation", RTLD_LAZY);  // Line added by Claude Code. (Entry 51)
        void* security = dlopen("/System/Library/Frameworks/Security.framework/Security", RTLD_LAZY);  // Line added by Claude Code. (Entry 51)
        std::string result = app_path;  // Line added by Claude Code. (Entry 51)
        if (core_foundation != nullptr && security != nullptr) {  // Line added by Claude Code. (Entry 51)
            auto create_url = reinterpret_cast<CreateURLFunction>(dlsym(core_foundation, "CFURLCreateFromFileSystemRepresentation"));  // Line added by Claude Code. (Entry 51)
            auto get_path = reinterpret_cast<GetPathFunction>(dlsym(core_foundation, "CFURLGetFileSystemRepresentation"));  // Line added by Claude Code. (Entry 51)
            auto release = reinterpret_cast<ReleaseFunction>(dlsym(core_foundation, "CFRelease"));  // Line added by Claude Code. (Entry 51)
            auto is_translocated_url = reinterpret_cast<IsTranslocatedFunction>(dlsym(security, "SecTranslocateIsTranslocatedURL"));  // Line added by Claude Code. (Entry 51)
            auto create_original_path = reinterpret_cast<OriginalPathFunction>(dlsym(security, "SecTranslocateCreateOriginalPathForURL"));  // Line added by Claude Code. (Entry 51)
            if (create_url != nullptr && get_path != nullptr && release != nullptr && is_translocated_url != nullptr && create_original_path != nullptr) {  // Line added by Claude Code. (Entry 51)
                URL url = create_url(nullptr, reinterpret_cast<const unsigned char*>(app_path.c_str()), long(app_path.size()), 1);  // Line added by Claude Code. (Entry 51)
                bool translocated = false;  // Line added by Claude Code. (Entry 51)
                if (url != nullptr && is_translocated_url(url, &translocated, nullptr) && translocated) {  // Line added by Claude Code. (Entry 51)
                    URL original = create_original_path(url, nullptr);  // Line added by Claude Code. (Entry 51)
                    char buffer[PATH_MAX];  // Line added by Claude Code. (Entry 51)
                    if (original != nullptr && get_path(original, 1, reinterpret_cast<unsigned char*>(buffer), sizeof(buffer))) result = buffer;  // Line added by Claude Code. (Entry 51)
                    if (original != nullptr) release(original);  // Line added by Claude Code. (Entry 51)
                }  // Line added by Claude Code. (Entry 51)
                if (url != nullptr) release(url);  // Line added by Claude Code. (Entry 51)
            }  // Line added by Claude Code. (Entry 51)
        }  // Line added by Claude Code. (Entry 51)
        if (security != nullptr) dlclose(security);  // Line added by Claude Code. (Entry 51)
        if (core_foundation != nullptr) dlclose(core_foundation);  // Line added by Claude Code. (Entry 51)
        return result;  // Line added by Claude Code. (Entry 51)
    }  // Line added by Claude Code. (Entry 51)
    #endif  // Line added by Claude Code. (Entry 51)

    void chdirToExecutableDirectory() {

        #ifdef __APPLE__
        char path[PATH_MAX];
        std::uint32_t size = sizeof(path);

        if (_NSGetExecutablePath(path, &size) != 0) {
            return;
        }

        char resolved[PATH_MAX];

        if (realpath(path, resolved) == nullptr) {
            return;
        }

        char* last_slash = std::strrchr(resolved, '/');

        if (last_slash != nullptr) {
            *last_slash = '\0';
            chdir(resolved);

            /* // Inside a .app bundle, assets live in Contents/Resources. */  // Line removed by Claude Code. (Entry 49)
            // Inside a .app bundle, the asset folders sit next to the .app (Voxelverse/Voxelverse.app beside Voxelverse/app and Voxelverse/engine), so players can edit them  // Line added by Claude Code. (Entry 49)
            /* if (std::strstr(resolved, ".app/Contents/MacOS") != nullptr) { */  // Line removed by Claude Code. (Entry 51)
            if (char* app_end = std::strstr(resolved, ".app/Contents/MacOS")) {  // Line significantly edited by Claude Code. (Entry 51) (app_end marks where the .app path ends)
                /* chdir("../Resources"); */  // Line removed by Claude Code. (Entry 49)
                /* chdir("../../.."); */  // Line removed by Claude Code. (Entry 51)
                std::string app_path(resolved, app_end + 4);  // Line added by Claude Code. (Entry 51) (".../Voxelverse.app")
                std::filesystem::path game_folder = std::filesystem::path(originalAppPath(app_path)).parent_path();  // Line added by Claude Code. (Entry 51) (the folder holding the real .app, even when macOS runs a translocated copy)
                chdir(game_folder.c_str());  // Line significantly edited by Claude Code. (Entry 51)
            }
        }

        #elif defined(_WIN32)
        std::wstring buffer(32768, L'\0');

        const DWORD length = GetModuleFileNameW(
            nullptr,
            buffer.data(),
            static_cast<DWORD>(buffer.size())
        );

        if (length == 0 || length >= buffer.size()) {
            return;
        }

        buffer.resize(length);

        const std::filesystem::path executable_path(buffer);
        std::filesystem::current_path(executable_path.parent_path());

        #elif defined(__linux__)
        char resolved[PATH_MAX];
        const ssize_t length = readlink("/proc/self/exe", resolved, sizeof(resolved) - 1);

        if (length == -1) {
            return;
        }

        resolved[length] = '\0';

        char* last_slash = std::strrchr(resolved, '/');

        if (last_slash != nullptr) {
            *last_slash = '\0';
            if (chdir(resolved) != 0) {
                return;
            }
        }
        #endif
    }
}

int main() {

    #ifdef _WIN32
    SetUnhandledExceptionFilter(reportUnhandledStructuredException);
    #endif

    #if defined(__APPLE__) || defined(_WIN32) || defined(__linux__)
    chdirToExecutableDirectory();
    #endif

    // Missing Assets: explain instead of failing later. On macOS a downloaded app that hasn't been moved runs from a hidden read-only copy (App Translocation), where the folders next to it can't be seen  // Line added by Claude Code. (Entry 49)
    if (!std::filesystem::exists("app/app_assets")) {  // Line added by Claude Code. (Entry 49)
        /* showFatalErrorDialog("Voxelverse could not find its app/app_assets folder. Keep the game in the same folder as its app and engine folders. On macOS, if you just downloaded it, use Finder to move the whole Voxelverse folder somewhere else (for example into Applications), then open it again."); */  // Line removed by Claude Code. (Entry 51)
        showFatalErrorDialog("Voxelverse could not find its app/app_assets folder. Keep the game in the same folder as its app and engine folders.");  // Line significantly edited by Claude Code. (Entry 51) (translocation is now handled in chdirToExecutableDirectory, so the macOS advice no longer applies)
        return 1;  // Line added by Claude Code. (Entry 49)
    }  // Line added by Claude Code. (Entry 49)

    #ifdef _WIN32
    std::freopen("pixelplanets_log.txt", "w", stdout);
    std::freopen("pixelplanets_log.txt", "a", stderr);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::setvbuf(stderr, nullptr, _IONBF, 0);
    #endif

    try {
        ApplicationSingle application;
        application.run();
    } catch (const std::exception& e) {
        showFatalErrorDialog(e.what());
        return 1;
    } catch (...) {
        showFatalErrorDialog("An unknown fatal error occurred.");
        return 1;
    }

    return 0;
}