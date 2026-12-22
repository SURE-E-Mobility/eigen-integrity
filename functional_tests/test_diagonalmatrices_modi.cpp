// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2009 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain dense conversions and products with the diagonal on the left. The removed right-diagonal product is omitted.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 12 "upstream/test/diagonalmatrices.cpp"
template<typename MatrixType> void diagonalmatrices(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;
  enum { Rows = MatrixType::RowsAtCompileTime, Cols = MatrixType::ColsAtCompileTime };
  typedef Matrix<Scalar, Rows, 1> VectorType;
  typedef Matrix<Scalar, 1, Cols> RowVectorType;
  typedef Matrix<Scalar, Rows, Rows> SquareMatrixType;
  typedef Matrix<Scalar, Dynamic, Dynamic> DynMatrixType;
  typedef DiagonalMatrix<Scalar, Rows> LeftDiagonalMatrix;
  typedef DiagonalMatrix<Scalar, Cols> RightDiagonalMatrix;
  typedef Matrix<Scalar, Rows==Dynamic?Dynamic:2*Rows, Cols==Dynamic?Dynamic:2*Cols> BigMatrix;
  Index rows = m.rows();
  Index cols = m.cols();

  MatrixType m1 = MatrixType::Random(rows, cols),
             m2 = MatrixType::Random(rows, cols);
  VectorType v1 = VectorType::Random(rows),
             v2 = VectorType::Random(rows);
  RowVectorType rv1 = RowVectorType::Random(cols),
             rv2 = RowVectorType::Random(cols);

  LeftDiagonalMatrix ldm1(v1), ldm2(v2);
  RightDiagonalMatrix rdm1(rv1), rdm2(rv2);

  Scalar s1 = internal::random<Scalar>();

  SquareMatrixType sq_m1 (v1.asDiagonal());
  VERIFY_IS_APPROX(sq_m1, v1.asDiagonal().toDenseMatrix());
  sq_m1 = v1.asDiagonal();
  VERIFY_IS_APPROX(sq_m1, v1.asDiagonal().toDenseMatrix());
  SquareMatrixType sq_m2 = v1.asDiagonal();
  VERIFY_IS_APPROX(sq_m1, sq_m2);

  ldm1 = v1.asDiagonal();
  LeftDiagonalMatrix ldm3(v1);
  VERIFY_IS_APPROX(ldm1.diagonal(), ldm3.diagonal());
  LeftDiagonalMatrix ldm4 = v1.asDiagonal();
  VERIFY_IS_APPROX(ldm1.diagonal(), ldm4.diagonal());

  sq_m1.block(0,0,rows,rows) = ldm1;
  VERIFY_IS_APPROX(sq_m1, ldm1.toDenseMatrix());
  sq_m1.transpose() = ldm1;
  VERIFY_IS_APPROX(sq_m1, ldm1.toDenseMatrix());

  Index i = internal::random<Index>(0, rows-1);
  Index j = internal::random<Index>(0, cols-1);

  VERIFY_IS_APPROX( ((ldm1 * m1)(i,j))  , ldm1.diagonal()(i) * m1(i,j) );
  VERIFY_IS_APPROX( ((ldm1 * (m1+m2))(i,j))  , ldm1.diagonal()(i) * (m1+m2)(i,j) );

#line 62 "upstream/test/diagonalmatrices.cpp"
  VERIFY_IS_APPROX( ((v1.asDiagonal() * m1)(i,j))  , v1(i) * m1(i,j) );

#line 64 "upstream/test/diagonalmatrices.cpp"
  VERIFY_IS_APPROX( (((v1+v2).asDiagonal() * m1)(i,j))  , (v1+v2)(i) * m1(i,j) );
  VERIFY_IS_APPROX( (((v1+v2).asDiagonal() * (m1+m2))(i,j))  , (v1+v2)(i) * (m1+m2)(i,j) );

  // [VERIFICATION] Matrix3f only. Skip the unavailable matrix-times-diagonal overload.
  if constexpr (std::is_same_v<MatrixType, Matrix3f>) {
#line 69 "upstream/test/diagonalmatrices.cpp"
  if(rows>1)
  {
    DynMatrixType tmp = m1.topRows(rows/2), res;
#line 73 "upstream/test/diagonalmatrices.cpp"
    VERIFY_IS_APPROX( (res = v1.head(rows/2).asDiagonal()*m1.topRows(rows/2)), v1.head(rows/2).asDiagonal()*tmp );
  }

  BigMatrix big;
  big.setZero(2*rows, 2*cols);

  big.block(i,j,rows,cols) = m1;
  big.block(i,j,rows,cols) = v1.asDiagonal() * big.block(i,j,rows,cols);

  VERIFY_IS_APPROX((big.block(i,j,rows,cols)) , v1.asDiagonal() * m1 );
#line 90 "upstream/test/diagonalmatrices.cpp"
  VERIFY_IS_APPROX(LeftDiagonalMatrix(ldm1*s1).diagonal(), ldm1.diagonal() * s1);
  VERIFY_IS_APPROX(LeftDiagonalMatrix(s1*ldm1).diagonal(), s1 * ldm1.diagonal());
#line 97 "upstream/test/diagonalmatrices.cpp"
  sq_m1.setRandom();
  sq_m2 = sq_m1;
  VERIFY_IS_APPROX( (sq_m1 += (s1*v1).asDiagonal()), sq_m2 += (s1*v1).asDiagonal().toDenseMatrix() );
  VERIFY_IS_APPROX( (sq_m1 -= (s1*v1).asDiagonal()), sq_m2 -= (s1*v1).asDiagonal().toDenseMatrix() );
  VERIFY_IS_APPROX( (sq_m1 = (s1*v1).asDiagonal()), (s1*v1).asDiagonal().toDenseMatrix() );
#line 109 "upstream/test/diagonalmatrices.cpp"
  sq_m1 = v1.asDiagonal();
  sq_m2 = v2.asDiagonal();
  SquareMatrixType sq_m3 = v1.asDiagonal();
  VERIFY_IS_APPROX( sq_m3 = v1.asDiagonal() + v2.asDiagonal(), sq_m1 + sq_m2);
  VERIFY_IS_APPROX( sq_m3 = v1.asDiagonal() - v2.asDiagonal(), sq_m1 - sq_m2);
  VERIFY_IS_APPROX( sq_m3 = v1.asDiagonal() - 2*v2.asDiagonal() + v1.asDiagonal(), sq_m1 - 2*sq_m2 + sq_m1);
  }
#line 115 "upstream/test/diagonalmatrices.cpp"
}

#line 117 "upstream/test/diagonalmatrices.cpp"
template<typename MatrixType> void as_scalar_product(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, 1> VectorType;
  typedef Matrix<Scalar, Dynamic, Dynamic> DynMatrixType;
  typedef Matrix<Scalar, Dynamic, 1> DynVectorType;
  typedef Matrix<Scalar, 1, Dynamic> DynRowVectorType;

  Index rows = m.rows();
  Index depth = internal::random<Index>(1,EIGEN_TEST_MAX_SIZE);

  VectorType v1 = VectorType::Random(rows);
  DynVectorType     dv1  = DynVectorType::Random(depth);
  DynRowVectorType  drv1 = DynRowVectorType::Random(depth);
  DynMatrixType     dm1  = dv1;
  DynMatrixType     drm1 = drv1;

  Scalar s = v1(0);

  VERIFY_IS_APPROX( v1.asDiagonal() * drv1, s*drv1 );
#line 139 "upstream/test/diagonalmatrices.cpp"
  VERIFY_IS_APPROX( v1.asDiagonal() * drm1, s*drm1 );
#line 141 "upstream/test/diagonalmatrices.cpp"
}

template<int>
void bug987()
{
  Matrix3Xd points = Matrix3Xd::Random(3, 3);
  Vector2d diag = Vector2d::Random();
  Matrix2Xd tmp1 = points.topRows<2>(), res1, res2;
  VERIFY_IS_APPROX( res1 = diag.asDiagonal() * points.topRows<2>(), res2 = diag.asDiagonal() * tmp1 );
}

#line 1 "test_diagonalmatrices_modi.cpp (dynamic_diagonal_storage)"
// [VERIFICATION] Reuse the upstream diagonal and dense comparisons after resize, copy and reset.
static void dynamic_diagonal_storage() {
    using D = DiagonalMatrix<double, Dynamic>;
    D d(2);
    d.setZero();
#line 39 "upstream/test/diagonalmatrices.cpp"
    VERIFY_IS_APPROX(d.toDenseMatrix(), Matrix2d::Zero());
    d.setIdentity(3);
#line 41 "upstream/test/diagonalmatrices.cpp"
    VERIFY_IS_APPROX(d.toDenseMatrix(), Matrix3d::Identity());
    d.resize(4);
    d.setIdentity();
    D copy(4);
    copy = d;
#line 43 "upstream/test/diagonalmatrices.cpp"
    VERIFY_IS_APPROX(copy.toDenseMatrix(), Matrix4d::Identity());
    DiagonalBase<D>& base = copy;
    base.diagonal()(0) = 2.;
#line 47 "upstream/test/diagonalmatrices.cpp"
    VERIFY(copy.diagonal()(0) == 2. && d.diagonal()(0) == 1.);
    copy.setZero(2);
#line 49 "upstream/test/diagonalmatrices.cpp"
    VERIFY(copy.rows() == 2 && copy.diagonal().isZero());
    const DiagonalMatrix<double, 2> pair(2., 3.);
    Matrix2d dense = pair.toDenseMatrix();
#line 52 "upstream/test/diagonalmatrices.cpp"
    VERIFY(dense.isDiagonal() && dense(0,0) == 2. && dense(1,1) == 3.);
    dense(1,0) = 1.;
#line 54 "upstream/test/diagonalmatrices.cpp"
    VERIFY(!dense.isDiagonal());
}

#line 1 "test_diagonalmatrices_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_3x3", [] { diagonalmatrices(Matrix3f()); });
        eigen_test::run("double_3x3_row_major", [] { diagonalmatrices(Matrix<double,3,3,RowMajor>()); });
        eigen_test::run("double_4x4", [] { diagonalmatrices(Matrix4d()); });
        eigen_test::run("scalar_float_1x1", [] { as_scalar_product(MatrixXf(1,1)); });
        eigen_test::run("bug987_left", [] { bug987<0>(); });
        eigen_test::run("dynamic_diagonal_storage", [] { dynamic_diagonal_storage(); });
    });
}
