// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2011 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Select the original EIGEN_DONT_ALIGN real cases. The runner applies the setting to both translation units.
#include "support/support.hpp"
#include <Eigen/Dense>
#if !defined(EIGEN_DONT_ALIGN) || EIGEN_MAX_ALIGN_BYTES != 0
#error "Run dontalign with the dedicated build flags"
#endif

using namespace Eigen;

#line 19 "upstream/test/dontalign.cpp"
template<typename MatrixType>
void dontalign(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, 1> VectorType;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, MatrixType::RowsAtCompileTime> SquareMatrixType;

  Index rows = m.rows();
  Index cols = m.cols();

  MatrixType a = MatrixType::Random(rows,cols);
  SquareMatrixType square = SquareMatrixType::Random(rows,rows);
  VectorType v = VectorType::Random(rows);

  VERIFY_IS_APPROX(v, square * square.colPivHouseholderQr().solve(v));
  square = square.inverse().eval();
  a = square * a;
  square = square*square;
  v = square * v;
  v = a.adjoint() * v;
  VERIFY(square.determinant() != Scalar(0));
  // [VERIFICATION] Skip the unchecked read of uninitialized storage at lines 42-44.
#line 45 "upstream/test/dontalign.cpp"
}

#line 1 "test_dontalign_modi.cpp (driver)"
// [VERIFICATION] Record the selected upstream checks using the shared runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("double_3", [] { dontalign(Matrix3d()); });
        eigen_test::run("float_4", [] { dontalign(Matrix4f()); });
        eigen_test::run("float_32", [] { dontalign(Matrix<float, 32, 32>()); });
        eigen_test::run("double_dynamic_32", [] { dontalign(MatrixXd(32, 32)); });
    });
}
