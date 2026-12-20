cmake_minimum_required(VERSION 3.16)
project(Lab1 LANGUAGES CXX)

add_executable(lab1 src/main.cpp)
target_include_directories(lab1 PRIVATE include)
target_compile_features(lab1 PRIVATE cxx_std_17)
