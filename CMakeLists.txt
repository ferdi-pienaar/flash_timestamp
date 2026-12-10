# TBD: Build tests and examples only if this is the top-level project.
# if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
#     # We are the top-level project.
# else()
#     # We are being included via add_subdirectory().
# endif()
#

cmake_minimum_required(VERSION 3.16)
project(flash_timestamp
    VERSION 1.0
    LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

function(enable_coverage target)
    target_compile_options(${target} PRIVATE --coverage)
    target_link_options(${target} PRIVATE --coverage)
endfunction()

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

# Library without object code.
add_library(flash_timestamp INTERFACE)

# Include directories for the library
target_include_directories(flash_timestamp
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(test)
add_subdirectory(example)
