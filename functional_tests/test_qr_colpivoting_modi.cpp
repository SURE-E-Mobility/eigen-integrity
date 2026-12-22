// [VERIFICATION] Selected cases from upstream test/qr_colpivoting.cpp.
// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
// Copyright (C) 2009 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Reuse the original rank-controlled input helper from inverse.
// HouseholderQR is only used to generate matrices. The QR under test is ColPiv.
#define EIGEN_VERIFICATION_QR_RANK
#include "support/support.hpp" // [VERIFICATION] Shared test support.
#include <Eigen/Dense>

using namespace Eigen;

#line 250 "upstream/test/qr_colpivoting.cpp"
template<typename MatrixType> void qr_invertible()
{
  using std::log;
  using std::abs;
  typedef typename NumTraits<typename MatrixType::Scalar>::Real RealScalar;
  typedef typename MatrixType::Scalar Scalar;

  int size = internal::random<int>(10,50);

  MatrixType m1(size, size), m2(size, size), m3(size, size);
  m1 = MatrixType::Random(size,size);

  if (internal::is_same<RealScalar,float>::value)
  {
    // let's build a matrix more stable to inverse
    MatrixType a = MatrixType::Random(size,size*2);
    m1 += a * a.adjoint();
  }

  ColPivHouseholderQR<MatrixType> qr(m1);
#line 273 "upstream/test/qr_colpivoting.cpp"
  // now construct a matrix with prescribed determinant
  m1.setZero();
  for(int i = 0; i < size; i++) m1(i,i) = internal::random<Scalar>();
  RealScalar absdet = abs(m1.diagonal().prod());
  m3 = qr.householderQ(); // get a unitary
  m1 = m3 * m1 * m3;
  qr.compute(m1);
  VERIFY_IS_APPROX(absdet, qr.absDeterminant());
  VERIFY_IS_APPROX(log(absdet), qr.logAbsDeterminant());
}

// [VERIFICATION] Keep only the rank checks here, excluding COD.
// [VERIFICATION] Use the upstream unitary predicate at the precision of the tested matrix.
#define VERIFY_IS_UNITARY(m) VERIFY((m).isUnitary(eigen_test::test_precision<Scalar>()))
#line 99 "upstream/test/qr_colpivoting.cpp"
template<typename MatrixType> void qr()
{
  using std::sqrt;

  STATIC_CHECK(( internal::is_same<typename ColPivHouseholderQR<MatrixType>::StorageIndex,int>::value ));

  Index rows = internal::random<Index>(2,EIGEN_TEST_MAX_SIZE), cols = internal::random<Index>(2,EIGEN_TEST_MAX_SIZE), cols2 = internal::random<Index>(2,EIGEN_TEST_MAX_SIZE);
  Index rank = internal::random<Index>(1, (std::min)(rows, cols)-1);

  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, MatrixType::RowsAtCompileTime> MatrixQType;
  MatrixType m1;
  createRandomPIMatrixOfRank(rank,rows,cols,m1);
  ColPivHouseholderQR<MatrixType> qr(m1);
  VERIFY_IS_EQUAL(rank, qr.rank());
  VERIFY_IS_EQUAL(cols - qr.rank(), qr.dimensionOfKernel());
  VERIFY(!qr.isInjective());
  VERIFY(!qr.isInvertible());
  VERIFY(!qr.isSurjective());
#line 120 "upstream/test/qr_colpivoting.cpp"
  MatrixQType q = qr.householderQ();
  VERIFY_IS_UNITARY(q);

  MatrixType r = qr.matrixQR().template triangularView<Upper>();
  MatrixType c = q * r * qr.colsPermutation().inverse();
  VERIFY_IS_APPROX(m1, c);
#line 147 "upstream/test/qr_colpivoting.cpp"
  {
    MatrixType m2, m3;
    Index size = rows;
    do {
      m1 = MatrixType::Random(size,size);
      qr.compute(m1);
    } while(!qr.isInvertible());
    MatrixType m1_inv = qr.inverse();
    m3 = m1 * MatrixType::Random(size,cols2);
    m2 = qr.solve(m3);
    VERIFY_IS_APPROX(m2, m1_inv*m3);
  }
}

#undef VERIFY_IS_UNITARY
#line 161 "upstream/test/qr_colpivoting.cpp"
template<typename MatrixType, int Cols2> void qr_fixedsize()
{
  using std::sqrt;
  using std::abs;
  enum { Rows = MatrixType::RowsAtCompileTime, Cols = MatrixType::ColsAtCompileTime };
  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;
  int rank = internal::random<int>(1, (std::min)(int(Rows), int(Cols))-1);
  Matrix<Scalar,Rows,Cols> m1;
  createRandomPIMatrixOfRank(rank,Rows,Cols,m1);
  ColPivHouseholderQR<Matrix<Scalar,Rows,Cols> > qr(m1);
  VERIFY_IS_EQUAL(rank, qr.rank());
  VERIFY_IS_EQUAL(Cols - qr.rank(), qr.dimensionOfKernel());
  VERIFY_IS_EQUAL(qr.isInjective(), (rank == Rows));
  VERIFY_IS_EQUAL(qr.isSurjective(), (rank == Cols));
  VERIFY_IS_EQUAL(qr.isInvertible(), (qr.isInjective() && qr.isSurjective()));
#line 178 "upstream/test/qr_colpivoting.cpp"
  Matrix<Scalar,Rows,Cols> r = qr.matrixQR().template triangularView<Upper>();
  Matrix<Scalar,Rows,Cols> c = qr.householderQ() * r * qr.colsPermutation().inverse();
  VERIFY_IS_APPROX(m1, c);
}

#line 284 "upstream/test/qr_colpivoting.cpp"
template<typename MatrixType> void qr_verify_assert()
{
  MatrixType tmp;

  ColPivHouseholderQR<MatrixType> qr;
  VERIFY_RAISES_ASSERT(qr.matrixQR())
  VERIFY_RAISES_ASSERT(qr.solve(tmp))
  VERIFY_RAISES_ASSERT(qr.transpose().solve(tmp))
  VERIFY_RAISES_ASSERT(qr.adjoint().solve(tmp))
  VERIFY_RAISES_ASSERT(qr.householderQ())
  VERIFY_RAISES_ASSERT(qr.dimensionOfKernel())
  VERIFY_RAISES_ASSERT(qr.isInjective())
  VERIFY_RAISES_ASSERT(qr.isSurjective())
  VERIFY_RAISES_ASSERT(qr.isInvertible())
  VERIFY_RAISES_ASSERT(qr.inverse())
  VERIFY_RAISES_ASSERT(qr.absDeterminant())
  VERIFY_RAISES_ASSERT(qr.logAbsDeterminant())
}

// [VERIFICATION] Reuse the original 10 x 20 constructor (364) for
// the reconstruction at 120-125. Use the public matrixQ/matrixR accessors.
static void preallocated_qr() {
    ColPivHouseholderQR<MatrixXf> qr(10, 20);
#line 364 "upstream/test/qr_colpivoting.cpp"
    VERIFY(qr.rows() == 10 && qr.cols() == 20);
    MatrixXf m1 = MatrixXf::Zero(10,20);
    for (Index i = 0; i < 10; ++i) {
        m1(i,i) = float(i+1);
        m1(i,19-i) = float(12-i);
        if (i > 0) m1(i,i-1) = -1.f;
    }
    qr.compute(m1);
#line 113 "upstream/test/qr_colpivoting.cpp"
    VERIFY(qr.info() == Success);
    MatrixXf q = qr.matrixQ();
    MatrixXf r = qr.matrixR().triangularView<Upper>();
    MatrixXf c = q * r * qr.colsPermutation().inverse();
#line 125 "upstream/test/qr_colpivoting.cpp"
    VERIFY_IS_APPROX(m1, c);
}

#line 1 "test_qr_colpivoting_modi.cpp (qr_threshold_and_transpose)"
// [VERIFICATION] Extend the upstream rank and solve checks to the matrix factory, threshold reset and transposed system.
static void qr_threshold_and_transpose() {
    MatrixXd m(3, 3);
    m << 4., 1., 0., 0., 2., 0., 0., 0., 0.125;
    auto qr = m.colPivHouseholderQr();
    qr.setThreshold(0.1);
#line 114 "upstream/test/qr_colpivoting.cpp"
    VERIFY_IS_EQUAL(qr.rank(), Index(2));
    qr.setThreshold(Default);
#line 115 "upstream/test/qr_colpivoting.cpp"
    VERIFY_IS_EQUAL(qr.dimensionOfKernel(), Index(0));
    MatrixXd expected(3, 2);
    expected << 2., 1., 4., 3., -1., 5.;
    const MatrixXd rhs = m.transpose() * expected;
    const MatrixXd solution = qr.transpose().solve(rhs);
#line 157 "upstream/test/qr_colpivoting.cpp"
    VERIFY_IS_APPROX(solution, expected);
}

#line 1 "test_qr_colpivoting_modi.cpp (driver)"
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("double_dynamic", [] { qr_invertible<MatrixXd>(); });
        eigen_test::run("double_dynamic_rank", [] { qr<MatrixXd>(); });
        eigen_test::run("double_6x2_rank", [] { qr_fixedsize<Matrix<double,6,2>, 3>(); });
        eigen_test::run("double_uninitialized", [] { qr_verify_assert<MatrixXd>(); });
        eigen_test::run("preallocated_wide_qr", [] { preallocated_qr(); });
        eigen_test::run("qr_threshold_and_transpose", [] { qr_threshold_and_transpose(); });
    });
}
