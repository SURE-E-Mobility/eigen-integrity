#pragma once

#include "../lu_support.hpp"

using namespace Eigen;

#include "upstream_helpers.hpp"

inline constexpr int g_repeat = EIGEN_FUNCTIONAL_TEST_REPEATS;

// Provide the original test entry points and label their checks for the LU report.
#define EIGEN_DECLARE_TEST(name)                                             \
    static void test_##name##_body(lu_test::OriginalTest source);             \
    void test_##name() {                                                      \
        eigen_test::repeat = 0;                                               \
        test_##name##_body(lu_test::OriginalTest::name);                       \
    }                                                                         \
    static void test_##name##_body(lu_test::OriginalTest source)

#define LU_RUN_ORIGINAL_SUBTEST(part, test)                                   \
    eigen_test::run(lu_test::original_case(source, part, __LINE__, s), [&] { test; })

#define CALL_SUBTEST_1(test) do { \
    ++eigen_test::repeat; \
    LU_RUN_ORIGINAL_SUBTEST(1, test); \
} while (false)
#define CALL_SUBTEST_2(test) LU_RUN_ORIGINAL_SUBTEST(2, test)
#define CALL_SUBTEST_3(test) LU_RUN_ORIGINAL_SUBTEST(3, test)
#define CALL_SUBTEST_4(test) LU_RUN_ORIGINAL_SUBTEST(4, test)
#define CALL_SUBTEST_5(test) LU_RUN_ORIGINAL_SUBTEST(5, test)
#define CALL_SUBTEST_6(test) LU_RUN_ORIGINAL_SUBTEST(6, test)
#define CALL_SUBTEST_7(test) LU_RUN_ORIGINAL_SUBTEST(7, test)
#define CALL_SUBTEST_8(test) LU_RUN_ORIGINAL_SUBTEST(8, test)

#define TEST_SET_BUT_UNUSED_VARIABLE(value) static_cast<void>(value);
