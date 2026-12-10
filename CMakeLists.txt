cmake_minimum_required(VERSION 4.4.3)
project(chip8-interpreter)

add_executable(chip8_interpreter)
target_sources(chip8_interpreter
    PRIVATE
        ./src/main.c
)

add_library(chip8_lib)
target_sources(chip8_lib
    PRIVATE
        ./src/chip8.c # implmementation file

    PUBLIC
        FILE_SET chip8_headers
        TYPE HEADERS
        BASE_DIRS
            ./include/
        FILES
            ./include/chip8.h
)

target_link_libraries(chip8_interpreter
    PRIVATE
        chip8_lib
)
