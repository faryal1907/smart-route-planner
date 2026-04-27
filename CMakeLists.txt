cmake_minimum_required(VERSION 3.10)
project(SmartRoutePlanner)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(SmartRoutePlanner
    src/main.cpp
    src/Graph.cpp
)

target_link_libraries(SmartRoutePlanner
    SFML::Graphics
    SFML::Window
    SFML::System
)