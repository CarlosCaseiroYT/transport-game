cmake_minimum_required(VERSION 3.21)

project(TransportGame VERSION 1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED)

# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "src/*.c",
    "src/graphics/*.c",
    "assets/maps/generated/*.c"
)

add_executable(TransportGame ${SOURCES})

# Include directories
target_include_directories(TransportGame PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/map"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics"
    "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/generated"
)

# SDL3
target_link_libraries(TransportGame PRIVATE SDL3::SDL3)

# Copy SDL3 DLL on Windows
if(WIN32)
    add_custom_command(TARGET TransportGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3-shared>
        $<TARGET_FILE_DIR:TransportGame>
    )
endif()
