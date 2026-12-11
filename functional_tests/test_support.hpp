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
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <type_traits>

// The reduced debug configuration leaves eigen_plain_assert undefined.
#define eigen_assert(condition) assert(condition)
#include <Eigen/Core>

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
constexpr Scalar test_precision() {
    static_assert(std::is_same_v<Scalar, float> || std::is_same_v<Scalar, double>);
    if constexpr (std::is_same_v<Scalar, float>) return 1e-3f;
    else return 1e-6;
}

template<class Expression>
void write_matrix(const Expression& expression) {
    const auto matrix = expression.eval();
    std::cout << '[' << std::setprecision(std::numeric_limits<typename Expression::Scalar>::max_digits10);
    for (Eigen::Index row = 0; row < matrix.rows(); ++row) {
        if (row != 0) std::cout << "; ";
        for (Eigen::Index col = 0; col < matrix.cols(); ++col) {
            if (col != 0) std::cout << ' ';
            std::cout << matrix.coeff(row, col);
        }
    }
    std::cout << ']';
}

template<class A, class B>
void verify(const A& actual, const B& expected, int upstream_line) {
    std::cout << suite << ',' << repeat << ',' << upstream_line << ',';
    bool passed;
    if constexpr (std::is_floating_point_v<A>) {
        passed = Eigen::internal::isApprox(actual, expected, test_precision<A>());
        std::cout << std::setprecision(std::numeric_limits<A>::max_digits10)
                  << actual << ',' << expected;
    } else {
        using Scalar = typename A::Scalar;
        passed = actual.isApprox(expected, test_precision<Scalar>());
        write_matrix(actual);
        std::cout << ',';
        write_matrix(expected);
    }
    std::cout << ',' << (passed ? "PASS" : "FAIL") << '\n';
    ++checks;
    failures += !passed;
}

template<class Test>
void run(const char* name, Test test) {
    suite = name;
    test();
}
}
#define VERIFY_IS_APPROX(a,b) ::eigen_test::verify((a),(b),__LINE__)
