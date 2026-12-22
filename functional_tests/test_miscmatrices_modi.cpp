// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2006-2008 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep the selected upstream checks and their original line numbers.
#include "support/support.hpp"

using namespace Eigen;

#line 12 "upstream/test/miscmatrices.cpp"
template<typename MatrixType> void miscMatrices(const MatrixType& m)
{
  /* this test covers the following files:
     DiagonalMatrix.h Ones.h
  */
  typedef typename MatrixType::Scalar Scalar;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, 1> VectorType;
  Index rows = m.rows();
  Index cols = m.cols();

  Index r = internal::random<Index>(0, rows-1), r2 = internal::random<Index>(0, rows-1), c = internal::random<Index>(0, cols-1);
  // [VERIFICATION] The 1x1 call keeps the diagonal case. Select distinct
  // indices for Matrix4d to guarantee the original off-diagonal check.
  if (rows > 1 && r == r2) r2 = (r + 1) % rows;
#line 23 "upstream/test/miscmatrices.cpp"
  VERIFY_IS_APPROX(MatrixType::Ones(rows,cols)(r,c), static_cast<Scalar>(1));
  MatrixType m1 = MatrixType::Ones(rows,cols);
  VERIFY_IS_APPROX(m1(r,c), static_cast<Scalar>(1));
  VectorType v1 = VectorType::Random(rows);
  v1[0];
  Matrix<Scalar, MatrixType::RowsAtCompileTime, MatrixType::RowsAtCompileTime>
  square(v1.asDiagonal());
  if(r==r2) VERIFY_IS_APPROX(square(r,r2), v1[r]);
  else VERIFY_IS_MUCH_SMALLER_THAN(square(r,r2), static_cast<Scalar>(1));
  square = MatrixType::Zero(rows, rows);
  square.diagonal() = VectorType::Ones(rows);
  VERIFY_IS_APPROX(square, MatrixType::Identity(rows, rows));
}

#line 1 "test_miscmatrices_modi.cpp (ones_and_resized_storage)"
// [VERIFICATION] Exercise the original ones and identity checks after resizing either dimension.
static void ones_and_resized_storage() {
    MatrixXd m(2, 2);
    m.setConstant(NoChange, 3, 2.);
#line 23 "upstream/test/miscmatrices.cpp"
    VERIFY(m.rows() == 2 && m.cols() == 3 && m.isConstant(2.));
    m.setConstant(4, NoChange, 1.);
#line 25 "upstream/test/miscmatrices.cpp"
    VERIFY(m.rows() == 4 && m.cols() == 3 && m.isOnes());
    m.setZero(NoChange, 2);
    const bool zeroCols = m.rows() == 4 && m.cols() == 2 && m.isZero();
    m.setOnes(3, NoChange);
    const bool oneRows = m.rows() == 3 && m.cols() == 2 && m.isOnes();
    m.setZero(2, NoChange);
#line 31 "upstream/test/miscmatrices.cpp"
    VERIFY(zeroCols && m.rows() == 2 && m.cols() == 2 && m.isZero() && m(0,1) == 0.);
    m.setOnes(NoChange, 4);
#line 30 "upstream/test/miscmatrices.cpp"
    VERIFY(oneRows && m.rows() == 2 && m.cols() == 4 && m(1,1) == 1. && m.isOnes());
    VectorXd v;
    v.setConstant(4, 1.);
    MatrixXd square = MatrixXd::Zero(4, 4);
    square.diagonal() = v;
#line 34 "upstream/test/miscmatrices.cpp"
    VERIFY_IS_APPROX(square, MatrixXd::Identity(4, 4));
}

#line 1 "test_miscmatrices_modi.cpp (driver)"
// [VERIFICATION] Record each selected upstream call separately.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_1x1", [] { miscMatrices(Matrix<float, 1, 1>()); });
        eigen_test::run("double_4x4_off_diagonal", [] { miscMatrices(Matrix4d()); });
        eigen_test::run("ones_and_resized_storage", [] { ones_and_resized_storage(); });
    });
}
