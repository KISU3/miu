cmake_minimum_required(VERSION 3.16)

project(miu LANGUAGES C)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "miu currently supports Linux only")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

add_executable(miu
    src/main.c
)

target_compile_options(miu PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
