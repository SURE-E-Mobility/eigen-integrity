#include "lu_support.hpp"

namespace lu_test {
bool expecting_assertion = false;

[[noreturn]] void assert_failure(const char* condition) {
    if (expecting_assertion) throw AssertionRaised{};
    std::fputs(condition, stderr);
    std::fputc('\n', stderr);
    std::abort();
}

void check(bool passed, int line) {
    eigen_test::record(line, passed, [&] { std::cout << std::boolalpha << passed; },
                       [] { std::cout << "true"; });
}

int run_original_determinant(void (*test)()) {
    std::srand(12345);
    std::cout << "matrix,repeat,upstream_line,actual,expected,result\n";
    test();
    return eigen_test::failures == 0 ? 0 : 1;
}
}
