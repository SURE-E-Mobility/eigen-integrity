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
#include <iomanip>
#include <iostream>
#include <limits>

// The reduced debug configuration leaves eigen_plain_assert undefined.
#define eigen_assert(condition) assert(condition)
#include <Eigen/Core>
#include <Eigen/src/LU/Determinant.h>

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

} // namespace Eigen

namespace lu_test {
inline unsigned checks = 0;
inline unsigned failures = 0;
inline const char* matrix_type;
inline unsigned repeat;

template<class T>
void verify(T actual, T expected, int upstream_line) {
    const T tolerance = sizeof(T) == sizeof(float) ? T(1e-3f) : T(1e-6);
    const bool passed = Eigen::internal::isApprox(actual, expected, tolerance);
    ++checks;
    if (!passed) ++failures;
    std::cout << matrix_type << ',' << repeat << ',' << upstream_line << ','
              << std::setprecision(std::numeric_limits<T>::max_digits10)
              << actual << ',' << expected << ',' << (passed ? "PASS" : "FAIL") << '\n';
}
}
#define VERIFY_IS_APPROX(a,b) ::lu_test::verify((a),(b),__LINE__)
