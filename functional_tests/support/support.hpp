// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.


#pragma once
#include <cassert>
#include <complex>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <type_traits>

namespace eigen_test {
struct AssertionRaised {};
extern bool expecting_assertion;
[[noreturn]] void assert_failure(const char* condition);
void check(bool passed, int line);
int run_repeated(void (*test)());
int run_original(void (*test)());

enum class OriginalTest { determinant, inverse };
const char* original_case(OriginalTest source, int part, int line, int dimension);
}

// Keep the assertion behavior consistent in every test translation unit.
#define eigen_assert(condition) ((condition) ? static_cast<void>(0) : ::eigen_test::assert_failure(#condition))
#include <Eigen/Core>
// Upstream matrix comparisons used by VERIFY_IS_APPROX and related test macros.
#include "../../data/upstream/Eigen/src/Core/Fuzzy.h"

// Input generation only. Definitions copied from upstream Random.h.
namespace Eigen {
namespace internal {

template<typename Scalar> struct scalar_random_op {
  EIGEN_EMPTY_STRUCT_CTOR(scalar_random_op)
  inline const Scalar operator() () const { return random<Scalar>(); }
};

template<typename Scalar>
struct functor_traits<scalar_random_op<Scalar> >
{ enum { Cost = 5 * NumTraits<Scalar>::MulCost, PacketAccess = false, IsRepeatable = false }; };

} // end namespace internal

template<typename Derived>
inline const typename DenseBase<Derived>::RandomReturnType
DenseBase<Derived>::Random(Index rows, Index cols)
{
  return NullaryExpr(rows, cols, internal::scalar_random_op<Scalar>());
}

template<typename Derived>
EIGEN_DEVICE_FUNC inline Derived& DenseBase<Derived>::setRandom()
{
  return *this = Random(rows(), cols());
}

template<typename Derived>
inline const typename DenseBase<Derived>::RandomReturnType
DenseBase<Derived>::Random(Index size)
{
  return NullaryExpr(size, internal::scalar_random_op<Scalar>());
}

template<typename Derived>
inline const typename DenseBase<Derived>::RandomReturnType
DenseBase<Derived>::Random()
{
  return NullaryExpr(RowsAtCompileTime, ColsAtCompileTime, internal::scalar_random_op<Scalar>());
}

// [VERIFICATION] Upstream Random.h, input generation for the evaluator cases.
template<typename Derived>
EIGEN_STRONG_INLINE Derived&
PlainObjectBase<Derived>::setRandom(Index rows, Index cols)
{
  resize(rows, cols);
  return setRandom();
}

} // namespace Eigen

namespace eigen_test {
inline unsigned checks = 0;
inline unsigned failures = 0;
inline unsigned repeat = 0;
inline const char* suite = nullptr;

template<class Scalar>
constexpr typename Eigen::NumTraits<Scalar>::Real test_precision() {
    using Real = typename Eigen::NumTraits<Scalar>::Real;
    // [VERIFICATION] Integer maps use the upstream Fuzzy.h exact comparison.
    static_assert(std::is_integral_v<Real> || std::is_same_v<Real, float> || std::is_same_v<Real, double>);
    if constexpr (std::is_integral_v<Real>) return Real(0);
    else if constexpr (std::is_same_v<Real, float>) return 1e-3f;
    else return 1e-6;
}

template<class Scalar>
void write_scalar(const Scalar& value) {
    using Real = typename Eigen::NumTraits<Scalar>::Real;
    std::cout << std::setprecision(std::numeric_limits<Real>::max_digits10);
    if constexpr (Eigen::NumTraits<Scalar>::IsComplex) {
        std::cout << '(' << std::real(value) << ' ' << std::imag(value) << ')';
    } else {
        std::cout << value;
    }
}

template<class Expression>
void write_matrix(const Expression& expression) {
    const auto matrix = expression.eval();
    if (matrix.size() > 64) {
        std::cout << matrix.rows() << 'x' << matrix.cols();
        if constexpr (!std::is_integral_v<typename Expression::Scalar>) {
            std::cout << " norm=";
            // [VERIFICATION] Array expressions need a matrix view for the log norm.
            write_scalar(matrix.matrix().norm());
        }
        return;
    }
    std::cout << '[';
    for (Eigen::Index row = 0; row < matrix.rows(); ++row) {
        if (row != 0) std::cout << "; ";
        for (Eigen::Index col = 0; col < matrix.cols(); ++col) {
            if (col != 0) std::cout << ' ';
            write_scalar(matrix.coeff(row, col));
        }
    }
    std::cout << ']';
}

template<class Actual, class Expected>
void record(int upstream_line, bool passed, Actual actual, Expected expected) {
    std::cout << suite << ',' << repeat << ',' << upstream_line << ',';
    actual();
    std::cout << ',';
    expected();
    std::cout << ',' << (passed ? "PASS" : "FAIL") << '\n';
    std::cout.flush();  // Publish each completed comparison for the terminal progress counter.
    ++checks;
    failures += !passed;
}

template<class A, class B>
void verify(const A& actual, const B& expected, int upstream_line) {
    if constexpr (std::is_floating_point_v<A> || std::is_same_v<A, std::complex<float>>
                  || std::is_same_v<A, std::complex<double>>) {
        const bool passed = Eigen::internal::isApprox(actual, expected, test_precision<A>());
        record(upstream_line, passed,
               [&] { write_scalar(actual); }, [&] { write_scalar(expected); });
    } else {
        using Scalar = typename A::Scalar;
        const bool passed = actual.isApprox(expected, test_precision<Scalar>());
        record(upstream_line, passed,
               [&] { write_matrix(actual); }, [&] { write_matrix(expected); });
    }
}

template<class Test>
void run(const char* name, Test test) {
    suite = name;
    test();
}
}
#define VERIFY_IS_APPROX(a,b) ::eigen_test::verify((a),(b),__LINE__)

namespace eigen_test {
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

#ifdef EIGEN_TEST_HALF_SCALAR
// [VERIFICATION] Compare the original half values first. Only widen the logged values.
inline void equal(const Eigen::half& a, const Eigen::half& b, int line) {
    record(line, a == b, [&] { write_scalar(static_cast<float>(a)); },
           [&] { write_scalar(static_cast<float>(b)); });
}
#endif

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
    if constexpr (std::is_floating_point_v<A>) {
        // [VERIFICATION] Negate the same scalar comparison as upstream VERIFY_IS_NOT_APPROX.
        const bool passed = !Eigen::internal::isApprox(a, b, test_precision<A>());
        record(line, passed, [&] { write_scalar(a); }, [&] { write_scalar(b); });
    } else {
        const bool passed = !a.isApprox(b, eigen_test::test_precision<typename A::Scalar>());
        eigen_test::record(line, passed, [&] { eigen_test::write_matrix(a); },
                           [&] { eigen_test::write_matrix(b); });
    }
}

template<class A, class B>
void much_smaller(const A& a, const B& b, int line) {
    if constexpr (std::is_arithmetic_v<A> || std::is_same_v<A, std::complex<float>>
                  || std::is_same_v<A, std::complex<double>>) {
        const bool passed = Eigen::internal::isMuchSmallerThan(a, b, eigen_test::test_precision<A>());
        eigen_test::record(line, passed, [&] { eigen_test::write_scalar(a); },
                           [&] { eigen_test::write_scalar(b); });
    } else {
        // [VERIFICATION] Matrix/scalar comparison from upstream test/main.h.
        const bool passed = a.isMuchSmallerThan(b, test_precision<typename A::Scalar>());
        record(line, passed, [&] { write_matrix(a); }, [&] { write_scalar(b); });
    }
}
}

#define EIGEN_TEST_MAX_SIZE 320
#define STATIC_CHECK(COND) EIGEN_STATIC_ASSERT( (COND) , EIGEN_INTERNAL_ERROR_PLEASE_FILE_A_BUG_REPORT )
#define VERIFY(condition) ::eigen_test::check(static_cast<bool>(condition), __LINE__)
#define VERIFY_IS_EQUAL(a,b) ::eigen_test::equal((a), (b), __LINE__)
#define VERIFY_IS_NOT_APPROX(a,b) ::eigen_test::not_approx((a), (b), __LINE__)
#define VERIFY_IS_MUCH_SMALLER_THAN(a,b) ::eigen_test::much_smaller((a), (b), __LINE__)
#define VERIFY_RAISES_ASSERT(a) ::eigen_test::verify_raises_assert([&] { static_cast<void>(a); }, __LINE__);

#ifdef EIGEN_TEST_FIXED_INDEX_TYPES
// [VERIFICATION] Original Eigen test/main.h helper for test/symbolic_index.cpp.
// Copyright (C) 2006-2008 Benoit Jacob, 2008 Gael Guennebaud. MPL-2.0.
namespace Eigen {
template<typename T1,typename T2>
typename internal::enable_if<internal::is_same<T1,T2>::value,bool>::type
is_same_type(const T1&, const T2&)
{
  return true;
}
}
#endif

// Original helper from test/lu.cpp.
namespace Eigen {
template<typename MatrixType>
typename MatrixType::RealScalar matrix_l1_norm(const MatrixType& m) {
  return m.cwiseAbs().colwise().sum().maxCoeff();
}
}

#if defined(EIGEN_VERIFICATION_ORIGINAL_DETERMINANT) || defined(EIGEN_VERIFICATION_ORIGINAL_INVERSE) || defined(EIGEN_VERIFICATION_QR_RANK)
#include <Eigen/Dense>
using namespace Eigen;
#endif

#if defined(EIGEN_VERIFICATION_ORIGINAL_INVERSE) || defined(EIGEN_VERIFICATION_QR_RANK)
#include "../../data/upstream/Eigen/src/QR/HouseholderQR.h"

// Original input helper from test/main.h.
template<typename MatrixType>
void createRandomPIMatrixOfRank(Index desired_rank, Index rows, Index cols, MatrixType& m);
template<typename MatrixType>
void createRandomPIMatrixOfRank(Index desired_rank, Index rows, Index cols, MatrixType& m)
{
  typedef typename internal::traits<MatrixType>::Scalar Scalar;
  enum { Rows = MatrixType::RowsAtCompileTime, Cols = MatrixType::ColsAtCompileTime };

  typedef Matrix<Scalar, Dynamic, 1> VectorType;
  typedef Matrix<Scalar, Rows, Rows> MatrixAType;
  typedef Matrix<Scalar, Cols, Cols> MatrixBType;

  if(desired_rank == 0)
  {
    m.setZero(rows,cols);
    return;
  }

  if(desired_rank == 1)
  {
    // here we normalize the vectors to get a partial isometry
    m = VectorType::Random(rows).normalized() * VectorType::Random(cols).normalized().transpose();
    return;
  }

  MatrixAType a = MatrixAType::Random(rows,rows);
  MatrixType d = MatrixType::Identity(rows,cols);
  MatrixBType  b = MatrixBType::Random(cols,cols);

  // set the diagonal such that only desired_rank non-zero entries reamain
  const Index diag_size = (std::min)(d.rows(),d.cols());
  if(diag_size != desired_rank)
    d.diagonal().segment(desired_rank, diag_size-desired_rank) = VectorType::Zero(diag_size-desired_rank);

  HouseholderQR<MatrixAType> qra(a);
  HouseholderQR<MatrixBType> qrb(b);
  m = qra.householderQ() * d * qrb.householderQ();
}
#endif

#if defined(EIGEN_VERIFICATION_ORIGINAL_DETERMINANT) || defined(EIGEN_VERIFICATION_ORIGINAL_INVERSE)
inline constexpr int g_repeat = EIGEN_FUNCTIONAL_TEST_REPEATS;

// Provide the original test entry points and label their checks in the report.
#define EIGEN_DECLARE_TEST(name)                                                    \
    static void test_##name(eigen_test::OriginalTest source);                       \
    int main() {                                                                    \
        return eigen_test::run_original([] { test_##name(eigen_test::OriginalTest::name); }); \
    }                                                                               \
    static void test_##name(eigen_test::OriginalTest source)

#define EIGEN_RUN_ORIGINAL_SUBTEST(part, test)                                   \
    eigen_test::run(eigen_test::original_case(source, part, __LINE__, s), [&] { test; })

#define CALL_SUBTEST_1(test) do { \
    ++eigen_test::repeat; \
    EIGEN_RUN_ORIGINAL_SUBTEST(1, test); \
} while (false)
#define CALL_SUBTEST_2(test) EIGEN_RUN_ORIGINAL_SUBTEST(2, test)
#define CALL_SUBTEST_3(test) EIGEN_RUN_ORIGINAL_SUBTEST(3, test)
#define CALL_SUBTEST_4(test) EIGEN_RUN_ORIGINAL_SUBTEST(4, test)
#define CALL_SUBTEST_5(test) EIGEN_RUN_ORIGINAL_SUBTEST(5, test)
#define CALL_SUBTEST_6(test) EIGEN_RUN_ORIGINAL_SUBTEST(6, test)
#define CALL_SUBTEST_7(test) EIGEN_RUN_ORIGINAL_SUBTEST(7, test)
#define CALL_SUBTEST_8(test) EIGEN_RUN_ORIGINAL_SUBTEST(8, test)

#define TEST_SET_BUT_UNUSED_VARIABLE(value) static_cast<void>(value);
#endif
