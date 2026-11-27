cmake_minimum_required(VERSION 3.16)
project(sem10 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "-O2")

# Исполняемые файлы кладём прямо в build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

add_library(sem10_lib src/input.cpp src/tasks.cpp src/experiments.cpp src/cli.cpp)
target_include_directories(sem10_lib PUBLIC include)
target_compile_options(sem10_lib PUBLIC -Wall -Wextra -Wpedantic -Werror)

add_executable(sem10 src/main.cpp)
target_link_libraries(sem10 PRIVATE sem10_lib)

add_executable(manual_tests tests/manual_tests.cpp)
target_link_libraries(manual_tests PRIVATE sem10_lib)
