// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Use the standard container with the branch's Eigen::aligned_allocator.
// Keep upstream matrix cases only. Geometry types are absent from this product.
#include <vector>
#include "support/support.hpp"

using namespace Eigen;

#line 14 "upstream/test/stdvector.cpp"
template<typename MatrixType>
void check_stdvector_matrix(const MatrixType& m)
{
  Index rows = m.rows();
  Index cols = m.cols();
  MatrixType x = MatrixType::Random(rows,cols), y = MatrixType::Random(rows,cols);
  std::vector<MatrixType,Eigen::aligned_allocator<MatrixType> > v(10, MatrixType::Zero(rows,cols)), w(20, y);
  v[5] = x;
  w[6] = v[5];
  VERIFY_IS_APPROX(w[6], v[5]);
  v = w;
  for(int i = 0; i < 20; i++)
  {
    VERIFY_IS_APPROX(w[i], v[i]);
  }

  v.resize(21);
  v[20] = x;
  VERIFY_IS_APPROX(v[20], x);
  v.resize(22,y);
  VERIFY_IS_APPROX(v[21], y);
  v.push_back(x);
  VERIFY_IS_APPROX(v[22], x);
  VERIFY((internal::UIntPtr)&(v[22]) == (internal::UIntPtr)&(v[21]) + sizeof(MatrixType));

  // do a lot of push_back such that the vector gets internally resized
  // (with memory reallocation)
  MatrixType* ref = &w[0];
  for(int i=0; i<30 || ((ref==&w[0]) && i<300); ++i)
    v.push_back(w[i%w.size()]);
  for(unsigned int i=23; i<v.size(); ++i)
  {
    VERIFY(v[i]==w[(i-23)%w.size()]);
  }
}

#line 1 "test_stdvector_modi.cpp (driver)"
// [VERIFICATION] Register original calls in order, once each as in the upstream driver.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("Vector2f", [] { check_stdvector_matrix(Vector2f()); });
        eigen_test::run("Matrix3f", [] { check_stdvector_matrix(Matrix3f()); });
        eigen_test::run("Matrix3d", [] { check_stdvector_matrix(Matrix3d()); });
        eigen_test::run("Matrix2f", [] { check_stdvector_matrix(Matrix2f()); });
        eigen_test::run("Vector4f", [] { check_stdvector_matrix(Vector4f()); });
        eigen_test::run("Matrix4f", [] { check_stdvector_matrix(Matrix4f()); });
        eigen_test::run("Matrix4d", [] { check_stdvector_matrix(Matrix4d()); });
        eigen_test::run("MatrixXd", [] { check_stdvector_matrix(MatrixXd(1,1)); });
        eigen_test::run("VectorXd", [] { check_stdvector_matrix(VectorXd(20)); });
        eigen_test::run("RowVectorXf", [] { check_stdvector_matrix(RowVectorXf(20)); });
        eigen_test::run("MatrixXcf", [] { check_stdvector_matrix(MatrixXcf(10,10)); });
    });
}
