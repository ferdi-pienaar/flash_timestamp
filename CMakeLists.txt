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
       $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
       $<INSTALL_INTERFACE:include/flash_timestamp>
)

install(DIRECTORY include/ DESTINATION include/flash_timestamp)
# Install the library and create package 'export set' descriptor flash_timestampTargets.
install(TARGETS flash_timestamp EXPORT flash_timestampTargets)
# Write package 'export set' to a file. It allows clients to import the package.
install(EXPORT flash_timestampTargets
        FILE flash_timestampTargets.cmake
        NAMESPACE flash_timestamp::
        DESTINATION lib/cmake/flash_timestamp)
# Write package configuration file; it allows clients to find the package descriptor file.
install(FILES cmake/flash_timestampConfig.cmake
        DESTINATION lib/cmake/flash_timestamp)

add_subdirectory(test)
add_subdirectory(example)
