// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2006-2008 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Select the original transpose, adjoint and dot checks. Use the 3x3 double input for packet transposes on ARM64. Omit type-trait checks.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 67 "upstream/test/adjoint.cpp"
template<typename MatrixType> void adjoint(const MatrixType& m)
{
  /* this test covers the following files:
     Transpose.h Conjugate.h Dot.h
  */
  using std::abs;
  typedef typename MatrixType::Scalar Scalar;
  typedef typename NumTraits<Scalar>::Real RealScalar;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, 1> VectorType;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, MatrixType::RowsAtCompileTime> SquareMatrixType;
  const Index PacketSize = internal::packet_traits<Scalar>::size;

  Index rows = m.rows();
  Index cols = m.cols();

  MatrixType m1 = MatrixType::Random(rows, cols),
             m2 = MatrixType::Random(rows, cols),
             m3(rows, cols),
             square = SquareMatrixType::Random(rows, rows);
  VectorType v1 = VectorType::Random(rows),
             v2 = VectorType::Random(rows),
             v3 = VectorType::Random(rows),
             vzero = VectorType::Zero(rows);

  Scalar s1 = internal::random<Scalar>(),
         s2 = internal::random<Scalar>();

  // check basic compatibility of adjoint, transpose, conjugate
  VERIFY_IS_APPROX(m1.transpose().conjugate().adjoint(),    m1);
  VERIFY_IS_APPROX(m1.adjoint().conjugate().transpose(),    m1);

  // check multiplicative behavior
  VERIFY_IS_APPROX((m1.adjoint() * m2).adjoint(),           m2.adjoint() * m1);
  VERIFY_IS_APPROX((s1 * m1).adjoint(),                     numext::conj(s1) * m1.adjoint());

  // check basic properties of dot, squaredNorm
  VERIFY_IS_APPROX(numext::conj(v1.dot(v2)),               v2.dot(v1));
  VERIFY_IS_APPROX(numext::real(v1.dot(v1)),               v1.squaredNorm());

  // [VERIFICATION] Non-integer adjoint_specific checks for the original Matrix3d input.
  if constexpr (std::is_same_v<MatrixType, Matrix3d>) {
#line 37 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(v1.squaredNorm(),                v1.norm() * v1.norm());
    // check normalized() and normalize()
    VERIFY_IS_APPROX(v1, v1.norm() * v1.normalized());
    v3 = v1;
    v3.normalize();
    VERIFY_IS_APPROX(v1, v1.norm() * v3);
    VERIFY_IS_APPROX(v3, v1.normalized());
    VERIFY_IS_APPROX(v3.norm(), RealScalar(1));

    // check null inputs
    VERIFY_IS_APPROX((v1*0).normalized(), (v1*0));
#if (!EIGEN_ARCH_i386) || defined(EIGEN_VECTORIZE)
    RealScalar very_small = (std::numeric_limits<RealScalar>::min)();
    VERIFY( (v1*very_small).norm() == 0 );
    VERIFY_IS_APPROX((v1*very_small).normalized(), (v1*very_small));
    v3 = v1*very_small;
    v3.normalize();
    VERIFY_IS_APPROX(v3, (v1*very_small));
#endif
  }
  if constexpr (std::is_same_v<MatrixType, Matrix3d>) {
    using Vec = VectorType;
    using eigen_test::test_precision;
    RealScalar ref;
#line 58 "upstream/test/adjoint.cpp"
    ref = NumTraits<Scalar>::IsInteger ? 0 : (std::max)((std::max)(v1.norm(),v2.norm()),(std::max)((square * v2).norm(),(square.adjoint() * v1).norm()));
    VERIFY(internal::isMuchSmallerThan(abs(v1.dot(square * v2) - (square.adjoint() * v1).dot(v2)), ref, test_precision<Scalar>()));
#line 63 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(Vec::Random(v1.size()).normalized().norm(), RealScalar(1));
  }
#line 108 "upstream/test/adjoint.cpp"
  VERIFY_IS_MUCH_SMALLER_THAN(abs(vzero.dot(v1)),  static_cast<RealScalar>(1));

  // like in testBasicStuff, test operator() to check const-qualification
  Index r = internal::random<Index>(0, rows-1),
      c = internal::random<Index>(0, cols-1);
  VERIFY_IS_APPROX(m1.conjugate()(r,c), numext::conj(m1(r,c)));
  VERIFY_IS_APPROX(m1.adjoint()(c,r), numext::conj(m1(r,c)));

  // check inplace transpose
  m3 = m1;
  m3.transposeInPlace();
  VERIFY_IS_APPROX(m3,m1.transpose());
  m3.transposeInPlace();
  VERIFY_IS_APPROX(m3,m1);

  if constexpr (std::is_same_v<MatrixType, Matrix3d>) {
#line 123 "upstream/test/adjoint.cpp"
  if(PacketSize<m3.rows() && PacketSize<m3.cols())
  {
    m3 = m1;
    Index i = internal::random<Index>(0,m3.rows()-PacketSize);
    Index j = internal::random<Index>(0,m3.cols()-PacketSize);
    m3.template block<PacketSize,PacketSize>(i,j).transposeInPlace();
    VERIFY_IS_APPROX( (m3.template block<PacketSize,PacketSize>(i,j)), (m1.template block<PacketSize,PacketSize>(i,j).transpose()) );
    m3.template block<PacketSize,PacketSize>(i,j).transposeInPlace();
    VERIFY_IS_APPROX(m3,m1);
  }
  }
#line 134 "upstream/test/adjoint.cpp"
  // check inplace adjoint
  m3 = m1;
  m3.adjointInPlace();
  VERIFY_IS_APPROX(m3,m1.adjoint());
  m3.transposeInPlace();
  VERIFY_IS_APPROX(m3,m1.conjugate());

  if constexpr (NumTraits<Scalar>::IsComplex) {
#line 142 "upstream/test/adjoint.cpp"
  typedef Matrix<RealScalar, MatrixType::RowsAtCompileTime, 1> RealVectorType;
  RealVectorType rv1 = RealVectorType::Random(rows);
  VERIFY_IS_APPROX(v1.dot(rv1.template cast<Scalar>()), v1.dot(rv1));
  VERIFY_IS_APPROX(rv1.template cast<Scalar>().dot(v1), rv1.dot(v1));
  }
#line 149 "upstream/test/adjoint.cpp"
}

// [VERIFICATION] Original non-aliasing regression, lines 164-169.
// Initialise both matrices before reading them. Check the coefficients
// after each assignment instead of relying only on absence of an assertion.
static void adjoint_assignments() {
    MatrixXcf a(10,10), b(10,10);
    for (Index i = 0; i < a.size(); ++i) {
        a(i) = std::complex<float>(float(i % 7), float(i % 5) - 2);
        b(i) = std::complex<float>(float(i % 3) - 1, float(i % 11));
    }
    MatrixXcf expected = a;
    a.transpose() = a.transpose();
#line 164 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(a, expected);
    expected *= 2.f;
    a.transpose() += a.transpose();
#line 165 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(a, expected);
    expected = (expected * 2.f + b.transpose()).eval();
    a.transpose() += a.transpose() + b;
#line 166 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(a, expected);
    expected = expected.conjugate().eval();
    a.transpose() = a.adjoint();
#line 167 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(a, expected);
    expected = (expected + expected.conjugate()).eval();
    a.transpose() += a.adjoint();
#line 168 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(a, expected);
    expected = (expected + expected.conjugate() + b.transpose()).eval();
    a.transpose() += a.adjoint() + b;
#line 169 "upstream/test/adjoint.cpp"
    VERIFY_IS_APPROX(a, expected);
}

#line 1 "test_adjoint_modi.cpp (orthogonality_threshold)"
// [VERIFICATION] Use the dot product criterion on both sides of an explicit tolerance.
static void orthogonality_threshold() {
    Vector2d x, y;
    x << double(eigen_test::repeat), 0.;
    y << 0., 1.;
#line 19 "upstream/test/adjoint.cpp"
    VERIFY(x.isOrthogonal(y,1.e-4) && !x.isOrthogonal(x,1.e-4));
    y(0) = 0.00005;
#line 20 "upstream/test/adjoint.cpp"
    VERIFY(x.isOrthogonal(y,1.e-4));
    y(0) = 0.0002;
#line 23 "upstream/test/adjoint.cpp"
    VERIFY(!x.isOrthogonal(y,1.e-4));
}

#line 1 "test_adjoint_modi.cpp (square_transpose_tiles)"
// [VERIFICATION] Repeat the original in-place transpose on complete and partial NEON tiles.
static void square_transpose_tiles() {
    auto check = [](int n) {
        MatrixXf m(n,n);
        for (int i=0; i<n; ++i)
            for (int j=0; j<n; ++j) m(i,j) = float(i*n+j+eigen_test::repeat);
        const MatrixXf before = m;
        m.transposeInPlace();
        for (int i=0; i<n; ++i)
            for (int j=0; j<n; ++j)
                if (m(i,j) != before(j,i)) return false;
        return true;
    };
#line 118 "upstream/test/adjoint.cpp"
    VERIFY(check(8));
#line 120 "upstream/test/adjoint.cpp"
    VERIFY(check(9));
}

#line 1 "test_adjoint_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("double_3x3", [] { adjoint(Matrix3d()); });
        eigen_test::run("float_4x4", [] { adjoint(Matrix4f()); });
        eigen_test::run("complex_float_dynamic", [] { adjoint(MatrixXcf(internal::random<int>(1,EIGEN_TEST_MAX_SIZE/2), internal::random<int>(1,EIGEN_TEST_MAX_SIZE/2))); });
        eigen_test::run("complex_transpose_assignment", [] { adjoint_assignments(); });
        eigen_test::run("orthogonality_threshold", [] { orthogonality_threshold(); });
        eigen_test::run("square_transpose_tiles", [] { square_transpose_tiles(); });
    });
}
