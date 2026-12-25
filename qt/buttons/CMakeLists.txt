cmake_minimum_required(VERSION 3.27)

project("checo_qt_buttons" LANGUAGES CXX)

# Dependencies and modules
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Project target
qt_wrap_cpp(SOURCES_MOC
	"include/checo/qt/multi_icon_button.h"
)
add_library(${PROJECT_NAME}
	${SOURCES_MOC}
	"src/multi_icon_button.cpp"
)
add_library(checo::qt::buttons ALIAS ${PROJECT_NAME})

# Target compile settings
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

# Target includes
target_include_directories(${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

# Project dependencies
target_link_libraries(${PROJECT_NAME} PUBLIC Qt::Widgets)
