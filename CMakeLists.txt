cmake_minimum_required(VERSION 3.27)

project("checo" LANGUAGES CXX)

# Options
option(BUILD_SHARED_LIBS "Build using shared libraries" OFF)

# Set output directories for binaries and libraries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Add top level domains
add_subdirectory("apps")
add_subdirectory("core")
add_subdirectory("game")
add_subdirectory("qt")
