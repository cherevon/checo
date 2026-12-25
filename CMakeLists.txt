cmake_minimum_required(VERSION 3.27)

project("checo" LANGUAGES CXX)

# Options
option(BUILD_SHARED_LIBS "Build using shared libraries" OFF)

# Set output directories for binaries and libraries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Enable strict warnings for everything defined from this point onward
if(MSVC)
    add_compile_options(
        /W4
        /permissive-
        /w14263
        /w14265
        /w14266
        /w14289
        /w14296
        /w14545
        /w14546
        /w14826
        /wd4005
        /wd4068
        /wd4244
        /wd4267
        /wd4800
    )
else()
    add_compile_options(
        -Wall
        -Wcast-qual
        -Wextra
        -Wformat-security
        -Wformat=2
        -Wmissing-declarations
        -Wno-sign-compare
        -Wnon-virtual-dtor
        -Wnull-dereference
        -Wold-style-cast
        -Woverlength-strings
        -Woverloaded-virtual
        -Wpointer-arith
        -Wundef
        -Wunused-result
        -Wvarargs
        -Wvla
        -Wwrite-strings
    )

    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        add_compile_options(
            -Wconversion-null
            -Wduplicated-branches
            -Wduplicated-cond
            -Wlogical-op
            -Wmisleading-indentation
            -Wsuggest-override
            -Wunused-local-typedefs
            -Wuseless-cast
        )
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        add_compile_options(
            -Wimplicit-fallthrough
            -Winconsistent-missing-override
            -Wloop-analysis
            -Wrange-loop-analysis
            -Wstring-conversion
            -Wsuggest-override
            -Wthread-safety
        )
    endif()
endif()

# Add top level domains
add_subdirectory("apps")
add_subdirectory("core")
add_subdirectory("game")
add_subdirectory("qt")
