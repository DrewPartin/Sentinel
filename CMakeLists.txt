cmake_minimum_required(VERSION 3.20)

project(Sentinel VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Locate the platform's threading support.
find_package(Threads REQUIRED)

# Define the Sentinel executable and its source files.
add_executable(Sentinel
    src/main.cpp
    src/Logger.cpp
)

# Make project headers accessible to the Sentinel target.
target_include_directories(Sentinel PRIVATE include)

# Link platform threading support to the Sentinel executable.
target_link_libraries(Sentinel PRIVATE Threads::Threads)
