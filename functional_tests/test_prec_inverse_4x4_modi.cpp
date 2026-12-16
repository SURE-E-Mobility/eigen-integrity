// [VERIFICATION] Selected cases from upstream test/prec_inverse_4x4.cpp.
// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2009 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "support/support.hpp" // [VERIFICATION] Shared test support.
#include <Eigen/Dense>
#include <algorithm>

using namespace Eigen;

#line 13 "upstream/test/prec_inverse_4x4.cpp"

template<typename MatrixType> void inverse_permutation_4x4()
{
  typedef typename MatrixType::Scalar Scalar;
  Vector4i indices(0,1,2,3);
  for(int i = 0; i < 24; ++i)
  {
    MatrixType m = PermutationMatrix<4>(indices);
    MatrixType inv = m.inverse();
    double error = double( (m*inv-MatrixType::Identity()).norm() / NumTraits<Scalar>::epsilon() );
    EIGEN_DEBUG_VAR(error)
    VERIFY(error == 0.0);
    std::next_permutation(indices.data(),indices.data()+4);
  }
}

// [VERIFICATION] Only the independent 5x5 block case, without the FullPivLU loop.
template<typename MatrixType> void inverse_general_4x4_block()
{
  typedef typename MatrixType::Scalar Scalar;
#line 56 "upstream/test/prec_inverse_4x4.cpp"
  {
    int s = 5;//internal::random<int>(4,10);
    int i = 0;//internal::random<int>(0,s-4);
    int j = 0;//internal::random<int>(0,s-4);
    Matrix<Scalar,5,5> mat(s,s);
    mat.setRandom();
    MatrixType submat = mat.template block<4,4>(i,j);
    MatrixType mat_inv = mat.template block<4,4>(i,j).inverse();
    VERIFY_IS_APPROX(mat_inv, submat.inverse());
    mat.template block<4,4>(i,j) = submat.inverse();
    VERIFY_IS_APPROX(mat_inv, (mat.template block<4,4>(i,j)));
  }
}

#line 1 "test_prec_inverse_4x4_modi.cpp (driver)"
// [VERIFICATION] Run the selected test cases and publish their observations.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("inverse_permutation_float", [] { inverse_permutation_4x4<Matrix4f>(); });
        eigen_test::run("inverse_permutation_double_rowmajor", [] { inverse_permutation_4x4<Matrix<double,4,4,RowMajor>>(); });
        eigen_test::run("inverse_permutation_complex_float", [] { inverse_permutation_4x4<Matrix4cf>(); });
        eigen_test::run("double_block_4x4", [] { inverse_general_4x4_block<Matrix<double,4,4,ColMajor>>(); });
    });
}
