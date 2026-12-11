// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Benoit Jacob <jacob.benoit.1@gmail.com>
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include <algorithm>
#include "lu_support.hpp"

using namespace Eigen;

#include "support/solverbase.h"
#include "support/upstream_helpers.hpp"
#include "test_partial_piv_modi.hpp"
#include "test_inverse_modi.hpp"
#include "test_inplace_modi.hpp"
#include "test_prec_inverse_modi.hpp"

#line 14 "upstream/test/determinant.cpp"
template<typename MatrixType> void determinant(const MatrixType& m)
{
  /* this test covers the following files:
     Determinant.h
  */
  Index size = m.rows();

  MatrixType m1(size, size), m2(size, size);
  m1.setRandom();
  m2.setRandom();
  typedef typename MatrixType::Scalar Scalar;
  Scalar x = internal::random<Scalar>();
  VERIFY_IS_APPROX(MatrixType::Identity(size, size).determinant(), Scalar(1));
  VERIFY_IS_APPROX((m1*m2).eval().determinant(), m1.determinant() * m2.determinant());
  if(size==1) return;
  Index i = internal::random<Index>(0, size-1);
  Index j;
  do {
    j = internal::random<Index>(0, size-1);
  } while(j==i);
  m2 = m1;
  m2.row(i).swap(m2.row(j));
  VERIFY_IS_APPROX(m2.determinant(), -m1.determinant());
  m2 = m1;
  m2.col(i).swap(m2.col(j));
  VERIFY_IS_APPROX(m2.determinant(), -m1.determinant());
  VERIFY_IS_APPROX(m2.determinant(), m2.transpose().determinant());
  VERIFY_IS_APPROX(numext::conj(m2.determinant()), m2.adjoint().determinant());
  m2 = m1;
  m2.row(i) += x*m2.row(j);
  VERIFY_IS_APPROX(m2.determinant(), m1.determinant());
  m2 = m1;
  m2.row(i) *= x;
  VERIFY_IS_APPROX(m2.determinant(), m1.determinant() * x);
  
  // check empty matrix
  VERIFY_IS_APPROX(m2.block(0,0,0,0).determinant(), Scalar(1));
}

#line 1 "test_determinant_modi.cpp (driver)"
int main() {
    std::srand(12345);
    std::cout << "matrix,repeat,upstream_line,actual,expected,result\n";
    for (eigen_test::repeat = 1; eigen_test::repeat <= 10; ++eigen_test::repeat) {
        eigen_test::run("float_1x1", [] { determinant(Matrix<float, 1, 1>()); });
        eigen_test::run("double_2x2", [] { determinant(Matrix<double, 2, 2>()); });
        eigen_test::run("double_3x3", [] { determinant(Matrix<double, 3, 3>()); });
        eigen_test::run("double_4x4", [] { determinant(Matrix<double, 4, 4>()); });
        eigen_test::run("complex_double_10x10", [] { determinant(Matrix<std::complex<double>, 10, 10>()); });
        eigen_test::run("double_dynamic_5x5", [] { determinant(MatrixXd(5, 5)); });
        eigen_test::run("double_dynamic_1x1", [] { determinant(MatrixXd(1, 1)); });
        eigen_test::run("partial_piv_double_2x2", [] { lu_partial_piv<Matrix2d>(); });
        eigen_test::run("partial_piv_float_3x3", [] { lu_partial_piv<Matrix3f>(); });
        eigen_test::run("partial_piv_double_4x4", [] { lu_partial_piv<Matrix4d>(); });
        eigen_test::run("partial_piv_double_6x6", [] { lu_partial_piv<Matrix<double, 6, 6>>(); });
        eigen_test::run("partial_piv_double_dynamic", [] { lu_partial_piv<MatrixXd>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
        eigen_test::run("partial_piv_complex_double_dynamic", [] { lu_partial_piv<MatrixXcd>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
        eigen_test::run("uninitialized_partial_piv_float_3x3", [] { lu_verify_assert<Matrix3f>(); });
        eigen_test::run("uninitialized_partial_piv_double_dynamic", [] { lu_verify_assert<MatrixXd>(); });
        eigen_test::run("uninitialized_partial_piv_complex_double_dynamic", [] { lu_verify_assert<MatrixXcd>(); });
        eigen_test::run("inverse_double_1x1", [] { inverse(Matrix<double,1,1>()); });
        eigen_test::run("inverse_double_2x2", [] { inverse(Matrix2d()); });
        eigen_test::run("inverse_float_3x3", [] { inverse(Matrix3f()); });
        eigen_test::run("inverse_float_4x4", [] { inverse(Matrix4f()); });
        eigen_test::run("inverse_float_4x4_dontalign", [] { inverse(Matrix<float,4,4,DontAlign>()); });
        eigen_test::run("inverse_double_4x4", [] { inverse(Matrix4d()); });
        eigen_test::run("inverse_double_4x4_dontalign", [] { inverse(Matrix<double,4,4,DontAlign>()); });
        eigen_test::run("inverse_complex_double_4x4", [] { inverse(Matrix4cd()); });
        eigen_test::run("inverse_float_dynamic", [] { int s = internal::random<int>(50,320); inverse(MatrixXf(s, s)); });
        eigen_test::run("inverse_complex_double_dynamic", [] { int s = internal::random<int>(25,100); inverse(MatrixXcd(s, s)); });
        eigen_test::run("inverse_float_dynamic_empty", [] { inverse(MatrixXf(0, 0)); });
        eigen_test::run("inverse_float_dynamic_1x1", [] { inverse(MatrixXf(1, 1)); });
        eigen_test::run("inverse_zero_rhs", [] { inverse_zerosized<float>(); });
        eigen_test::run("inplace_double_dynamic", [] { inplace<PartialPivLU<Ref<MatrixXd> >, MatrixXd>(true,false); });
        eigen_test::run("inplace_double_4x4", [] { inplace<PartialPivLU<Ref<Matrix4d> >, Matrix4d>(true,false); });
        eigen_test::run("inverse_permutation_float", [] { inverse_permutation_4x4<Matrix4f>(); });
        eigen_test::run("inverse_permutation_double_rowmajor", [] { inverse_permutation_4x4<Matrix<double,4,4,RowMajor>>(); });
        eigen_test::run("inverse_permutation_complex_float", [] { inverse_permutation_4x4<Matrix4cf>(); });
    }
    return eigen_test::failures == 0 ? 0 : 1;
}
