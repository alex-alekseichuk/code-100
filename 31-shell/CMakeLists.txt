cmake_minimum_required(VERSION 3.15)
project(shell C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXTENSIONS OFF)

set(SOURCES
        shell.c
        string.c
        lexer.c
        parser.c
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wformat=2 -Wsign-conversion -Werror>
        $<$<C_COMPILER_ID:MSVC>:/W4>
)
