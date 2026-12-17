cmake_minimum_required(VERSION 3.15)
project(BoidsSimulation)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL2 CONFIG REQUIRED)

add_executable(BoidsSimulation main.cpp)
target_link_libraries(BoidsSimulation PRIVATE SDL2::SDL2main SDL2::SDL2)
