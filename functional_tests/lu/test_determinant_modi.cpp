// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Benoit Jacob <jacob.benoit.1@gmail.com>
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "lu_support.hpp"

using namespace Eigen;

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
  [[maybe_unused]] Scalar x = internal::random<Scalar>();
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
}

#line 155 "upstream/test/lu.cpp"
template<typename MatrixType> void lu_partial_piv(Index size = MatrixType::ColsAtCompileTime)
{
  /* this test covers the following files:
     PartialPivLU.h
  */
#line 162 "upstream/test/lu.cpp"
  MatrixType m1(size, size);
  m1.setRandom();
  PartialPivLU<MatrixType> plu(m1);

  static_assert(internal::is_same<typename PartialPivLU<MatrixType>::StorageIndex,int>::value);

  VERIFY_IS_APPROX(m1, plu.reconstructedMatrix());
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
        eigen_test::run("partial_piv_double_2x2", [] { lu_partial_piv<Matrix2d>(); });
    }
    return eigen_test::failures == 0 ? 0 : 1;
}
