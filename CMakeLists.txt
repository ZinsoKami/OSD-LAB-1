cmake_minimum_required(VERSION 3.16)
project(Lab1 LANGUAGES CXX)

add_executable(lab1 main.cpp)
target_compile_features(lab1 PRIVATE cxx_std_17)
