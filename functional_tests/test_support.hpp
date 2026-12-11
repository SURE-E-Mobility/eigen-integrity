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

// The reduced debug configuration leaves eigen_plain_assert undefined.
#ifndef eigen_assert
#define eigen_assert(condition) assert(condition)
#endif
#include <Eigen/Core>
// Upstream matrix comparisons used by VERIFY_IS_APPROX and related test macros.
#include "support/Fuzzy.h"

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

} // namespace Eigen

namespace eigen_test {
inline unsigned checks = 0;
inline unsigned failures = 0;
inline unsigned repeat = 0;
inline const char* suite = nullptr;

template<class Scalar>
constexpr typename Eigen::NumTraits<Scalar>::Real test_precision() {
    using Real = typename Eigen::NumTraits<Scalar>::Real;
    static_assert(std::is_same_v<Real, float> || std::is_same_v<Real, double>);
    if constexpr (std::is_same_v<Real, float>) return 1e-3f;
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
        std::cout << matrix.rows() << 'x' << matrix.cols() << " norm=";
        write_scalar(matrix.norm());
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
