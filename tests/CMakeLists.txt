cmake_minimum_required(VERSION 3.15)

# Test executable
add_executable(${PROJECT_NAME}_tests
    test_main.cpp
    test_helpers.h
    test_tick_parser.cpp
    test_normalizer.cpp
    test_output_formatter.cpp
    test_market_data_normalizer.cpp
)

target_link_libraries(${PROJECT_NAME}_tests 
    PRIVATE 
    ${CMAKE_SOURCE_DIR}/src/tick_parser.cpp
    ${CMAKE_SOURCE_DIR}/src/normalizer.cpp
    ${CMAKE_SOURCE_DIR}/src/output_formatter.cpp
    ${CMAKE_SOURCE_DIR}/src/market_data_normalizer.cpp
)

target_include_directories(${PROJECT_NAME}_tests 
    PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Simple test framework (can be replaced with Google Test, Catch2, etc.)
enable_testing()

add_test(NAME MarketDataNormalizerTests COMMAND ${PROJECT_NAME}_tests)

