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
#include <Eigen/Dense> // [VERIFICATION] The downsized tree exposes LU through Dense.

using namespace Eigen;

#line 13 "upstream/test/product_large.cpp"
template<typename T>
void test_aliasing()
{
  int rows = internal::random<int>(1,12);
  int cols = internal::random<int>(1,12);
  typedef Matrix<T,Dynamic,Dynamic> MatrixType;
  typedef Matrix<T,Dynamic,1> VectorType;
  VectorType x(cols); x.setRandom();
  VectorType z(x);
  VectorType y(rows); y.setZero();
  MatrixType A(rows,cols); A.setRandom();
  // CwiseBinaryOp
  VERIFY_IS_APPROX(x = y + A*x, A*z);     // OK because "y + A*x" is marked as "assume-aliasing"
  x = z;
  // CwiseUnaryOp
  VERIFY_IS_APPROX(x = T(1.)*(A*x), A*z); // OK because 1*(A*x) is replaced by (1*A*x) which is a Product<> expression
  x = z;
#line 32 "upstream/test/product_large.cpp"
}
#line 91 "upstream/test/product_large.cpp"
template<int>
void bug_1622() {
  typedef Matrix<double, 2, -1, 0, 2, -1> Mat2X;
  Mat2X x(2,2); x.setRandom();
  MatrixXd y(2,2); y.setRandom();
  const Mat2X K1 = x * y.inverse();
  const Matrix2d K2 = x * y.inverse();
  VERIFY_IS_APPROX(K1,K2);
}

// [VERIFICATION] Isolate the original cache settings from other repetitions.
template<int> void product_large_regressions()
{
  const std::ptrdiff_t old_l1 = l1CacheSize();
  const std::ptrdiff_t old_l2 = l2CacheSize();
  const std::ptrdiff_t old_l3 = l3CacheSize();
#line 46 "upstream/test/product_large.cpp"
  {
    // test deferred resizing in Matrix::operator=
    MatrixXf a = MatrixXf::Random(10,4), b = MatrixXf::Random(4,10), c = a;
    VERIFY_IS_APPROX((a = a * b), (c * b).eval());
  }
#line 52 "upstream/test/product_large.cpp"
  {
    // check the functions to setup blocking sizes compile and do not segfault
    // FIXME check they do what they are supposed to do !!
    std::ptrdiff_t l1 = internal::random<int>(10000,20000);
    std::ptrdiff_t l2 = internal::random<int>(100000,200000);
    std::ptrdiff_t l3 = internal::random<int>(1000000,2000000);
    setCpuCacheSizes(l1,l2,l3);
    VERIFY(l1==l1CacheSize());
    VERIFY(l2==l2CacheSize());
  }
#line 68 "upstream/test/product_large.cpp"
  {
    // test regression in row-vector by matrix (bad Map type)
    MatrixXf mat1(10,32); mat1.setRandom();
    MatrixXf mat2(32,32); mat2.setRandom();
    MatrixXf r1 = mat1.row(2)*mat2.transpose();
    VERIFY_IS_APPROX(r1, (mat1.row(2)*mat2.transpose()).eval());

    MatrixXf r2 = mat1.row(2)*mat2;
    VERIFY_IS_APPROX(r2, (mat1.row(2)*mat2).eval());
  }
  setCpuCacheSizes(old_l1,old_l2,old_l3);
}

// [VERIFICATION] Separate the original single power check from the repeated cache checks.
static void power_regression() {
#line 79 "upstream/test/product_large.cpp"
  {
    Eigen::MatrixXd A(10,10), B, C;
    A.setRandom();
    C = A;
    for(int k=0; k<79; ++k)
      C = C * A;
    B.noalias() = (((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)) * ((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)))
                * (((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)) * ((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A))*((A*A)*(A*A)));
    VERIFY_IS_APPROX(B,C);
  }
}

#line 1 "test_product_large_modi.cpp (driver)"
// [VERIFICATION] Record each selected upstream call separately.
int main() {
    // [VERIFICATION] Keep the upstream regression outside the random input loop.
    return eigen_test::run_original([] {
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("float_aliasing", [] { test_aliasing<float>(); });
            eigen_test::run("inverse_product_1622", [] { bug_1622<1>(); });
            eigen_test::run("cache_sizes", [] { product_large_regressions<0>(); });
        }
        eigen_test::repeat = 1;
        eigen_test::run("dynamic_power", [] { power_regression(); });
    });
}
