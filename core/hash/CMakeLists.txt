cmake_minimum_required(VERSION 3.27)

project("checo_core" LANGUAGES CXX)

# Project target
add_library(${PROJECT_NAME} INTERFACE)
add_library(checo::core ALIAS ${PROJECT_NAME})

# Target compile settings
target_compile_features(${PROJECT_NAME} INTERFACE cxx_std_23)

# Target includes
target_include_directories(${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
