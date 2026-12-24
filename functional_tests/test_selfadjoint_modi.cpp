// This file is triangularView of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2010 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain the original real self-adjoint checks. The test-harness static assertion cases are omitted.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 16 "upstream/test/selfadjoint.cpp"
template<typename MatrixType> void selfadjoint(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;

  Index rows = m.rows();
  Index cols = m.cols();

  MatrixType m1 = MatrixType::Random(rows, cols),
             m2 = MatrixType::Random(rows, cols),
             m3(rows, cols),
             m4(rows, cols);

  m1.diagonal() = m1.diagonal().real().template cast<Scalar>();

  // check selfadjoint to dense
  m3 = m1.template selfadjointView<Upper>();
  VERIFY_IS_APPROX(MatrixType(m3.template triangularView<Upper>()), MatrixType(m1.template triangularView<Upper>()));
  VERIFY_IS_APPROX(m3, m3.adjoint());

  m3 = m1.template selfadjointView<Lower>();
  VERIFY_IS_APPROX(MatrixType(m3.template triangularView<Lower>()), MatrixType(m1.template triangularView<Lower>()));
  VERIFY_IS_APPROX(m3, m3.adjoint());

  m3 = m1.template selfadjointView<Upper>();
  m4 = m2;
  m4 += m1.template selfadjointView<Upper>();
  VERIFY_IS_APPROX(m4, m2+m3);

  m3 = m1.template selfadjointView<Lower>();
  m4 = m2;
  m4 -= m1.template selfadjointView<Lower>();
  VERIFY_IS_APPROX(m4, m2-m3);

#line 51 "upstream/test/selfadjoint.cpp"
}

#line 1 "test_selfadjoint_modi.cpp (upper_write_transpose)"
// [VERIFICATION] Keep the upper-triangle source distinct from the unused
// lower triangle. Check the mirrored entry after a write and a transpose.
static void upper_write_transpose() {
    Matrix2d m, expected;
    m << 1., 3., -9., 4.;
    auto upper = m.selfadjointView<Upper>();
    upper.coeffRef(0,1) = 7.;
    expected << 1., 7., 7., 4.;
#line 32 "upstream/test/selfadjoint.cpp"
    VERIFY(m(0,1) == 7. && m(1,0) == -9.);
#line 33 "upstream/test/selfadjoint.cpp"
    VERIFY_IS_APPROX(Matrix2d(upper.transpose()), expected);
}

#line 1 "test_selfadjoint_modi.cpp (scaled_selfadjoint)"
// [VERIFICATION] Read stored upper coefficients and apply a scalar before mirroring the upper triangle.
static void scaled_selfadjoint() {
    Matrix2d m;
    m << 2.,3.,-99.,-4.;
    const auto upper = m.selfadjointView<Upper>();
#line 32 "upstream/test/selfadjoint.cpp"
    VERIFY(upper.coeff(0,1)==3. && upper.coeff(1,1)==-4.);
    const double s = -double(eigen_test::repeat);
    Matrix2d expected;
    expected << 2.*s, 3.*s, 3.*s, -4.*s;
    const Matrix2d actual(s*upper);
#line 36 "upstream/test/selfadjoint.cpp"
    VERIFY_IS_APPROX(actual,expected);
}

#line 1 "test_selfadjoint_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_1x1", [] { selfadjoint(Matrix<float, 1, 1>()); });
        eigen_test::run("float_2x2", [] { selfadjoint(Matrix<float, 2, 2>()); });
        eigen_test::run("upper_write_transpose", [] { upper_write_transpose(); });
        eigen_test::run("scaled_selfadjoint", [] { scaled_selfadjoint(); });
    });
}
