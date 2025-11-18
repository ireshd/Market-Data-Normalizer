#ifndef TEST_HELPERS_H
#define TEST_HELPERS_H

#include <iostream>
#include <cassert>

// Simple test framework
extern int test_count;
extern int pass_count;
extern int fail_count;

#define TEST(name) \
    void test_##name(); \
    void test_##name()

#define ASSERT_EQ(a, b) \
    do { \
        test_count++; \
        if ((a) == (b)) { \
            pass_count++; \
        } else { \
            fail_count++; \
            std::cerr << "FAIL: " << __FILE__ << ":" << __LINE__ \
                      << " - Expected " << (b) << ", got " << (a) << std::endl; \
        } \
    } while(0)

#define ASSERT_TRUE(cond) \
    do { \
        test_count++; \
        if (cond) { \
            pass_count++; \
        } else { \
            fail_count++; \
            std::cerr << "FAIL: " << __FILE__ << ":" << __LINE__ \
                      << " - Condition failed" << std::endl; \
        } \
    } while(0)

#define ASSERT_FALSE(cond) ASSERT_TRUE(!(cond))

#endif // TEST_HELPERS_H

