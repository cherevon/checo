cmake_minimum_required(VERSION 3.27)

project("checo_hash" LANGUAGES CXX)

# Project target
add_library(${PROJECT_NAME} INTERFACE)
add_library(checo::hash ALIAS ${PROJECT_NAME})

# Target includes
target_include_directories(${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
