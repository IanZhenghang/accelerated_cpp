cmake_minimum_required(VERSION 3.16)

project(Test LANGUAGES CXX)

add_executable(main
    src/main.cpp
    src/calculator.cpp
)

target_include_directories(main PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(main PRIVATE cxx_std_20)

target_compile_options(main PRIVATE
    -Wall
    -Wextra
)