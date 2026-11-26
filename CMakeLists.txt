cmake_minimum_required(VERSION 3.25)
project(TP5 LANGUAGES CXX)
add_executable(tp5_tableau tp5_tableau.cpp)
target_compile_features(tp5_tableau PRIVATE cxx_std_23)
