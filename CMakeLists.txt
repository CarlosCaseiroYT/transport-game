cmake_minimum_required(VERSION 3.21)

project(MeuJogo VERSION 1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "src/*.c"
)

add_executable(MeuJogo ${SOURCES})

target_link_libraries(MeuJogo PRIVATE SDL3::SDL3)

target_include_directories(MeuJogo PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

if(WIN32)
    add_custom_command(TARGET MeuJogo POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3-shared>
        $<TARGET_FILE_DIR:MeuJogo>
    )
endif()
