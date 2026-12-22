// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2006-2008 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain the original float and double construction checks. Invalid construction cases are omitted.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 13 "upstream/test/smallvectors.cpp"
template<typename Scalar> void smallVectors()
{
  typedef Matrix<Scalar, 1, 2> V2;
  typedef Matrix<Scalar, 3, 1> V3;
  typedef Matrix<Scalar, 1, 4> V4;

#line 19 "upstream/test/smallvectors.cpp"
  Scalar x1 = internal::random<Scalar>(),
         x2 = internal::random<Scalar>(),
         x3 = internal::random<Scalar>(),
         x4 = internal::random<Scalar>();
  V2 v2(x1, x2);
  V3 v3(x1, x2, x3);
  V4 v4(x1, x2, x3, x4);
  VERIFY_IS_APPROX(x1, v2.x());
  VERIFY_IS_APPROX(x1, v3.x());
  VERIFY_IS_APPROX(x1, v4.x());
  VERIFY_IS_APPROX(x2, v2.y());
  VERIFY_IS_APPROX(x2, v3.y());
  VERIFY_IS_APPROX(x2, v4.y());
  VERIFY_IS_APPROX(x3, v3.z());
  VERIFY_IS_APPROX(x3, v4.z());
  VERIFY_IS_APPROX(x4, v4.w());

#line 58 "upstream/test/smallvectors.cpp"
}

#line 1 "test_smallvectors_modi.cpp (const_basis_coordinates)"
// [VERIFICATION] Repeat upstream coordinate checks with const unit vectors and a row vector.
static void const_basis_coordinates() {
    const Vector4d x = Vector4d::UnitX();
    const Vector4d y = Vector4d::UnitY();
    const Vector4d z = Vector4d::UnitZ();
    const Vector4d w = Vector4d::UnitW();
    const RowVector4d v4(1., 2., 3., 4.);
#line 28 "upstream/test/smallvectors.cpp"
    VERIFY_IS_EQUAL(x.x(), 1.);
#line 29 "upstream/test/smallvectors.cpp"
    VERIFY_IS_EQUAL(y.y(), 1.);
#line 31 "upstream/test/smallvectors.cpp"
    VERIFY_IS_EQUAL(v4.y(), 2.);
#line 32 "upstream/test/smallvectors.cpp"
    VERIFY_IS_EQUAL(z.z(), 1.);
#line 33 "upstream/test/smallvectors.cpp"
    VERIFY_IS_EQUAL(v4.z(), 3.);
#line 34 "upstream/test/smallvectors.cpp"
    VERIFY(w.w() == 1. && v4.w() == 4. && (x + y + z + w).isOnes());
}

#line 1 "test_smallvectors_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_coordinates", [] { smallVectors<float>(); });
        eigen_test::run("double_coordinates", [] { smallVectors<double>(); });
        eigen_test::run("const_basis_coordinates", [] { const_basis_coordinates(); });
    });
}
