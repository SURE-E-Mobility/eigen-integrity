#pragma once

#include "../lu_support.hpp"

// Build adapter for the unmodified determinant.cpp.
using namespace Eigen;

inline constexpr int g_repeat = EIGEN_FUNCTIONAL_TEST_REPEATS;

#define EIGEN_DECLARE_TEST(name)                       \
    void test_##name();                               \
    int main() { return lu_test::run_original_determinant(test_##name); } \
    void test_##name()

#define CALL_SUBTEST_1(test) do { \
    ++eigen_test::repeat; \
    eigen_test::run("float_1x1", [&] { test; }); \
} while (false)
#define CALL_SUBTEST_2(test) eigen_test::run("double_2x2", [&] { test; })
#define CALL_SUBTEST_3(test) eigen_test::run("double_3x3", [&] { test; })
#define CALL_SUBTEST_4(test) eigen_test::run("double_4x4", [&] { test; })
#define CALL_SUBTEST_5(test) eigen_test::run("complex_double_10x10", [&] { test; })
// The original test returns after two checks when its sampled dimension s is 1.
#define CALL_SUBTEST_6(test) \
    eigen_test::run(s == 1 ? "double_dynamic_1x1" : "double_dynamic", [&] { test; })

#define TEST_SET_BUT_UNUSED_VARIABLE(value) static_cast<void>(value);
