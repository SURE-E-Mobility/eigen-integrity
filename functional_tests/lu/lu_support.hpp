#pragma once

#include <cstdio>
#include <cstdlib>

namespace lu_test {
struct AssertionRaised {};
inline bool expecting_assertion = false;

[[noreturn]] inline void assert_failure(const char* condition) {
    if (expecting_assertion) throw AssertionRaised{};
    // The expression is retained in run.log for unexpected assertion failures.
    std::fputs(condition, stderr);
    std::fputc('\n', stderr);
    std::abort();
}
}

#define eigen_assert(condition) ((condition) ? static_cast<void>(0) : ::lu_test::assert_failure(#condition))
#include "../test_support.hpp"
// The retained condition estimator instantiates both expressions in rcond().
#include "support/CwiseUnaryView.h"
#include "support/Select.h"
#include <Eigen/Dense>

namespace lu_test {
inline void check(bool passed, int line) {
    eigen_test::record(line, passed, [&] { std::cout << std::boolalpha << passed; },
                       [] { std::cout << "true"; });
}

template<class Test>
void verify_raises_assert(Test test, int line) {
    bool raised = false;
    expecting_assertion = true;
    try {
        test();
    } catch (const AssertionRaised&) {
        raised = true;
    } catch (...) {
        expecting_assertion = false;
        throw;
    }
    expecting_assertion = false;
    check(raised, line);
}

template<class A, class B>
void equal(const A& a, const B& b, int line) {
    const bool passed = a == b;
    if constexpr (std::is_arithmetic_v<A>) {
        eigen_test::record(line, passed, [&] { eigen_test::write_scalar(a); },
                           [&] { eigen_test::write_scalar(b); });
    } else {
        eigen_test::record(line, passed, [&] { eigen_test::write_matrix(a); },
                           [&] { eigen_test::write_matrix(b); });
    }
}

template<class A, class B>
void not_approx(const A& a, const B& b, int line) {
    const bool passed = !a.isApprox(b, eigen_test::test_precision<typename A::Scalar>());
    eigen_test::record(line, passed, [&] { eigen_test::write_matrix(a); },
                       [&] { eigen_test::write_matrix(b); });
}

template<class A, class B>
void much_smaller(const A& a, const B& b, int line) {
    const bool passed = Eigen::internal::isMuchSmallerThan(a, b, eigen_test::test_precision<A>());
    eigen_test::record(line, passed, [&] { eigen_test::write_scalar(a); },
                       [&] { eigen_test::write_scalar(b); });
}
}

#define EIGEN_TEST_MAX_SIZE 320
#define STATIC_CHECK(COND) EIGEN_STATIC_ASSERT( (COND) , EIGEN_INTERNAL_ERROR_PLEASE_FILE_A_BUG_REPORT )
#define VERIFY(condition) ::lu_test::check(static_cast<bool>(condition), __LINE__)
#define VERIFY_IS_EQUAL(a,b) ::lu_test::equal((a), (b), __LINE__)
#define VERIFY_IS_NOT_APPROX(a,b) ::lu_test::not_approx((a), (b), __LINE__)
#define VERIFY_IS_MUCH_SMALLER_THAN(a,b) ::lu_test::much_smaller((a), (b), __LINE__)
#define VERIFY_RAISES_ASSERT(a) ::lu_test::verify_raises_assert([&] { static_cast<void>(a); }, __LINE__);
