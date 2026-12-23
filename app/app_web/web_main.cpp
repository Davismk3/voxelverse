#include "web.hpp"  // Line added by Claude Code. (Entry 52)

#include <exception>  // Line added by Claude Code. (Entry 52)
#include <filesystem>  // Line added by Claude Code. (Entry 52)
#include <iostream>  // Line added by Claude Code. (Entry 52)

int main() {  // Line added by Claude Code. (Entry 52)

    // No chdirToExecutableDirectory: in the browser the assets are packaged into a virtual file system whose working folder already holds app/ and engine/  // Line added by Claude Code. (Entry 52)
    if (!std::filesystem::exists("app/app_assets")) {  // Line added by Claude Code. (Entry 52)
        std::cerr << "Voxelverse could not find its app/app_assets folder. Package it with --preload-file." << std::endl;  // Line added by Claude Code. (Entry 52)
        return 1;  // Line added by Claude Code. (Entry 52)
    }  // Line added by Claude Code. (Entry 52)

    // Static, not a local: main returns as soon as the loop starts, but the browser keeps calling the application every frame afterward  // Line added by Claude Code. (Entry 52)
    static ApplicationWeb application;  // Line added by Claude Code. (Entry 52)

    try {  // Line added by Claude Code. (Entry 52)
        application.run();  // Line added by Claude Code. (Entry 52)
    } catch (const std::exception& e) {  // Line added by Claude Code. (Entry 52) (errors during initialize; errors during frames are caught in ApplicationWeb::frame)
        std::cerr << "Fatal error: " << e.what() << std::endl;  // Line added by Claude Code. (Entry 52)
        return 1;  // Line added by Claude Code. (Entry 52)
    } catch (...) {  // Line added by Claude Code. (Entry 52)
        std::cerr << "An unknown fatal error occurred." << std::endl;  // Line added by Claude Code. (Entry 52)
        return 1;  // Line added by Claude Code. (Entry 52)
    }  // Line added by Claude Code. (Entry 52)

    return 0;  // Line added by Claude Code. (Entry 52)
}  // Line added by Claude Code. (Entry 52)
