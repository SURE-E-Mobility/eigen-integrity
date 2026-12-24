// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Selected positive initialization checks. The reduced CommaInitializer destructor lacks the original throwing behavior for negative assertions.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 76 "upstream/test/commainitializer.cpp"
void test_basics() {
  Matrix3d m3;
  Matrix4d m4;

#line 86 "upstream/test/commainitializer.cpp"
  double data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  Matrix3d ref = Map<Matrix<double,3,3,RowMajor> >(data);

  m3 = Matrix3d::Random();
  m3 << 1, 2, 3, 4, 5, 6, 7, 8, 9;
  VERIFY_IS_APPROX(m3, ref );

  Vector3d vec[3];
  vec[0] << 1, 4, 7;
  vec[1] << 2, 5, 8;
  vec[2] << 3, 6, 9;
  m3 = Matrix3d::Random();
  m3 << vec[0], vec[1], vec[2];
  VERIFY_IS_APPROX(m3, ref);

  vec[0] << 1, 2, 3;
  vec[1] << 4, 5, 6;
  vec[2] << 7, 8, 9;
  m3 = Matrix3d::Random();
  m3 << vec[0].transpose(),
        4, 5, 6,
        vec[2].transpose();
  VERIFY_IS_APPROX(m3, ref);
}

// [VERIFICATION] Select two original block recursion inputs and omit the assertion-only branches.
#line 13 "upstream/test/commainitializer.cpp"
template<int M1, int M2, int N1, int N2>
void test_blocks()
{
  Matrix<int, M1+M2, N1+N2> m_fixed;
  MatrixXi m_dynamic(M1+M2, N1+N2);

  Matrix<int, M1, N1> mat11; mat11.setRandom();
  Matrix<int, M1, N2> mat12; mat12.setRandom();
  Matrix<int, M2, N1> mat21; mat21.setRandom();
  Matrix<int, M2, N2> mat22; mat22.setRandom();

  MatrixXi matx11 = mat11, matx12 = mat12, matx21 = mat21, matx22 = mat22;

  {
    VERIFY_IS_EQUAL((m_fixed << mat11, mat12, mat21, matx22).finished(), (m_dynamic << mat11, matx12, mat21, matx22).finished());
    VERIFY_IS_EQUAL((m_fixed.template topLeftCorner<M1,N1>()), mat11);
    VERIFY_IS_EQUAL((m_fixed.template topRightCorner<M1,N2>()), mat12);
    VERIFY_IS_EQUAL((m_fixed.template bottomLeftCorner<M2,N1>()), mat21);
    VERIFY_IS_EQUAL((m_fixed.template bottomRightCorner<M2,N2>()), mat22);
    VERIFY_IS_EQUAL((m_fixed << mat12, mat11, matx21, mat22).finished(), (m_dynamic << mat12, matx11, matx21, mat22).finished());
  }
  // [VERIFICATION] Retain only the original zero-width branch.
  if (N1 == 0)
#line 47 "upstream/test/commainitializer.cpp"
  {
    // allow insertion of zero-column blocks:
    VERIFY_IS_EQUAL((m_fixed << mat11, mat12, mat11, mat11, mat21, mat21, mat22).finished(), (m_dynamic << mat12, mat22).finished());
  }
#line 55 "upstream/test/commainitializer.cpp"
}

#line 1 "test_commainitializer_modi.cpp (resume_block_fill)"
// [VERIFICATION] Copy a partially filled initializer, then finish the same four-block layout.
static void resume_block_fill() {
    Matrix4d m;
    const Matrix2d a = Matrix2d::Constant(1.), b = Matrix2d::Constant(2.);
    const Matrix2d c = Matrix2d::Constant(3.), d = Matrix2d::Constant(4.);
    {
        auto first = (m << a);
        CommaInitializer<Matrix4d> rest(first);
        rest, b, c, d;
    }
    bool correct = true;
    for (int r=0; r<4; ++r)
        for (int col=0; col<4; ++col) correct &= m(r,col)==1+2*(r/2)+col/2;
#line 31 "upstream/test/commainitializer.cpp"
    VERIFY(correct);
}

#line 1 "test_commainitializer_modi.cpp (driver)"
// [VERIFICATION] Register the original calls and record their checks.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("matrix3d_values", [] { test_basics(); });
        eigen_test::run("blocks_2x2", [] { test_blocks<1,1,1,1>(); });
        eigen_test::run("blocks_zero_width", [] { test_blocks<1,1,0,1>(); });
        eigen_test::run("resume_block_fill", [] { resume_block_fill(); });
    });
}
