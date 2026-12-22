// [VERIFICATION] Selected cases from upstream test/lu.cpp.
// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008-2009 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "support/support.hpp" // [VERIFICATION] Shared test support.
#include "../data/upstream/Eigen/src/Core/CwiseUnaryView.h"
#include "../data/upstream/Eigen/src/Core/Select.h"
#include <Eigen/Dense>
using namespace Eigen;

#include "../data/upstream/test/solverbase.h"

#ifdef EIGEN_FUNCTIONAL_LU_PREALLOCATED
#line 1 "test_lu_modi.cpp (lu_alias_reconstruction)"
// [VERIFICATION] Repeat the upstream reconstruction through MatrixBase::lu().
static void lu_alias_reconstruction() {
    MatrixXf m1 = MatrixXf::Identity(3,3);
    m1(0,0) = 0.f;
    m1(0,1) = 1.f;
    m1(1,0) = float(eigen_test::repeat + 1);
    const auto plu = m1.lu();
#line 168 "upstream/test/lu.cpp"
    VERIFY_IS_APPROX(m1, plu.reconstructedMatrix());
}

// [VERIFICATION] Expand lu.cpp:249 into a functional check of the
// preallocated solver, separate from the long dynamic LU runs.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("preallocated_partial_piv", [] {
            PartialPivLU<MatrixXf> plu(10);
#line 205 "upstream/test/lu.cpp"
            VERIFY_RAISES_ASSERT(plu.matrixLU());
            MatrixXf m1 = MatrixXf::Identity(10,10);
            m1(0,0) = 0.f;
            m1(0,1) = 1.f;
            m1(1,0) = float(eigen_test::repeat + 1);
            plu.compute(m1);
#line 168 "upstream/test/lu.cpp"
            VERIFY_IS_APPROX(m1, plu.reconstructedMatrix());
        });
        eigen_test::run("lu_alias_reconstruction", [] { lu_alias_reconstruction(); });
    });
}
#else
#line 155 "upstream/test/lu.cpp"
template<typename MatrixType> void lu_partial_piv(Index size = MatrixType::ColsAtCompileTime)
{
  /* this test covers the following files:
     PartialPivLU.h
  */
  typedef typename NumTraits<typename MatrixType::Scalar>::Real RealScalar;

  MatrixType m1(size, size), m2(size, size), m3(size, size);
  m1.setRandom();
  PartialPivLU<MatrixType> plu(m1);

  STATIC_CHECK(( internal::is_same<typename PartialPivLU<MatrixType>::StorageIndex,int>::value ));

  VERIFY_IS_APPROX(m1, plu.reconstructedMatrix());

  check_solverbase<MatrixType, MatrixType>(m1, plu, size, size, size);

  MatrixType m1_inverse = plu.inverse();
  m3 = MatrixType::Random(size,size);
  m2 = plu.solve(m3);
  VERIFY_IS_APPROX(m2, m1_inverse*m3);

  RealScalar rcond = (RealScalar(1) / matrix_l1_norm(m1)) / matrix_l1_norm(m1_inverse);
  const RealScalar rcond_est = plu.rcond();
  // Verify that the estimate is within a factor of 10 of the truth.
  VERIFY(rcond_est > rcond / 10 && rcond_est < rcond * 10);
}

#line 183 "upstream/test/lu.cpp"
template<typename MatrixType> void lu_verify_assert()
{
  MatrixType tmp;
#line 204 "upstream/test/lu.cpp"
  PartialPivLU<MatrixType> plu;
  VERIFY_RAISES_ASSERT(plu.matrixLU())
  VERIFY_RAISES_ASSERT(plu.permutationP())
  VERIFY_RAISES_ASSERT(plu.solve(tmp))
  VERIFY_RAISES_ASSERT(plu.transpose().solve(tmp))
  VERIFY_RAISES_ASSERT(plu.adjoint().solve(tmp))
  VERIFY_RAISES_ASSERT(plu.determinant())
  VERIFY_RAISES_ASSERT(plu.inverse())
}

#line 64 "test_lu_modi.cpp"
// [VERIFICATION] Supplemental entry point check, separate from upstream lu.cpp.
// Exercise the MatrixBase wrapper with a nonsingular input requiring a pivot.
// The fixed input leaves the upstream random sequence unchanged.
static void check_partial_piv_lu_entry() {
    Matrix2d m1;
    m1 << 0.0, 2.0, 3.0, 4.0;
    VERIFY_IS_APPROX(m1, m1.partialPivLu().reconstructedMatrix());
}

#line 1 "test_lu_modi.cpp (driver)"
// [VERIFICATION] Run the selected test cases and publish their observations.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("partial_piv_double_2x2", [] { lu_partial_piv<Matrix2d>(); });
        eigen_test::run("partial_piv_float_3x3", [] { lu_partial_piv<Matrix3f>(); });
        eigen_test::run("partial_piv_double_4x4", [] { lu_partial_piv<Matrix4d>(); });
        eigen_test::run("partial_piv_double_6x6", [] { lu_partial_piv<Matrix<double, 6, 6>>(); });
        eigen_test::run("partial_piv_double_dynamic", [] { lu_partial_piv<MatrixXd>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
        eigen_test::run("partial_piv_complex_double_dynamic", [] { lu_partial_piv<MatrixXcd>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
        eigen_test::run("uninitialized_partial_piv_float_3x3", [] { lu_verify_assert<Matrix3f>(); });
        eigen_test::run("uninitialized_partial_piv_double_dynamic", [] { lu_verify_assert<MatrixXd>(); });
        eigen_test::run("uninitialized_partial_piv_complex_double_dynamic", [] { lu_verify_assert<MatrixXcd>(); });
        eigen_test::run("supplemental_partial_piv_lu", [] { check_partial_piv_lu_entry(); });
    });
}
#endif  // EIGEN_FUNCTIONAL_LU_PREALLOCATED
