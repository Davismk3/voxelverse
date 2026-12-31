if(NOT DEFINED GAME_FILE OR NOT DEFINED GLFW_FILE)
    message(FATAL_ERROR "GAME_FILE and GLFW_FILE are required")
endif()

get_filename_component(game_dir "${GAME_FILE}" DIRECTORY)
file(COPY_FILE "${GLFW_FILE}" "${game_dir}/libglfw.3.dylib" ONLY_IF_DIFFERENT)

execute_process(
    COMMAND otool -L "${GAME_FILE}"
    OUTPUT_VARIABLE dependencies
    COMMAND_ERROR_IS_FATAL ANY
)
string(REGEX MATCH "\n[ \t]*[^\n]*libglfw[^\n]*" glfw_line "${dependencies}")
if(NOT glfw_line)
    message(FATAL_ERROR "Could not find the GLFW dependency in ${GAME_FILE}")
endif()
string(REGEX REPLACE " \\(compatibility version.*" "" glfw_path "${glfw_line}")
string(STRIP "${glfw_path}" glfw_path)

if(NOT glfw_path STREQUAL "@rpath/libglfw.3.dylib")
    execute_process(
        COMMAND install_name_tool -change "${glfw_path}"
            "@rpath/libglfw.3.dylib" "${GAME_FILE}"
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()

# install_name_tool changes the executable after the linker signs it.
execute_process(
    COMMAND /usr/bin/codesign --force --sign - "${GAME_FILE}"
    COMMAND_ERROR_IS_FATAL ANY
)
