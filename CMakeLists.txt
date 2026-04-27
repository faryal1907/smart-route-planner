cmake_minimum_required(VERSION 3.14)
project(SmartRoutePlanner)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add all source files
add_executable(SmartRoutePlanner 
    src/main.cpp
    src/Graph.cpp
)

# Include header files
target_include_directories(SmartRoutePlanner PRIVATE src)