// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2010 Hauke Heibel <hauke.heibel@gmail.com>
// Copyright (C) 2015 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain assertion, nested expressions and evaluation-type checks. DenseStorage temporary hooks were removed.
#include "support/support.hpp"

using namespace Eigen;

#line 26 "upstream/test/nesting_ops.cpp"
template <int N, typename ReferenceType, typename XprType>
bool verify_eval_type(const XprType &, const ReferenceType&)
{
  typedef typename internal::nested_eval<XprType,N>::type EvalType;
  return internal::is_same<typename internal::remove_all<EvalType>::type, typename internal::remove_all<ReferenceType>::type>::value;
}

template <typename MatrixType> void run_nesting_ops_1(const MatrixType& _m)
{
  typename internal::nested_eval<MatrixType,2>::type m(_m);

  // Make really sure that we are in debug mode!
  VERIFY_RAISES_ASSERT(eigen_assert(false));

  // The only intention of these tests is to ensure that this code does
  // not trigger any asserts or segmentation faults... more to come.
  VERIFY_IS_APPROX( (m.transpose() * m).diagonal().sum(), (m.transpose() * m).diagonal().sum() );
  VERIFY_IS_APPROX( (m.transpose() * m).diagonal().array().abs().sum(), (m.transpose() * m).diagonal().array().abs().sum() );

  VERIFY_IS_APPROX( (m.transpose() * m).array().abs().sum(), (m.transpose() * m).array().abs().sum() );
}

template <typename MatrixType> void run_nesting_ops_2(const MatrixType& _m)
{
  typedef typename MatrixType::Scalar Scalar;
  Index rows = _m.rows();
  Index cols = _m.cols();
  MatrixType m1 = MatrixType::Random(rows,cols);
  Matrix<Scalar,MatrixType::RowsAtCompileTime,MatrixType::ColsAtCompileTime,ColMajor> m2;

#line 69 "upstream/test/nesting_ops.cpp"
  {
    VERIFY( verify_eval_type<10>(m1, m1) );
    if(!NumTraits<Scalar>::IsComplex)
    {
      VERIFY( verify_eval_type<3>(2*m1, 2*m1) );
      VERIFY( verify_eval_type<4>(2*m1, m1) );
    }
    else
    {
      VERIFY( verify_eval_type<2>(2*m1, 2*m1) );
      VERIFY( verify_eval_type<3>(2*m1, m1) );
    }
    VERIFY( verify_eval_type<2>(m1+m1, m1+m1) );
    VERIFY( verify_eval_type<3>(m1+m1, m1) );
    VERIFY( verify_eval_type<1>(m1*m1.transpose(), m2) );
    VERIFY( verify_eval_type<1>(m1*(m1+m1).transpose(), m2) );
    VERIFY( verify_eval_type<2>(m1*m1.transpose(), m2) );
    VERIFY( verify_eval_type<1>(m1+m1*m1, m1) );

    VERIFY( verify_eval_type<1>(m1.template triangularView<Lower>().solve(m1), m1) );
    VERIFY( verify_eval_type<1>(m1+m1.template triangularView<Lower>().solve(m1), m1) );
  }
}

#line 1 "test_nesting_ops_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_dynamic_expression", [&] { run_nesting_ops_1(MatrixXf::Random(25,25)); });
        eigen_test::run("complex_dynamic_expression", [&] { run_nesting_ops_1(MatrixXcd::Random(25,25)); });
        eigen_test::run("float4_expression", [&] { run_nesting_ops_1(Matrix4f::Random()); });
        eigen_test::run("double2_expression", [&] { run_nesting_ops_1(Matrix2d::Random()); });
        Index s = internal::random<int>(1,EIGEN_TEST_MAX_SIZE);
        eigen_test::run("float_dynamic_type", [&] { run_nesting_ops_2(MatrixXf(s,s)); });
        eigen_test::run("complex_dynamic_type", [&] { run_nesting_ops_2(MatrixXcd(s,s)); });
        eigen_test::run("float4_type", [&] { run_nesting_ops_2(Matrix4f()); });
        eigen_test::run("double2_type", [&] { run_nesting_ops_2(Matrix2d()); });
    });
}
