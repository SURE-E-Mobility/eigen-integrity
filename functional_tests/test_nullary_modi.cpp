// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2010-2011 Jitse Niesen <jitse@maths.leeds.ac.uk>
// Copyright (C) 2016 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain the one-time original matrix creation cases and selected LinSpaced checks.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 13 "upstream/test/nullary.cpp"
template<typename MatrixType>
bool equalsIdentity(const MatrixType& A)
{
  typedef typename MatrixType::Scalar Scalar;
  Scalar zero = static_cast<Scalar>(0);

  bool offDiagOK = true;
  for (Index i = 0; i < A.rows(); ++i) {
    for (Index j = i+1; j < A.cols(); ++j) {
      offDiagOK = offDiagOK && (A(i,j) == zero);
    }
  }
  for (Index i = 0; i < A.rows(); ++i) {
    for (Index j = 0; j < (std::min)(i, A.cols()); ++j) {
      offDiagOK = offDiagOK && (A(i,j) == zero);
    }
  }

  bool diagOK = (A.diagonal().array() == 1).all();
  return offDiagOK && diagOK;

}

#line 215 "upstream/test/nullary.cpp"
template<typename MatrixType>
void testMatrixType(const MatrixType& m)
{
  using std::abs;
  const Index rows = m.rows();
  const Index cols = m.cols();
  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;

  Scalar s1;
  do {
    s1 = internal::random<Scalar>();
  } while(abs(s1)<RealScalar(1e-5) && (!NumTraits<Scalar>::IsInteger));

  MatrixType A;
  A.setIdentity(rows, cols);
  VERIFY(equalsIdentity(A));
  VERIFY(equalsIdentity(MatrixType::Identity(rows, cols)));


  A = MatrixType::Constant(rows,cols,s1);
  Index i = internal::random<Index>(0,rows-1);
  Index j = internal::random<Index>(0,cols-1);
  VERIFY_IS_APPROX( MatrixType::Constant(rows,cols,s1)(i,j), s1 );
  VERIFY_IS_APPROX( MatrixType::Constant(rows,cols,s1).coeff(i,j), s1 );
  VERIFY_IS_APPROX( A(i,j), s1 );
}

#line 243 "upstream/test/nullary.cpp"
template<int>
void bug79()
{
  // Assignment of a RowVectorXd to a MatrixXd (regression test for bug #79).
  VERIFY( (MatrixXd(RowVectorXd::LinSpaced(3, 0, 1)) - RowVector3d(0, 0.5, 1)).norm() < std::numeric_limits<double>::epsilon() );
}

#line 63 "upstream/test/nullary.cpp"
template<typename VectorType>
void testVectorType(const VectorType& base)
{
  typedef typename VectorType::Scalar Scalar;
  typedef typename VectorType::RealScalar RealScalar;

  const Index size = base.size();

  Scalar high = internal::random<Scalar>(-500,500);
  Scalar low = (size == 1 ? high : internal::random<Scalar>(-500,500));
  if (numext::real(low)>numext::real(high)) std::swap(low,high);

  // check low==high
  if(internal::random<float>(0.f,1.f)<0.05f)
    low = high;
  // check abs(low) >> abs(high)
  else if(size>2 && std::numeric_limits<RealScalar>::max_exponent10>0 && internal::random<float>(0.f,1.f)<0.1f)
    low = -internal::random<Scalar>(1,2) * RealScalar(std::pow(RealScalar(10),std::numeric_limits<RealScalar>::max_exponent10/2));

#line 85 "upstream/test/nullary.cpp"
  VectorType m(base);
  m.setLinSpaced(size,low,high);
#line 132 "upstream/test/nullary.cpp"
  // check whether everything works with row and col major vectors
  Matrix<Scalar,Dynamic,1> row_vector(size);
  Matrix<Scalar,1,Dynamic> col_vector(size);
  row_vector.setLinSpaced(size,low,high);
  col_vector.setLinSpaced(size,low,high);
  // when using the extended precision (e.g., FPU) the relative error might exceed 1 bit
  // when computing the squared sum in isApprox, thus the 2x factor.
  VERIFY( row_vector.isApprox(col_vector.transpose(), RealScalar(2)*NumTraits<Scalar>::epsilon()));

  Matrix<Scalar,Dynamic,1> size_changer(size+50);
  size_changer.setLinSpaced(size,low,high);
  VERIFY( size_changer.size() == size );

  typedef Matrix<Scalar,1,1> ScalarMatrix;
  ScalarMatrix scalar;
  scalar.setLinSpaced(1,low,high);
  VERIFY_IS_APPROX( scalar, ScalarMatrix::Constant(high) );
  VERIFY_IS_APPROX( ScalarMatrix::LinSpaced(1,low,high), ScalarMatrix::Constant(high) );

  // regression test for bug 526 (linear vectorized transversal)
  if (size > 1 && (!NumTraits<Scalar>::IsInteger)) {
    m.tail(size-1).setLinSpaced(low, high);
    VERIFY_IS_APPROX(m(size-1), high);
  }

  // regression test for bug 1383 (LinSpaced with empty size/range)
  {
    Index n0 = VectorType::SizeAtCompileTime==Dynamic ? 0 : VectorType::SizeAtCompileTime;
    low = internal::random<Scalar>();
    m = VectorType::LinSpaced(n0,low,low-RealScalar(1));
    VERIFY(m.size()==n0);

    if(VectorType::SizeAtCompileTime==Dynamic)
    {
      VERIFY_IS_EQUAL(VectorType::LinSpaced(n0,0,Scalar(n0-1)).sum(),Scalar(0));
      VERIFY_IS_EQUAL(VectorType::LinSpaced(n0,low,low-RealScalar(1)).sum(),Scalar(0));
    }

    m.setLinSpaced(n0,0,Scalar(n0-1));
    VERIFY(m.size()==n0);
    m.setLinSpaced(n0,low,low-RealScalar(1));
    VERIFY(m.size()==n0);

#line 175 "upstream/test/nullary.cpp"
    // empty range only:
    VERIFY_IS_APPROX(VectorType::LinSpaced(size,low,low),VectorType::Constant(size,low));
    m.setLinSpaced(size,low,low);
    VERIFY_IS_APPROX(m,VectorType::Constant(size,low));
#line 194 "upstream/test/nullary.cpp"
  }

#line 196 "upstream/test/nullary.cpp"
  // test setUnit()
  if(m.size()>0)
  {
    for(Index k=0; k<10; ++k)
    {
      Index i = internal::random<Index>(0,m.size()-1);
      m.setUnit(i);
      VERIFY_IS_APPROX( m, VectorType::Unit(m.size(), i) );
    }
    if(VectorType::SizeAtCompileTime==Dynamic)
    {
      Index i = internal::random<Index>(0,2*m.size()-1);
      m.setUnit(2*m.size(),i);
      VERIFY_IS_APPROX( m, VectorType::Unit(m.size(),i) );
    }
  }
}

#line 250 "upstream/test/nullary.cpp"
template<int>
void bug1630()
{
  Array4d x4 = Array4d::LinSpaced(0.0, 1.0);
  Array3d x3(Array4d::LinSpaced(0.0, 1.0).head(3));
  VERIFY_IS_APPROX(x4.head(3), x3);
}

template<int>
void nullary_overflow()
{
  // Check possible overflow issue
  int n = 60000;
  ArrayXi a1(n), a2(n);
  a1.setLinSpaced(n, 0, n-1);
  for(int i=0; i<n; ++i)
    a2(i) = i;
  VERIFY_IS_APPROX(a1,a2);
}

template<int>
void nullary_internal_logic()
{
#line 289 "upstream/test/nullary.cpp"
  // Regression unit test for a weird MSVC bug.
  // Search "nullary_wrapper_workaround_msvc" in CoreEvaluators.h for the details.
  // See also traits<Ref>::match.
  {
    MatrixXf A = MatrixXf::Random(3,3);
    Ref<const MatrixXf> R = 2.0*A;
    VERIFY_IS_APPROX(R, A+A);

    Ref<const MatrixXf> R1 = MatrixXf::Random(3,3)+A;

    VectorXi V = VectorXi::Random(3);
    Ref<const VectorXi> R2 = VectorXi::LinSpaced(3,1,3)+V;
    VERIFY_IS_APPROX(R2, V+Vector3i(1,2,3));
#line 312 "upstream/test/nullary.cpp"
  }
}

// [VERIFICATION] Isolate the original integer-only tail. The selected 9..300 sizes and bounded start fit int.
template<typename VectorType>
void integer_linspaced(const VectorType& base)
{
#line 66 "upstream/test/nullary.cpp"
  typedef typename VectorType::Scalar Scalar;
#line 69 "upstream/test/nullary.cpp"
  const Index size = base.size();
    Scalar low = internal::random<Scalar>(-500,500);
#line 180 "upstream/test/nullary.cpp"
    if(NumTraits<Scalar>::IsInteger)
    {
      VERIFY_IS_APPROX( VectorType::LinSpaced(size,low,low+Scalar(size-1)), VectorType::LinSpaced(size,low+Scalar(size-1),low).reverse() );

      if(VectorType::SizeAtCompileTime==Dynamic)
      {
        // Check negative multiplicator path:
        for(Index k=1; k<5; ++k)
          VERIFY_IS_APPROX( VectorType::LinSpaced(size,low,low+Scalar((size-1)*k)), VectorType::LinSpaced(size,low+Scalar((size-1)*k),low).reverse() );
        // Check negative divisor path:
        for(Index k=1; k<5; ++k)
          VERIFY_IS_APPROX( VectorType::LinSpaced(size*k,low,low+Scalar(size-1)), VectorType::LinSpaced(size*k,low+Scalar(size-1),low).reverse() );
      }
    }
  }

#line 1 "test_nullary_modi.cpp (fixed_sequence_variants)"
// [VERIFICATION] Use the original evenly spaced reference for both sequential overloads and fixed-size NullaryExpr.
static void fixed_sequence_variants() {
    Vector4d expected;
    expected << -3., -1., 1., 3.;
    const Vector4d fixed = Vector4d::LinSpaced(Sequential, -3., 3.);
    const VectorXd dynamic = VectorXd::LinSpaced(Sequential, 4, -3., 3.);
#line 93 "upstream/test/nullary.cpp"
    VERIFY_IS_APPROX(fixed, expected);
#line 108 "upstream/test/nullary.cpp"
    VERIFY_IS_APPROX(dynamic, expected);
    const Vector4d by_index = Vector4d::NullaryExpr([](Index i) { return 2. * i - 3.; });
#line 112 "upstream/test/nullary.cpp"
    VERIFY_IS_APPROX(by_index, expected);
}

#line 1 "test_nullary_modi.cpp (packet_sequence_endpoints)"
// [VERIFICATION] The packet form of LinSpaced must agree with the
// original scalar sequence at both ends and for both index forms.
static void packet_sequence_endpoints() {
    using Op = internal::linspaced_op<float>;
    using Packet = internal::Packet4f;
    const internal::nullary_wrapper<float,Op,false,true,false> wrapper;
    const Op increasing(0.f, 7.f, 8), decreasing(7.f, 0.f, 8);
    EIGEN_ALIGN_MAX float first[4], last[4];
    internal::pstore(first, wrapper.packetOp<Packet>(decreasing, 0, 0));
    internal::pstore(last, wrapper.packetOp<Packet>(increasing, 4));
#line 93 "upstream/test/nullary.cpp"
    VERIFY(first[0]==7.f && first[1]==6.f && first[2]==5.f && first[3]==4.f);
#line 112 "upstream/test/nullary.cpp"
    VERIFY(last[0]==4.f && last[1]==5.f && last[2]==6.f && last[3]==7.f);
}

#line 1 "test_nullary_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("double_2x2", [] { testMatrixType(Matrix2d()); });
        eigen_test::run("complex_float_dynamic", [] { testMatrixType(MatrixXcf(internal::random<int>(1,300),internal::random<int>(1,300))); });
        eigen_test::run("float_dynamic", [] { testMatrixType(MatrixXf(internal::random<int>(1,300),internal::random<int>(1,300))); });
        eigen_test::run("row_vector_linspaced", [] { bug79<0>(); });
        // [VERIFICATION] Keep the one-shot driver for the matrix tests. The
        // upstream vector loop uses 10 repeats x 10. Select sizes >= 2 so
        // the tail is exercised every time. Lines 145-173 also cover 0 and 1.
        eigen_test::run("double_dynamic_linspaced", [] {
            for (int i = 0; i < 100; ++i)
                testVectorType(VectorXd(internal::random<int>(2,30000)));
        });
        eigen_test::run("fixed_array_head", [] { bug1630<0>(); });
        eigen_test::run("integer_large_range", [] { nullary_overflow<0>(); });
        eigen_test::run("nullary_ref", [] { nullary_internal_logic<0>(); });
        eigen_test::run("integer_linspaced_reverse", [] { integer_linspaced(VectorXi(internal::random<int>(9,300))); });
        eigen_test::run("fixed_sequence_variants", [] { fixed_sequence_variants(); });
        eigen_test::run("packet_sequence_endpoints", [] { packet_sequence_endpoints(); });
    });
}
