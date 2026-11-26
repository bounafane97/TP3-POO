cmake_minimum_required(VERSION 3.25)
project(TP4 LANGUAGES CXX)
add_executable(tp4_carnet tp4_carnet.cpp)
target_compile_features(tp4_carnet PRIVATE cxx_std_23)
