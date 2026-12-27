cmake_minimum_required(VERSION 3.20)
project(ct_pipeline LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Separate library for core logic
add_library(ct_core
        src/SliceHU.cpp
        src/Filters.cpp
        src/VolumeHU.cpp
)

target_include_directories(ct_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(ct_core PRIVATE
        -Wall -Wextra -Wpedantic
)

# Main executable
add_executable(ct_pipeline
        src/main.cpp
)

target_link_libraries(ct_pipeline PRIVATE ct_core)

# Enable Sanitizers in Debug builds (Linux / macOS)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(ct_core PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(ct_pipeline PRIVATE -fsanitize=address,undefined)
endif()

include(FetchContent)

FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.7.1
)
FetchContent_MakeAvailable(Catch2)

enable_testing()

add_executable(ct_tests
        tests/test_filters.cpp
)

target_link_libraries(ct_tests PRIVATE
        ct_core
        Catch2::Catch2WithMain
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_link_options(ct_tests PRIVATE -fsanitize=address,undefined)
endif()

include(CTest)
include(Catch)
catch_discover_tests(ct_tests)