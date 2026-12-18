// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2006-2008 Benoit Jacob <jacob.benoit.1@gmail.com>
// Copyright (C) 2014 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain the original real matrix and vector arithmetic, including blocks.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 16 "upstream/test/linearstructure.cpp"
template<typename MatrixType> void linearStructure(const MatrixType& m)
{
  using std::abs;
  /* this test covers the following files:
     CwiseUnaryOp.h, CwiseBinaryOp.h, SelfCwiseBinaryOp.h
  */
  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;

  Index rows = m.rows();
  Index cols = m.cols();

  // this test relies a lot on Random.h, and there's not much more that we can do
  // to test it, hence I consider that we will have tested Random.h
  MatrixType m1 = MatrixType::Random(rows, cols),
             m2 = MatrixType::Random(rows, cols),
             m3(rows, cols);

  Scalar s1 = internal::random<Scalar>();
  while (abs(s1)<RealScalar(1e-3)) s1 = internal::random<Scalar>();

  Index r = internal::random<Index>(0, rows-1),
        c = internal::random<Index>(0, cols-1);

  VERIFY_IS_APPROX(-(-m1),                  m1);
  VERIFY_IS_APPROX(m1+m1,                   2*m1);
  VERIFY_IS_APPROX(m1+m2-m1,                m2);
  VERIFY_IS_APPROX(-m2+m1+m2,               m1);
  VERIFY_IS_APPROX(m1*s1,                   s1*m1);
  VERIFY_IS_APPROX((m1+m2)*s1,              s1*m1+s1*m2);
  VERIFY_IS_APPROX((-m1+m2)*s1,             -s1*m1+s1*m2);
  m3 = m2; m3 += m1;
  VERIFY_IS_APPROX(m3,                      m1+m2);
  m3 = m2; m3 -= m1;
  VERIFY_IS_APPROX(m3,                      m2-m1);
  m3 = m2; m3 *= s1;
  VERIFY_IS_APPROX(m3,                      s1*m2);
  if(!NumTraits<Scalar>::IsInteger)
  {
    m3 = m2; m3 /= s1;
    VERIFY_IS_APPROX(m3,                    m2/s1);
  }

  // again, test operator() to check const-qualification
  VERIFY_IS_APPROX((-m1)(r,c), -(m1(r,c)));
  VERIFY_IS_APPROX((m1-m2)(r,c), (m1(r,c))-(m2(r,c)));
  VERIFY_IS_APPROX((m1+m2)(r,c), (m1(r,c))+(m2(r,c)));
  VERIFY_IS_APPROX((s1*m1)(r,c), s1*(m1(r,c)));
  VERIFY_IS_APPROX((m1*s1)(r,c), (m1(r,c))*s1);
  if(!NumTraits<Scalar>::IsInteger)
    VERIFY_IS_APPROX((m1/s1)(r,c), (m1(r,c))/s1);

  // use .block to disable vectorization and compare to the vectorized version
  VERIFY_IS_APPROX(m1+m1.block(0,0,rows,cols), m1+m1);
  VERIFY_IS_APPROX(m1.cwiseProduct(m1.block(0,0,rows,cols)), m1.cwiseProduct(m1));
  VERIFY_IS_APPROX(m1 - m1.block(0,0,rows,cols), m1 - m1);
  VERIFY_IS_APPROX(m1.block(0,0,rows,cols) * s1, m1 * s1);
}

// [VERIFICATION] Keep the value comparisons. The upstream g_called probes require instrumented operators.
#line 76 "upstream/test/linearstructure.cpp"
template<typename MatrixType> void real_complex(DenseIndex rows = MatrixType::RowsAtCompileTime, DenseIndex cols = MatrixType::ColsAtCompileTime)
{
  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;

  RealScalar s = internal::random<RealScalar>();
  MatrixType m1 = MatrixType::Random(rows, cols);
#line 85 "upstream/test/linearstructure.cpp"
  VERIFY_IS_APPROX(s*m1, Scalar(s)*m1);
#line 89 "upstream/test/linearstructure.cpp"
  VERIFY_IS_APPROX(m1*s, m1*Scalar(s));
#line 93 "upstream/test/linearstructure.cpp"
  VERIFY_IS_APPROX(m1/s, m1/Scalar(s));
#line 97 "upstream/test/linearstructure.cpp"
  VERIFY_IS_APPROX(s+m1.array(), Scalar(s)+m1.array());
#line 101 "upstream/test/linearstructure.cpp"
  VERIFY_IS_APPROX(m1.array()+s, m1.array()+Scalar(s));
#line 105 "upstream/test/linearstructure.cpp"
  VERIFY_IS_APPROX(s-m1.array(), Scalar(s)-m1.array());
#line 109 "upstream/test/linearstructure.cpp"
  VERIFY_IS_APPROX(m1.array()-s, m1.array()-Scalar(s));
#line 111 "upstream/test/linearstructure.cpp"
}

#line 113 "upstream/test/linearstructure.cpp"
template<int>
void linearstructure_overflow()
{
  // make sure that /=scalar and /scalar do not overflow
  // rational: 1.0/4.94e-320 overflow, but m/4.94e-320 should not
  Matrix4d m2, m3;
  m3 = m2 =  Matrix4d::Random()*1e-20;
  m2 = m2 / 4.9e-320;
  VERIFY_IS_APPROX(m2.cwiseQuotient(m2), Matrix4d::Ones());
  m3 /= 4.9e-320;
  VERIFY_IS_APPROX(m3.cwiseQuotient(m3), Matrix4d::Ones());
}

#line 1 "test_linearstructure_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    // [VERIFICATION] Keep the upstream regression outside the random input loop.
    return eigen_test::run_original([] {
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("float_2x2", [] { linearStructure(Matrix2f()); });
            eigen_test::run("double_vector_3", [] { linearStructure(Vector3d()); });
            eigen_test::run("double_4x4", [] { linearStructure(Matrix4d()); });
            // [VERIFICATION] Original subtest 9, including the ArrayBase block product at line 70.
            eigen_test::run("array_float_dynamic", [] { linearStructure(ArrayXXf (internal::random<int>(1,EIGEN_TEST_MAX_SIZE), internal::random<int>(1,EIGEN_TEST_MAX_SIZE))); });
            eigen_test::run("complex_double_fixed", [] { real_complex<Matrix4cd>(); });
            eigen_test::run("complex_float_dynamic", [] { real_complex<MatrixXcf>(10,10); });
        }
        eigen_test::repeat = 1;
        eigen_test::run("tiny_divisor", [] { linearstructure_overflow<0>(); });
    });
}
