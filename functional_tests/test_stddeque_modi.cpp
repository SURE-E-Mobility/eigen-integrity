// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Benoit Jacob <jacob.benoit.1@gmail.com>
// Copyright (C) 2010 Hauke Heibel <hauke.heibel@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Use the standard container with the branch's Eigen::aligned_allocator.
// Keep upstream matrix cases only. Geometry types are absent from this product.
#include <deque>
#include "support/support.hpp"

using namespace Eigen;

#line 15 "upstream/test/stddeque.cpp"
template<typename MatrixType>
void check_stddeque_matrix(const MatrixType& m)
{
  Index rows = m.rows();
  Index cols = m.cols();
  MatrixType x = MatrixType::Random(rows,cols), y = MatrixType::Random(rows,cols);
  std::deque<MatrixType,Eigen::aligned_allocator<MatrixType> > v(10, MatrixType::Zero(rows,cols)), w(20, y);
  v.front() = x;
  w.front() = w.back();
  VERIFY_IS_APPROX(w.front(), w.back());
  v = w;

  typename std::deque<MatrixType,Eigen::aligned_allocator<MatrixType> >::iterator vi = v.begin();
  typename std::deque<MatrixType,Eigen::aligned_allocator<MatrixType> >::iterator wi = w.begin();
  for(int i = 0; i < 20; i++)
  {
    VERIFY_IS_APPROX(*vi, *wi);
    ++vi;
    ++wi;
  }

  v.resize(21,MatrixType::Zero(rows,cols));
  v.back() = x;
  VERIFY_IS_APPROX(v.back(), x);
  v.resize(22,y);
  VERIFY_IS_APPROX(v.back(), y);
  v.push_back(x);
  VERIFY_IS_APPROX(v.back(), x);
}

#line 1 "test_stddeque_modi.cpp (driver)"
// [VERIFICATION] Register original calls in order, once each as in the upstream driver.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("Vector2f", [] { check_stddeque_matrix(Vector2f()); });
        eigen_test::run("Matrix3f", [] { check_stddeque_matrix(Matrix3f()); });
        eigen_test::run("Matrix3d", [] { check_stddeque_matrix(Matrix3d()); });
        eigen_test::run("Matrix2f", [] { check_stddeque_matrix(Matrix2f()); });
        eigen_test::run("Vector4f", [] { check_stddeque_matrix(Vector4f()); });
        eigen_test::run("Matrix4f", [] { check_stddeque_matrix(Matrix4f()); });
        eigen_test::run("Matrix4d", [] { check_stddeque_matrix(Matrix4d()); });
        eigen_test::run("MatrixXd", [] { check_stddeque_matrix(MatrixXd(1,1)); });
        eigen_test::run("VectorXd", [] { check_stddeque_matrix(VectorXd(20)); });
        eigen_test::run("RowVectorXf", [] { check_stddeque_matrix(RowVectorXf(20)); });
        eigen_test::run("MatrixXcf", [] { check_stddeque_matrix(MatrixXcf(10,10)); });
    });
}
