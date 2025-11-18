#include "test_helpers.h"
#include <iostream>

// Test framework state
int test_count = 0;
int pass_count = 0;
int fail_count = 0;

// Test function declarations (implemented in other test files)
void test_tick_parser();
void test_normalizer();
void test_output_formatter();
void test_market_data_normalizer();

int main() {
    std::cout << "Running Market Data Normalizer Tests\n";
    std::cout << "====================================\n\n";
    
    test_tick_parser();
    test_normalizer();
    test_output_formatter();
    test_market_data_normalizer();
    
    std::cout << "\n====================================\n";
    std::cout << "Tests Run: " << test_count << "\n";
    std::cout << "Passed: " << pass_count << "\n";
    std::cout << "Failed: " << fail_count << "\n";
    
    return fail_count > 0 ? 1 : 0;
}

