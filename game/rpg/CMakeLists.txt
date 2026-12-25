cmake_minimum_required(VERSION 3.27)

project("checo_game_rpg" LANGUAGES CXX)

# Project target
add_library(${PROJECT_NAME}
    "src/status_effect_component.cpp"
    "src/status_effect_registry.cpp"
)
add_library(checo::game::rpg ALIAS ${PROJECT_NAME})

# Target includes
target_include_directories(${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

# Target dependencies
target_link_libraries(${PROJECT_NAME}
    PUBLIC
        checo::hash
        checo::game::engine
)
