cmake_minimum_required(VERSION 3.15)
project(MarketDataNormalizer VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(BUILD_TESTS "Build test suite" ON)
option(ENABLE_OPTIMIZATION "Enable optimization flags" ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/tick_parser.cpp
    src/normalizer.cpp
    src/output_formatter.cpp
    src/market_data_normalizer.cpp
)

# Header files
set(HEADERS
    include/tick_parser.h
    include/normalizer.h
    include/output_formatter.h
    include/market_data_normalizer.h
    include/types.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} src/main.cpp)

# Compiler options
if(ENABLE_OPTIMIZATION AND CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(${PROJECT_NAME} PRIVATE -O3 -march=native)
endif()

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

