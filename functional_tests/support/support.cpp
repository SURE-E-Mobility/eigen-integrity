#include "support.hpp"

#include <cstdio>

namespace eigen_test {
bool expecting_assertion = false;

[[noreturn]] void assert_failure(const char* condition) {
    if (expecting_assertion) throw AssertionRaised{};
    std::fputs(condition, stderr);
    std::fputc('\n', stderr);
    std::abort();
}

void check(bool passed, int line) {
    record(line, passed, [&] { std::cout << std::boolalpha << passed; },
                       [] { std::cout << "true"; });
}

const char* original_case(OriginalTest source, int part, int line, int dimension) {
    if (source == OriginalTest::determinant) {
        switch (part) {
            case 1: return "float_1x1";
            case 2: return "double_2x2";
            case 3: return "double_3x3";
            case 4: return "double_4x4";
            case 5: return "complex_double_10x10";
            case 6: return dimension == 1 ? "double_dynamic_1x1" : "double_dynamic";
        }
    } else {
        // Inverse subtest numbers repeat for different matrix types. Use the
        // original call sites to retain a distinct report entry for each type.
        switch (line) {
            case 128: return "inverse_double_1x1";
            case 129: return "inverse_double_2x2";
            case 130: return "inverse_float_3x3";
            case 131: return "inverse_float_4x4";
            case 132: return "inverse_float_4x4_dontalign";
            case 135: return "inverse_float_dynamic";
            case 137: return "inverse_zero_rhs";
            case 138: return "inverse_float_dynamic_empty";
            case 139: return "inverse_float_dynamic_1x1";
            case 142: return "inverse_complex_double_dynamic";
            case 145: return "inverse_double_4x4";
            case 146: return "inverse_double_4x4_dontalign";
            case 148: return "inverse_complex_double_4x4";
        }
    }
    assert_failure("Unrecognized original LU test case");
}

namespace {
void begin_test() {
    std::srand(12345);
    std::cout << "matrix,repeat,upstream_line,actual,expected,result\n";
}
}

int run_repeated(void (*test)()) {
    begin_test();
    for (repeat = 1; repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++repeat) {
        test();
    }
    return failures == 0 ? 0 : 1;
}

int run_original(void (*test)()) {
    begin_test();
    test();
    return failures == 0 ? 0 : 1;
}
}
