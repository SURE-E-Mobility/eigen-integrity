// [VERIFICATION] Selected cases from upstream test/jacobi.cpp.
// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
// Copyright (C) 2009 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "support/support.hpp" // [VERIFICATION] Shared test support.
#include <Eigen/Jacobi>

using namespace Eigen;

#line 14 "upstream/test/jacobi.cpp"
template<typename MatrixType, typename JacobiScalar>
void jacobi(const MatrixType& m = MatrixType())
{
  Index rows = m.rows();
  Index cols = m.cols();

  enum {
    RowsAtCompileTime = MatrixType::RowsAtCompileTime,
    ColsAtCompileTime = MatrixType::ColsAtCompileTime
  };

  typedef Matrix<JacobiScalar, 2, 1> JacobiVector;

  const MatrixType a(MatrixType::Random(rows, cols));

  JacobiVector v = JacobiVector::Random().normalized();
  JacobiScalar c = v.x(), s = v.y();
  JacobiRotation<JacobiScalar> rot(c, s);

  {
    Index p = internal::random<Index>(0, rows-1);
    Index q;
    do {
      q = internal::random<Index>(0, rows-1);
    } while (q == p);

    MatrixType b = a;
    b.applyOnTheLeft(p, q, rot);
    VERIFY_IS_APPROX(b.row(p), c * a.row(p) + numext::conj(s) * a.row(q));
    VERIFY_IS_APPROX(b.row(q), -s * a.row(p) + numext::conj(c) * a.row(q));
  }

  {
    Index p = internal::random<Index>(0, cols-1);
    Index q;
    do {
      q = internal::random<Index>(0, cols-1);
    } while (q == p);

    MatrixType b = a;
    b.applyOnTheRight(p, q, rot);
    VERIFY_IS_APPROX(b.col(p), c * a.col(p) - s * a.col(q));
    VERIFY_IS_APPROX(b.col(q), numext::conj(s) * a.col(p) + numext::conj(c) * a.col(q));
  }
}

#line 1 "test_jacobi_modi.cpp (driver)"
int main() {
    return eigen_test::run_original([] {
        // [VERIFICATION] Preserve the previous random stream before the additional upstream cases.
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("float_3x3", [] { jacobi<Matrix3f, float>(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("double_4x4", [&] { jacobi<Matrix4d, double>(); });
            eigen_test::run("complex_float_4x4_real_rotation", [&] { jacobi<Matrix4cf, float>(); });
            eigen_test::run("complex_float_4x4_complex_rotation", [&] { jacobi<Matrix4cf, std::complex<float> >(); });
#line 68 "upstream/test/jacobi.cpp"
    int r = internal::random<int>(2, internal::random<int>(1,EIGEN_TEST_MAX_SIZE)/2),
        c = internal::random<int>(2, internal::random<int>(1,EIGEN_TEST_MAX_SIZE)/2);
            eigen_test::run("float_dynamic", [&] { jacobi<MatrixXf, float>(MatrixXf(r,c)); });
            eigen_test::run("complex_double_dynamic_real_rotation", [&] { jacobi<MatrixXcd, double>(MatrixXcd(r,c)); });
            eigen_test::run("complex_double_dynamic_complex_rotation", [&] { jacobi<MatrixXcd, std::complex<double> >(MatrixXcd(r,c)); });
            eigen_test::run("complex_float_dynamic_real_rotation", [&] { jacobi<MatrixXcf, float>(MatrixXcf(r,c)); });
            eigen_test::run("complex_float_dynamic_complex_rotation", [&] { jacobi<MatrixXcf, std::complex<float> >(MatrixXcf(r,c)); });
        }
    });
}
