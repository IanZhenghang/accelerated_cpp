cmake_minimum_required(VERSION 3.16)

project(example_header LANGUAGES CXX)

add_executable(main
    main.cpp
    Student_info.cpp
    grade.cpp
    median.cpp
)

target_compile_features(main PRIVATE cxx_std_17)

target_compile_options(main PRIVATE
    -Wall
    -Wextra
)