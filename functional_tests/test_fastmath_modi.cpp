// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2015 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep the three stages of the non-diagnostic path. Use normal SDK floating point flags and strict checks.
#ifdef __FAST_MATH__
#error "Product allFinite/hasNaN require normal floating-point semantics"
#endif
#include "support/support.hpp"

using namespace Eigen;

template<typename T>
void check_inf_nan()
{
#line 31 "upstream/test/fastmath.cpp"
  Matrix<T,Dynamic,1> m(10);
  m.setRandom();
  m(3) = std::numeric_limits<T>::quiet_NaN();

#line 46 "upstream/test/fastmath.cpp"
  VERIFY( !(numext::isfinite)(m(3)) );
  VERIFY( !(numext::isinf)(m(3)) );
  VERIFY(  (numext::isnan)(m(3)) );
  VERIFY( !m.allFinite() );
  VERIFY(  m.hasNaN() );
#line 52 "upstream/test/fastmath.cpp"
  T hidden_zero = (std::numeric_limits<T>::min)()*(std::numeric_limits<T>::min)();
  m(4) /= hidden_zero;
#line 65 "upstream/test/fastmath.cpp"
  VERIFY( !(numext::isfinite)(m(4)) );
  VERIFY(  (numext::isinf)(m(4)) );
  VERIFY( !(numext::isnan)(m(4)) );
  VERIFY( !m.allFinite() );
  VERIFY(  m.hasNaN() );
#line 71 "upstream/test/fastmath.cpp"
  m(3) = 0;
#line 83 "upstream/test/fastmath.cpp"
  VERIFY(  (numext::isfinite)(m(3)) );
  VERIFY( !(numext::isinf)(m(3)) );
  VERIFY( !(numext::isnan)(m(3)) );
  VERIFY( !m.allFinite() );
  VERIFY( !m.hasNaN() );
#line 89 "upstream/test/fastmath.cpp"
}

#line 1 "test_fastmath_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float", [&] { check_inf_nan<float>(); });
        eigen_test::run("double", [&] { check_inf_nan<double>(); });
        eigen_test::run("long_double", [&] { check_inf_nan<long double>(); });
    });
}
