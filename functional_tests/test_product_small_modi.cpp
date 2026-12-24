// [VERIFICATION] Selected cases from upstream test/product_small.cpp.
// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2006-2008 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.


#include "support/support.hpp" // [VERIFICATION] Shared test support.

#include <Eigen/Dense> // [VERIFICATION] Use the product LU implementation for inverse().

using namespace Eigen;

#line 14 "upstream/test/product_small.cpp"
// regression test for bug 447
template<int>
void product1x1()
{
  Matrix<float,1,3> matAstatic;
  Matrix<float,3,1> matBstatic;
  matAstatic.setRandom();
  matBstatic.setRandom();
  VERIFY_IS_APPROX( (matAstatic * matBstatic).coeff(0,0), 
                    matAstatic.cwiseProduct(matBstatic.transpose()).sum() );

  MatrixXf matAdynamic(1,3);
  MatrixXf matBdynamic(3,1);
  matAdynamic.setRandom();
  matBdynamic.setRandom();
  VERIFY_IS_APPROX( (matAdynamic * matBdynamic).coeff(0,0), 
                    matAdynamic.cwiseProduct(matBdynamic.transpose()).sum() );
}

#line 59 "upstream/test/product_small.cpp"
void test_dynamic_bool()
{
  int rows = internal::random<int>(1,64);
  // [VERIFICATION] Select a 5x4 dynamic B from the upstream size range.
  // Keep random rows and values, and record all 20 comparisons at line 80.
  const int cols = 4;
  const int depth = 5;
#line 64 "upstream/test/product_small.cpp"

  typedef Matrix<bool,Dynamic,Dynamic> MatrixX;
  MatrixX A(rows,depth); A.setRandom();
  MatrixX B(depth,cols); B.setRandom();
  MatrixX C(rows,cols);  C.setRandom();
  MatrixX D(C);
  for(Index i=0;i<C.rows();++i)
    for(Index j=0;j<C.cols();++j)
      for(Index k=0;k<A.cols();++k)
       D.coeffRef(i,j) |= A.coeff(i,k) & B.coeff(k,j);
  C += A * B;
  VERIFY_IS_EQUAL(C, D);

  MatrixX E = B.transpose();
  for(Index i=0;i<B.rows();++i)
    for(Index j=0;j<B.cols();++j)
      VERIFY_IS_EQUAL(B(i,j), E(j,i));
}

#line 205 "upstream/test/product_small.cpp"
template<typename T,int N,int M,int K>
void test_linear_but_not_vectorizable()
{
  // Check tricky cases for which the result of the product is a vector and thus must exhibit the LinearBit flag,
  // but is not vectorizable along the linear dimension.
  Index n = N==Dynamic ? internal::random<Index>(1,32) : N;
  Index m = M==Dynamic ? internal::random<Index>(1,32) : M;
  Index k = K==Dynamic ? internal::random<Index>(1,32) : K;

  {
    Matrix<T,N,M+1> A; A.setRandom(n,m+1);
    Matrix<T,M*2,K> B; B.setRandom(m*2,k);
    Matrix<T,1,K> C;
    Matrix<T,1,K> R;

    C.noalias() = A.template topLeftCorner<1,M>() * (B.template topRows<M>()+B.template bottomRows<M>());
    R.noalias() = A.template topLeftCorner<1,M>() * (B.template topRows<M>()+B.template bottomRows<M>()).eval();
    VERIFY_IS_APPROX(C,R);
  }

  {
    Matrix<T,M+1,N,RowMajor> A; A.setRandom(m+1,n);
    Matrix<T,K,M*2,RowMajor> B; B.setRandom(k,m*2);
    Matrix<T,K,1> C;
    Matrix<T,K,1> R;

    C.noalias() = (B.template leftCols<M>()+B.template rightCols<M>())        * A.template topLeftCorner<M,1>();
    R.noalias() = (B.template leftCols<M>()+B.template rightCols<M>()).eval() * A.template topLeftCorner<M,1>();
    VERIFY_IS_APPROX(C,R);
  }
}

template<int Rows>
void bug_1311()
{
  Matrix< double, Rows, 2 > A;  A.setRandom();
  Vector2d b = Vector2d::Random() ;
  Matrix<double,Rows,1> res;
  res.noalias() = 1. * (A * b);
  VERIFY_IS_APPROX(res, A*b);
  res.noalias() = 1.*A * b;
  VERIFY_IS_APPROX(res, A*b);
  res.noalias() = (1.*A).lazyProduct(b);
  VERIFY_IS_APPROX(res, A*b);
  res.noalias() = (1.*A).lazyProduct(1.*b);
  VERIFY_IS_APPROX(res, A*b);
  res.noalias() = (A).lazyProduct(1.*b);
  VERIFY_IS_APPROX(res, A*b);
}

#line 255 "upstream/test/product_small.cpp"
template<int>
void product_small_regressions()
{
  {
    // test compilation of (outer_product) * vector
    Vector3f v = Vector3f::Random();
    VERIFY_IS_APPROX( (v * v.transpose()) * v, (v * v.transpose()).eval() * v);
  }

  {
    // regression test for pull-request #93
    Eigen::Matrix<double, 1, 1> A;  A.setRandom();
    Eigen::Matrix<double, 18, 1> B; B.setRandom();
    Eigen::Matrix<double, 1, 18> C; C.setRandom();
    VERIFY_IS_APPROX(B * A.inverse(), B * A.inverse()[0]);
    VERIFY_IS_APPROX(A.inverse() * C, A.inverse()[0] * C);
  }

  {
    Eigen::Matrix<double, 10, 10> A, B, C;
    A.setRandom();
    C = A;
    for(int k=0; k<79; ++k)
      C = C * A;
    B.noalias() = (((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)) * ((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)))
                * (((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)) * ((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)));
    VERIFY_IS_APPROX(B,C);
  }
}

#line 1 "test_product_small_modi.cpp (small_inner_products)"
// [VERIFICATION] Check scalar conversion, accumulation into a 1x1 matrix and linear lazy access.
static void small_inner_products() {
    RowVector3d left;
    Vector3d right;
    left << 2., -1., 3.;
    right << 4., 5., double(eigen_test::repeat);
    const double dot = 3.+3.*right(2);
    const double scalar = left * right;
#line 22 "upstream/test/product_small.cpp"
    VERIFY_IS_EQUAL(scalar,dot);
    Matrix<double,1,1> sum;
    sum(0,0) = 7.;
    sum.noalias() += left * right;
#line 29 "upstream/test/product_small.cpp"
    VERIFY_IS_EQUAL(sum(0,0),7.+dot);
    Matrix<double,2,3> m;
    m << 2., -1., 3., 1., 2., 0.;
    const auto lazy = m.lazyProduct(right);
#line 30 "upstream/test/product_small.cpp"
    VERIFY(lazy.coeff(0)==dot && lazy.coeff(1)==14.);
}

#line 1 "test_product_small_modi.cpp (driver)"
int main() {
    // [VERIFICATION] Keep the upstream regression outside the random input loop.
    return eigen_test::run_original([] {
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("float_product1x1", [] { product1x1<0>(); });
            eigen_test::run("dynamic_bool", [] { test_dynamic_bool(); });
            eigen_test::run("linear_2_dynamic", [] { test_linear_but_not_vectorizable<float,2,1,Dynamic>(); });
            eigen_test::run("linear_3_dynamic", [] { test_linear_but_not_vectorizable<float,3,1,Dynamic>(); });
            eigen_test::run("linear_2_16", [] { test_linear_but_not_vectorizable<float,2,1,16>(); });
            eigen_test::run("bug1311_rows_3", [] { bug_1311<3>(); });
            eigen_test::run("bug1311_rows_5", [] { bug_1311<5>(); });
        }
        eigen_test::repeat = 1;
        eigen_test::run("small_regressions", [] { product_small_regressions<0>(); });
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("small_inner_products", [] { small_inner_products(); });
        }
    });
}
