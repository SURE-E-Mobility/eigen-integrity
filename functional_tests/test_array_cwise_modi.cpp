// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008-2009 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep the selected upstream checks and their original line numbers.
#include "support/support.hpp"
#include "../data/upstream/Eigen/src/Core/Select.h" // [VERIFICATION] Prepare inputs and reference results only.
#include "../data/upstream/Eigen/src/Core/GlobalFunctions.h" // [VERIFICATION] Upstream reference expressions only.
using eigen_test::test_precision;

using namespace Eigen;

#line 85 "upstream/test/array_cwise.cpp"
template<typename ArrayType> void array(const ArrayType& m)
{
  typedef typename ArrayType::Scalar Scalar;
  typedef typename ArrayType::RealScalar RealScalar;
  typedef Array<Scalar, ArrayType::RowsAtCompileTime, 1> ColVectorType;
  typedef Array<Scalar, 1, ArrayType::ColsAtCompileTime> RowVectorType;

  Index rows = m.rows();
  Index cols = m.cols();

  ArrayType m1 = ArrayType::Random(rows, cols),
             m2 = ArrayType::Random(rows, cols),
             m3(rows, cols);
  ArrayType m4 = m1; // copy constructor
  VERIFY_IS_APPROX(m1, m4);

  ColVectorType cv1 = ColVectorType::Random(rows);
  RowVectorType rv1 = RowVectorType::Random(cols);

  Scalar  s1 = internal::random<Scalar>(),
          s2 = internal::random<Scalar>();

  // scalar addition
  VERIFY_IS_APPROX(m1 + s1, s1 + m1);
  VERIFY_IS_APPROX(m1 + s1, ArrayType::Constant(rows,cols,s1) + m1);
  VERIFY_IS_APPROX(s1 - m1, (-m1)+s1 );
  VERIFY_IS_APPROX(m1 - s1, m1 - ArrayType::Constant(rows,cols,s1));
  VERIFY_IS_APPROX(s1 - m1, ArrayType::Constant(rows,cols,s1) - m1);
  VERIFY_IS_APPROX((m1*Scalar(2)) - s2, (m1+m1) - ArrayType::Constant(rows,cols,s2) );
#line 114 "upstream/test/array_cwise.cpp"
  m3 = m1;
  m3 += s2;
  VERIFY_IS_APPROX(m3, m1 + s2);
  m3 = m1;
  m3 -= s1;
  VERIFY_IS_APPROX(m3, m1 - s1);
#line 121 "upstream/test/array_cwise.cpp"
  // scalar operators via Maps
  m3 = m1;
  ArrayType::Map(m1.data(), m1.rows(), m1.cols()) -= ArrayType::Map(m2.data(), m2.rows(), m2.cols());
  VERIFY_IS_APPROX(m1, m3 - m2);

  m3 = m1;
  ArrayType::Map(m1.data(), m1.rows(), m1.cols()) += ArrayType::Map(m2.data(), m2.rows(), m2.cols());
  VERIFY_IS_APPROX(m1, m3 + m2);

  m3 = m1;
  ArrayType::Map(m1.data(), m1.rows(), m1.cols()) *= ArrayType::Map(m2.data(), m2.rows(), m2.cols());
  VERIFY_IS_APPROX(m1, m3 * m2);
  // [VERIFICATION] Use the original 2x2 array for reductions and scalar initialization.
  if constexpr (std::is_same_v<ArrayType, Array22f>) {
#line 134 "upstream/test/array_cwise.cpp"
  m3 = m1;
  m2 = ArrayType::Random(rows,cols);
  m2 = (m2==0).select(1,m2);
  ArrayType::Map(m1.data(), m1.rows(), m1.cols()) /= ArrayType::Map(m2.data(), m2.rows(), m2.cols());
  VERIFY_IS_APPROX(m1, m3 / m2);
#line 140 "upstream/test/array_cwise.cpp"
  // reductions
  VERIFY_IS_APPROX(m1.abs().colwise().sum().sum(), m1.abs().sum());
  VERIFY_IS_APPROX(m1.abs().rowwise().sum().sum(), m1.abs().sum());
  using std::abs;
  VERIFY_IS_MUCH_SMALLER_THAN(abs(m1.colwise().sum().sum() - m1.sum()), m1.abs().sum());
  VERIFY_IS_MUCH_SMALLER_THAN(abs(m1.rowwise().sum().sum() - m1.sum()), m1.abs().sum());
#line 146 "upstream/test/array_cwise.cpp"
  if (!internal::isMuchSmallerThan(abs(m1.sum() - (m1+m2).sum()), m1.abs().sum(), test_precision<Scalar>()))
      VERIFY_IS_NOT_APPROX(((m1+m2).rowwise().sum()).sum(), m1.sum());
#line 148 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.colwise().sum(), m1.colwise().redux(internal::scalar_sum_op<Scalar,Scalar>()));

  // vector-wise ops
  m3 = m1;
  VERIFY_IS_APPROX(m3.colwise() += cv1, m1.colwise() + cv1);
  m3 = m1;
  VERIFY_IS_APPROX(m3.colwise() -= cv1, m1.colwise() - cv1);
  m3 = m1;
  VERIFY_IS_APPROX(m3.rowwise() += rv1, m1.rowwise() + rv1);
  m3 = m1;
  VERIFY_IS_APPROX(m3.rowwise() -= rv1, m1.rowwise() - rv1);

  // Conversion from scalar
  VERIFY_IS_APPROX((m3 = s1), ArrayType::Constant(rows,cols,s1));
  VERIFY_IS_APPROX((m3 = 1),  ArrayType::Constant(rows,cols,1));
  VERIFY_IS_APPROX((m3.topLeftCorner(rows,cols) = 1),  ArrayType::Constant(rows,cols,1));
  typedef Array<Scalar,
                ArrayType::RowsAtCompileTime==Dynamic?2:ArrayType::RowsAtCompileTime,
                ArrayType::ColsAtCompileTime==Dynamic?2:ArrayType::ColsAtCompileTime,
                ArrayType::Options> FixedArrayType;
  {
    FixedArrayType f1(s1);
    VERIFY_IS_APPROX(f1, FixedArrayType::Constant(s1));
    FixedArrayType f2(numext::real(s1));
    VERIFY_IS_APPROX(f2, FixedArrayType::Constant(numext::real(s1)));
    FixedArrayType f3((int)100*numext::real(s1));
    VERIFY_IS_APPROX(f3, FixedArrayType::Constant((int)100*numext::real(s1)));
    f1.setRandom();
    FixedArrayType f4(f1.data());
    VERIFY_IS_APPROX(f4, f1);
  }
  #if EIGEN_HAS_CXX11
  {
    FixedArrayType f1{s1};
    VERIFY_IS_APPROX(f1, FixedArrayType::Constant(s1));
    FixedArrayType f2{numext::real(s1)};
    VERIFY_IS_APPROX(f2, FixedArrayType::Constant(numext::real(s1)));
    FixedArrayType f3{(int)100*numext::real(s1)};
    VERIFY_IS_APPROX(f3, FixedArrayType::Constant((int)100*numext::real(s1)));
    f1.setRandom();
    FixedArrayType f4{f1.data()};
    VERIFY_IS_APPROX(f4, f1);
  }
  #endif
  }
// [VERIFICATION] Only member pow overloads exist on the product branch.
#line 194 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.pow(2), m1.square());
#line 196 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.pow(3), m1.cube());
#line 198 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX((-m1).pow(3), -m1.cube());
#line 200 "upstream/test/array_cwise.cpp"
  ArrayType exponents = ArrayType::Constant(rows, cols, RealScalar(2));
#line 202 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.pow(exponents), m1.square());
#line 210 "upstream/test/array_cwise.cpp"
  typedef Array<Scalar, Dynamic, 1> OneDArrayType;
  {
    OneDArrayType o1(rows);
    VERIFY(o1.size()==rows);
    OneDArrayType o2(static_cast<int>(rows));
    VERIFY(o2.size()==rows);
  }
  #if EIGEN_HAS_CXX11
  {
    OneDArrayType o1{rows};
    VERIFY(o1.size()==rows);
    OneDArrayType o4{int(rows)};
    VERIFY(o4.size()==rows);
  }
  #endif
  // Check possible conflicts with 2D ctor
  typedef Array<Scalar, Dynamic, Dynamic> TwoDArrayType;
  typedef Array<Scalar, 2, 1> ArrayType2;
  {
    TwoDArrayType o1(rows,cols);
    VERIFY(o1.rows()==rows);
    VERIFY(o1.cols()==cols);
    TwoDArrayType o2(static_cast<int>(rows),static_cast<int>(cols));
    VERIFY(o2.rows()==rows);
    VERIFY(o2.cols()==cols);

    ArrayType2 o3(rows,cols);
    VERIFY(o3(0)==Scalar(rows) && o3(1)==Scalar(cols));
    ArrayType2 o4(static_cast<int>(rows),static_cast<int>(cols));
    VERIFY(o4(0)==Scalar(rows) && o4(1)==Scalar(cols));
  }
  #if EIGEN_HAS_CXX11
  {
    TwoDArrayType o1{rows,cols};
    VERIFY(o1.rows()==rows);
    VERIFY(o1.cols()==cols);
    TwoDArrayType o2{int(rows),int(cols)};
    VERIFY(o2.rows()==rows);
    VERIFY(o2.cols()==cols);

    ArrayType2 o3{rows,cols};
    VERIFY(o3(0)==Scalar(rows) && o3(1)==Scalar(cols));
    ArrayType2 o4{int(rows),int(cols)};
    VERIFY(o4(0)==Scalar(rows) && o4(1)==Scalar(cols));
  }
  #endif
#line 256 "upstream/test/array_cwise.cpp"
}

#line 258 "upstream/test/array_cwise.cpp"
template<typename ArrayType> void comparisons(const ArrayType& m)
{
  using std::abs;
  typedef typename ArrayType::Scalar Scalar;
  typedef typename NumTraits<Scalar>::Real RealScalar;

  Index rows = m.rows();
  Index cols = m.cols();

  Index r = internal::random<Index>(0, rows-1),
        c = internal::random<Index>(0, cols-1);

  ArrayType m1 = ArrayType::Random(rows, cols),
            m2 = ArrayType::Random(rows, cols),
            m3(rows, cols);
  // [VERIFICATION] The unused m4 and its select() belong to later checks.
#line 277 "upstream/test/array_cwise.cpp"
  VERIFY(((m1 + Scalar(1)) > m1).all());
  VERIFY(((m1 - Scalar(1)) < m1).all());
  if (rows*cols>1)
  {
    m3 = m1;
    m3(r,c) += 1;
    VERIFY(! (m1 < m3).all() );
    VERIFY(! (m1 > m3).all() );
  }
  VERIFY(!(m1 > m2 && m1 < m2).any());
  VERIFY((m1 <= m2 || m1 >= m2).all());
  if constexpr (std::is_same_v<ArrayType,Array22f>) {
#line 289 "upstream/test/array_cwise.cpp"
  // comparisons array to scalar
  VERIFY( (m1 != (m1(r,c)+1) ).any() );
  VERIFY( (m1 >  (m1(r,c)-1) ).any() );
  VERIFY( (m1 <  (m1(r,c)+1) ).any() );
  VERIFY( (m1 ==  m1(r,c)    ).any() );

  // comparisons scalar to array
  VERIFY( ( (m1(r,c)+1) != m1).any() );
  VERIFY( ( (m1(r,c)-1) <  m1).any() );
  VERIFY( ( (m1(r,c)+1) >  m1).any() );
  VERIFY( (  m1(r,c)    == m1).any() );
// [VERIFICATION] Select.h only supplies the reference side.
#line 302 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX( (m1<m2).select(m1,m2), m1.cwiseMin(m2) );
  VERIFY_IS_APPROX( (m1>m2).select(m1,m2), m1.cwiseMax(m2) );
#line 304 "upstream/test/array_cwise.cpp"
  Scalar mid = (m1.cwiseAbs().minCoeff() + m1.cwiseAbs().maxCoeff())/Scalar(2);
  for (int j=0; j<cols; ++j)
  for (int i=0; i<rows; ++i)
    m3(i,j) = abs(m1(i,j))<mid ? 0 : m1(i,j);
  VERIFY_IS_APPROX( (m1.abs()<ArrayType::Constant(rows,cols,mid))
                        .select(ArrayType::Zero(rows,cols),m1), m3);
  // shorter versions:
  VERIFY_IS_APPROX( (m1.abs()<ArrayType::Constant(rows,cols,mid))
                        .select(0,m1), m3);
  VERIFY_IS_APPROX( (m1.abs()>=ArrayType::Constant(rows,cols,mid))
                        .select(m1,0), m3);
  // even shorter version:
  VERIFY_IS_APPROX( (m1.abs()<mid).select(0,m1), m3);
#line 318 "upstream/test/array_cwise.cpp"
  // count
  VERIFY(((m1.abs()+1)>RealScalar(0.1)).count() == rows*cols);

  // and/or
  VERIFY( (m1<RealScalar(0) && m1>RealScalar(0)).count() == 0);
  VERIFY( (m1<RealScalar(0) || m1>=RealScalar(0)).count() == rows*cols);
  RealScalar a = m1.abs().mean();
  VERIFY( (m1<-a || m1>a).count() == (m1.abs()>a).count());

  typedef Array<Index, Dynamic, 1> ArrayOfIndices;

  // TODO allows colwise/rowwise for array
  VERIFY_IS_APPROX(((m1.abs()+1)>RealScalar(0.1)).colwise().count(), ArrayOfIndices::Constant(cols,rows).transpose());
  VERIFY_IS_APPROX(((m1.abs()+1)>RealScalar(0.1)).rowwise().count(), ArrayOfIndices::Constant(rows, cols));
  }
}

#line 334 "upstream/test/array_cwise.cpp"
template<typename ArrayType> void array_real(const ArrayType& m)
{
  using std::abs;
  using std::sqrt;
  typedef typename ArrayType::Scalar Scalar;
  typedef typename NumTraits<Scalar>::Real RealScalar;

  Index rows = m.rows();
  Index cols = m.cols();

#line 344 "upstream/test/array_cwise.cpp"
  ArrayType m1 = ArrayType::Random(rows, cols),
            m2 = ArrayType::Random(rows, cols),
            m3(rows, cols),
            m4 = m1;
#line 349 "upstream/test/array_cwise.cpp"
  m4 = (m4.abs()==Scalar(0)).select(Scalar(1),m4);
#line 351 "upstream/test/array_cwise.cpp"
  Scalar  s1 = internal::random<Scalar>();
  // [VERIFICATION] Original array members compared with upstream free functions.
#line 354 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.sin(), sin(m1));
  VERIFY_IS_APPROX(m1.cos(), cos(m1));
  VERIFY_IS_APPROX(m1.tan(), tan(m1));
  VERIFY_IS_APPROX(m1.asin(), asin(m1));
  VERIFY_IS_APPROX(m1.acos(), acos(m1));
  VERIFY_IS_APPROX(m1.atan(), atan(m1));
  VERIFY_IS_APPROX(m1.sinh(), sinh(m1));
  VERIFY_IS_APPROX(m1.cosh(), cosh(m1));
  VERIFY_IS_APPROX(m1.tanh(), tanh(m1));
#if EIGEN_HAS_CXX11_MATH
  VERIFY_IS_APPROX(m1.tanh().atanh(), atanh(tanh(m1)));
  VERIFY_IS_APPROX(m1.sinh().asinh(), asinh(sinh(m1)));
  VERIFY_IS_APPROX(m1.cosh().acosh(), acosh(cosh(m1)));
#endif
  VERIFY_IS_APPROX(m1.logistic(), logistic(m1));

  VERIFY_IS_APPROX(m1.arg(), arg(m1));
  VERIFY_IS_APPROX(m1.round(), round(m1));
  VERIFY_IS_APPROX(m1.rint(), rint(m1));
  VERIFY_IS_APPROX(m1.floor(), floor(m1));
  VERIFY_IS_APPROX(m1.ceil(), ceil(m1));
  VERIFY((m1.isNaN() == (Eigen::isnan)(m1)).all());
  VERIFY((m1.isInf() == (Eigen::isinf)(m1)).all());
  VERIFY((m1.isFinite() == (Eigen::isfinite)(m1)).all());
#line 380 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.abs2(), abs2(m1));
#line 387 "upstream/test/array_cwise.cpp"
  // avoid inf and NaNs so verification doesn't fail
  m3 = m4.abs();
#line 393 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m3.log1p(), log1p(m3));
  VERIFY_IS_APPROX(m3.log10(), log10(m3));
  VERIFY_IS_APPROX(m3.log2(), log2(m3));
#line 398 "upstream/test/array_cwise.cpp"
  VERIFY((!(m1>m2) == (m1<=m2)).all());
  // [VERIFICATION] Independent identities from the same real-array test.
#line 400 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(sin(m1.asin()), m1);
  VERIFY_IS_APPROX(cos(m1.acos()), m1);
  VERIFY_IS_APPROX(tan(m1.atan()), m1);
  VERIFY_IS_APPROX(sinh(m1), Scalar(0.5)*(exp(m1)-exp(-m1)));
  VERIFY_IS_APPROX(cosh(m1), Scalar(0.5)*(exp(m1)+exp(-m1)));
  VERIFY_IS_APPROX(tanh(m1), (Scalar(0.5)*(exp(m1)-exp(-m1)))/(Scalar(0.5)*(exp(m1)+exp(-m1))));
  VERIFY_IS_APPROX(logistic(m1), (Scalar(1)/(Scalar(1)+exp(-m1))));
#line 419 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m3, sqrt(abs2(m3)));
#line 420 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.absolute_difference(m2), (m1 > m2).select(m1 - m2, m2 - m1));
#line 421 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX( m1.sign(), -(-m1).sign() );
  VERIFY_IS_APPROX( m1*m1.sign(),m1.abs());
  VERIFY_IS_APPROX(m1.sign() * m1.abs(), m1);
#line 430 "upstream/test/array_cwise.cpp"
  // shift argument of logarithm so that it is not zero
  Scalar smallNumber = NumTraits<Scalar>::dummy_precision();
#line 433 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX((m3 + smallNumber + Scalar(1)).log() , log1p(abs(m3) + smallNumber));
#line 437 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.exp() / m2.exp(),(m1-m2).exp());
#line 439 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.expm1(), expm1(m1));
  VERIFY_IS_APPROX((m3 + smallNumber).exp() - Scalar(1), expm1(abs(m3) + smallNumber));
#line 442 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m3.pow(RealScalar(0.5)), m3.sqrt());
#line 445 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m3.pow(RealScalar(-0.5)), m3.rsqrt());
#line 448 "upstream/test/array_cwise.cpp"
  // Avoid inf and NaN.
  m3 = (m1.square()<NumTraits<Scalar>::epsilon()).select(Scalar(1),m3);
  VERIFY_IS_APPROX(m3.pow(RealScalar(-2)), m3.square().inverse());
#line 453 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(log10(m3), log(m3)/numext::log(Scalar(10)));
  VERIFY_IS_APPROX(log2(m3), log(m3)/numext::log(Scalar(2)));
#line 457 "upstream/test/array_cwise.cpp"
  const RealScalar tiny = sqrt(std::numeric_limits<RealScalar>::epsilon());
  s1 += Scalar(tiny);
  m1 += ArrayType::Constant(rows,cols,Scalar(tiny));
  VERIFY_IS_APPROX(s1/m1, s1 * m1.inverse());

  // check inplace transpose
  m3 = m1;
  m3.transposeInPlace();
  VERIFY_IS_APPROX(m3, m1.transpose());
  m3.transposeInPlace();
  VERIFY_IS_APPROX(m3, m1);
}

#line 470 "upstream/test/array_cwise.cpp"
template<typename ArrayType> void array_complex(const ArrayType& m)
{
  typedef typename ArrayType::Scalar Scalar;
  typedef typename NumTraits<Scalar>::Real RealScalar;

  Index rows = m.rows();
  Index cols = m.cols();

  ArrayType m1 = ArrayType::Random(rows, cols),
            m2(rows, cols),
            m4 = m1;
#line 564 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX( m1.sign(), -(-m1).sign() );
  VERIFY_IS_APPROX( m1.sign() * m1.abs(), m1);

  // scalar by array division
  Scalar  s1 = internal::random<Scalar>();
  const RealScalar tiny = std::sqrt(std::numeric_limits<RealScalar>::epsilon());
  s1 += Scalar(tiny);
  m1 += ArrayType::Constant(rows,cols,Scalar(tiny));
  VERIFY_IS_APPROX(s1/m1, s1 * m1.inverse());

  // check inplace transpose
  m2 = m1;
  m2.transposeInPlace();
  VERIFY_IS_APPROX(m2, m1.transpose());
  m2.transposeInPlace();
  VERIFY_IS_APPROX(m2, m1);
  // Check vectorized inplace transpose.
  ArrayType m5 = ArrayType::Random(131, 131);
  ArrayType m6 = m5;
  m6.transposeInPlace();
  VERIFY_IS_APPROX(m6, m5.transpose());
}

#line 587 "upstream/test/array_cwise.cpp"
template<typename ArrayType> void min_max(const ArrayType& m)
{
  typedef typename ArrayType::Scalar Scalar;

  Index rows = m.rows();
  Index cols = m.cols();

  ArrayType m1 = ArrayType::Random(rows, cols);

  // min/max with array
  Scalar maxM1 = m1.maxCoeff();
  Scalar minM1 = m1.minCoeff();

  VERIFY_IS_APPROX(ArrayType::Constant(rows,cols, minM1), (m1.min)(ArrayType::Constant(rows,cols, minM1)));
  VERIFY_IS_APPROX(m1, (m1.min)(ArrayType::Constant(rows,cols, maxM1)));

  VERIFY_IS_APPROX(ArrayType::Constant(rows,cols, maxM1), (m1.max)(ArrayType::Constant(rows,cols, maxM1)));
  VERIFY_IS_APPROX(m1, (m1.max)(ArrayType::Constant(rows,cols, minM1)));

  // min/max with scalar input
  VERIFY_IS_APPROX(ArrayType::Constant(rows,cols, minM1), (m1.min)( minM1));
  VERIFY_IS_APPROX(m1, (m1.min)( maxM1));

  VERIFY_IS_APPROX(ArrayType::Constant(rows,cols, maxM1), (m1.max)( maxM1));
  VERIFY_IS_APPROX(m1, (m1.max)( minM1));


  // min/max with various NaN propagation options.
  if (m1.size() > 1 && !NumTraits<Scalar>::IsInteger) {
    m1(0,0) = NumTraits<Scalar>::quiet_NaN();
    maxM1 = m1.template maxCoeff<PropagateNaN>();
    minM1 = m1.template minCoeff<PropagateNaN>();
    VERIFY((numext::isnan)(maxM1));
    VERIFY((numext::isnan)(minM1));

    maxM1 = m1.template maxCoeff<PropagateNumbers>();
    minM1 = m1.template minCoeff<PropagateNumbers>();
    VERIFY(!(numext::isnan)(maxM1));
    VERIFY(!(numext::isnan)(minM1));
  }
}

#line 629 "upstream/test/array_cwise.cpp"
template<int N>
struct shift_left {
  template<typename Scalar>
  Scalar operator()(const Scalar& v) const {
    return v << N;
  }
};

template<int N>
struct arithmetic_shift_right {
  template<typename Scalar>
  Scalar operator()(const Scalar& v) const {
    return v >> N;
  }
};

template<typename ArrayType> void array_integer(const ArrayType& m)
{
  Index rows = m.rows();
  Index cols = m.cols();

  ArrayType m1 = ArrayType::Random(rows, cols),
            m2(rows, cols);

// [VERIFICATION] For C++17 signed left shifts keep both the inputs and the shifted values representable.
  for (Index j=0; j<cols; ++j)
    for (Index i=0; i<rows; ++i)
      m1(i,j) = internal::random<int>(0, (std::numeric_limits<int>::max)() >> 9);
#line 653 "upstream/test/array_cwise.cpp"
  m2 = m1.template shiftLeft<2>();
  VERIFY( (m2 == m1.unaryExpr(shift_left<2>())).all() );
  m2 = m1.template shiftLeft<9>();
  VERIFY( (m2 == m1.unaryExpr(shift_left<9>())).all() );

  m2 = m1.template shiftRight<2>();
  VERIFY( (m2 == m1.unaryExpr(arithmetic_shift_right<2>())).all() );
  m2 = m1.template shiftRight<9>();
  VERIFY( (m2 == m1.unaryExpr(arithmetic_shift_right<9>())).all() );
}

// [VERIFICATION] Original 1x1 float subtest, limited to the scalar rounding path.
template<typename ArrayType> void array_real_round(const ArrayType& m)
{
#line 341 "upstream/test/array_cwise.cpp"
  Index rows = m.rows();
  Index cols = m.cols();
#line 344 "upstream/test/array_cwise.cpp"
  ArrayType m1 = ArrayType::Random(rows, cols),
            m2 = ArrayType::Random(rows, cols),
            m3(rows, cols),
            m4 = m1;
#line 371 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.round(), round(m1));
}

// [VERIFICATION] array_cwise.cpp:667. Keep the original 1x1 input and cube identities.
template<typename ArrayType> void array_scalar_powers(const ArrayType& m)
{
#line 92 "upstream/test/array_cwise.cpp"
  Index rows = m.rows();
  Index cols = m.cols();

  ArrayType m1 = ArrayType::Random(rows, cols),
             m2 = ArrayType::Random(rows, cols),
             m3(rows, cols);
#line 196 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.pow(3), m1.cube());
#line 198 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX((-m1).pow(3), -m1.cube());
}

// [VERIFICATION] Selected array_real checks for the calls at lines 692 and 694.
// Select.h supplies the original input guard. The product supplies the unary operations.
template<typename ArrayType> void array_real_unary(const ArrayType& m)
{
#line 336 "upstream/test/array_cwise.cpp"
  using std::abs;
  using std::sqrt;
  typedef typename ArrayType::Scalar Scalar;
  typedef typename NumTraits<Scalar>::Real RealScalar;

  Index rows = m.rows();
  Index cols = m.cols();

  ArrayType m1 = ArrayType::Random(rows, cols),
            m2 = ArrayType::Random(rows, cols),
            m3(rows, cols),
            m4 = m1;

  m4 = (m4.abs()==Scalar(0)).select(Scalar(1),m4);
#line 368 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.logistic(), logistic(m1));
#line 372 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.rint(), rint(m1));
  VERIFY_IS_APPROX(m1.floor(), floor(m1));
  VERIFY_IS_APPROX(m1.ceil(), ceil(m1));
#line 387 "upstream/test/array_cwise.cpp"
  // avoid inf and NaNs so verification doesn't fail
  m3 = m4.abs();
#line 390 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m3.rsqrt(), Scalar(1)/sqrt(abs(m3)));
#line 392 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m3.log(), log(m3));
  VERIFY_IS_APPROX(m3.log1p(), log1p(m3));
  VERIFY_IS_APPROX(m3.log10(), log10(m3));
  VERIFY_IS_APPROX(m3.log2(), log2(m3));
#line 406 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(logistic(m1), (Scalar(1)/(Scalar(1)+exp(-m1))));
#line 435 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.exp() * m2.exp(), exp(m1+m2));
  VERIFY_IS_APPROX(m1.exp(), exp(m1));
  VERIFY_IS_APPROX(m1.exp() / m2.exp(),(m1-m2).exp());
#line 439 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m1.expm1(), expm1(m1));
#line 445 "upstream/test/array_cwise.cpp"
  VERIFY_IS_APPROX(m3.pow(RealScalar(-0.5)), m3.rsqrt());
}

// [VERIFICATION] Isolate the scalar operations behind array_real
// (original calls 696-697). Compare against float results rounded once
// to the same format. Fixed input fractions keep inverse trig in domain.
static void half_real_components() {
    using T = Eigen::half;
    namespace ops = Eigen::half_impl;
    for (float value : {-0.75f, -0.5f, 0.25f, 0.5f, 0.75f}) {
        const T x(value);
        const T positive(std::abs(value));
#line 357 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::asin(x)), float(T(std::asin(float(x)))));
#line 358 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::acos(x)), float(T(std::acos(float(x)))));
#line 362 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::tanh(x)), float(T(std::tanh(float(x)))));
#line 371 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::round(x)), float(T(std::round(float(x)))));
#line 372 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::rint(x)), float(T(std::rint(float(x)))));
#line 377 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL((ops::isfinite)(x), (std::isfinite)(value));
#line 394 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::log10(positive)), float(T(std::log10(float(positive)))));
#line 395 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::log2(positive)), float(T(std::log2(float(positive)))));
    }
}

static void bfloat16_real_components() {
    using T = Eigen::bfloat16;
    namespace ops = Eigen::bfloat16_impl;
    for (float value : {-0.75f, -0.5f, 0.25f, 0.5f, 0.75f}) {
        const T x(value);
        const T positive(std::abs(value));
#line 357 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::asin(x)), float(T(std::asin(float(x)))));
#line 358 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::acos(x)), float(T(std::acos(float(x)))));
#line 359 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::atan(x)), float(T(std::atan(float(x)))));
#line 360 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::sinh(x)), float(T(std::sinh(float(x)))));
#line 361 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::cosh(x)), float(T(std::cosh(float(x)))));
#line 362 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::tanh(x)), float(T(std::tanh(float(x)))));
#line 371 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::round(x)), float(T(std::round(float(x)))));
#line 372 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::rint(x)), float(T(std::rint(float(x)))));
#line 377 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL((ops::isfinite)(x), (std::isfinite)(value));
#line 394 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::log10(positive)), float(T(std::log10(float(positive)))));
#line 395 "upstream/test/array_cwise.cpp"
        VERIFY_IS_EQUAL(float(ops::log2(positive)), float(T(std::log2(float(positive)))));
    }
}


#line 1 "test_array_cwise_modi.cpp (coefficient_math_views)"
// [VERIFICATION] Repeat array_cwise unary checks through both array and matrix entry points with scalar references.
static void coefficient_math_views() {
    ArrayXXd values(2, 2);
    values << -4., -1., 1., 4.;
    const MatrixXd matrix = values.matrix();
    ArrayXXd phase(2, 2), signs(2, 2), roots(2, 2), reciprocals(2, 2);
    for (Index i = 0; i < values.size(); ++i) {
        phase(i) = values(i) < 0. ? std::acos(-1.) : 0.;
        signs(i) = values(i) < 0. ? -1. : 1.;
        roots(i) = std::sqrt(std::abs(values(i)));
        reciprocals(i) = 1. / values(i);
    }
    const ArrayXXd squares = values * values;
#line 138 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(squares.cwiseQuotient(values), values);
#line 370 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(values.cwiseArg(), phase);
#line 378 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(values.cwiseInverse(), reciprocals);
#line 384 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(values.cwiseSign(), signs);
#line 389 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(values.abs().cwiseSqrt(), roots);
#line 407 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(matrix.cwiseArg(), phase.matrix());
#line 419 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(matrix.cwiseAbs2().cwiseSqrt(), values.abs().matrix());
#line 422 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(matrix.cwiseSign(), signs.matrix());
}

#line 1 "test_array_cwise_modi.cpp (inverse_hyperbolic_bfloat)"
// [VERIFICATION] Compare the scalar components of the original composite
// operations against float references rounded to the same result format.
static void inverse_hyperbolic_bfloat() {
    using T = Eigen::bfloat16;
    namespace ops = Eigen::bfloat16_impl;
    const T x((int(eigen_test::repeat) - 5) / 8.f);
    const T y(1.5f + float(x));
#line 364 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(float(ops::atanh(x)), float(T(std::atanh(float(x)))));
#line 365 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(float(ops::asinh(x)), float(T(std::asinh(float(x)))));
#line 366 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(float(ops::acosh(y)), float(T(std::acosh(float(y)))));
}

#line 1 "test_array_cwise_modi.cpp (precision_and_fallbacks)"
// [VERIFICATION] Extend the precision, log and exp checks to the retained
// fallback implementations and the integer base-two logarithm.
static void precision_and_fallbacks() {
    const double x = double(eigen_test::repeat) / 16.;
    // Use runtime calls for limits that are otherwise constant-folded.
    auto volatile precision = &NumTraits<ArrayXXd>::dummy_precision;
    auto volatile extended = &NumTraits<long double>::dummy_precision;
    auto volatile epsilon = &NumTraits<ArrayXXd>::epsilon;
    auto volatile lowest = &NumTraits<double>::lowest;
    const double p = precision();
#line 431 "upstream/test/array_cwise.cpp"
    VERIFY(p == NumTraits<double>::dummy_precision() && extended() == 1e-15L);
#line 457 "upstream/test/array_cwise.cpp"
    VERIFY(epsilon() == std::numeric_limits<double>::epsilon());
#line 433 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::std_fallback::log1p(x), std::log1p(x));
#line 440 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::std_fallback::expm1(x), std::expm1(x));
    const int k = int(eigen_test::repeat);
#line 454 "upstream/test/array_cwise.cpp"
    VERIFY(numext::log2(0) == 0 && numext::log2(1 << k) == k && numext::log2((1 << k) - 1) == k-1);
#line 405 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(numext::tanh(x), (std::exp(x)-std::exp(-x))/(std::exp(x)+std::exp(-x)));
    Array<double, 3, 1> a, expected;
    a << -2., 1., 3.;
    expected << 3., 0., 2.;
#line 420 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(a.absolute_difference(1.), expected);
#line 377 "upstream/test/array_cwise.cpp"
    VERIFY(lowest() == std::numeric_limits<double>::lowest() && NumTraits<int>::lowest() == std::numeric_limits<int>::lowest());
}

#line 1 "test_array_cwise_modi.cpp (packet_scalar_math)"
// [VERIFICATION] Exercise the existing one-element packet implementations.
// The reference is the mathematical operation on the corresponding scalar.
static void packet_scalar_math() {
    const double x = (int(eigen_test::repeat) - 5) / 8.;
    const double y = 1. + x;
#line 356 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_tan_op<double>().packetOp(x), std::tan(x));
#line 357 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_asin_op<double>().packetOp(x), std::asin(x));
#line 358 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_acos_op<double>().packetOp(x), std::acos(x));
#line 359 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_atan_op<double>().packetOp(x), std::atan(x));
#line 360 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_sinh_op<double>().packetOp(x), std::sinh(x));
#line 361 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_cosh_op<double>().packetOp(x), std::cosh(x));
#line 370 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_arg_op<double>().packetOp(x), std::arg(x));
#line 371 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(internal::scalar_round_op<double>().packetOp(x), std::round(x));
#line 393 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_log1p_op<double>().packetOp(x), std::log1p(x));
#line 394 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_log10_op<double>().packetOp(y), std::log10(y));
#line 439 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(internal::scalar_expm1_op<double>().packetOp(x), std::expm1(x));
}

#line 1 "test_array_cwise_modi.cpp (packet_binary_checks)"
// [VERIFICATION] Preserve operand order and compare all Boolean pairs.
// Use the same complementary conditions as the original comparison cases.
static void packet_binary_checks() {
    using Difference = internal::scalar_difference_op<double,double>;
    const double x = double(eigen_test::repeat);
    const internal::bind1st_op<Difference> first(2.);
    const internal::bind2nd_op<Difference> second(2.);
#line 110 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(first.packetOp(x), 2.-x);
#line 111 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(second.packetOp(x), x-2.);
    const bool a = (eigen_test::repeat & 1) != 0;
    const bool b = (eigen_test::repeat & 2) != 0;
#line 286 "upstream/test/array_cwise.cpp"
    VERIFY(internal::scalar_boolean_and_op().packetOp(a,b) == (a && b));
#line 287 "upstream/test/array_cwise.cpp"
    VERIFY(internal::scalar_boolean_or_op().packetOp(a,b) == (a || b));
#line 398 "upstream/test/array_cwise.cpp"
    VERIFY(internal::scalar_boolean_xor_op().packetOp(a,b) == (a != b));
}

#line 1 "test_array_cwise_modi.cpp (packet_exponents)"
// [VERIFICATION] Check the scalar packet fallback on the original
// square identity. This target lacks a four-float pround specialization.
static void packet_exponents() {
    const internal::scalar_pow_op<float,float> op;
    const float x = 0.25f * float(eigen_test::repeat);
#line 202 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(op.packetOp(x, 2.f), x*x);
}

#line 1 "test_array_cwise_modi.cpp (scalar_shift_widths)"
// [VERIFICATION] Use bounded positive left operands. Check sign extension
// and zero fill independently for the two signed widths on ARM64.
static void scalar_shift_widths() {
    const int i = 4 * (eigen_test::repeat + 1);
    const long j = 512L * (eigen_test::repeat + 1);
#line 654 "upstream/test/array_cwise.cpp"
    VERIFY(internal::plogical_shift_left<2>(i) == i * 4);
#line 656 "upstream/test/array_cwise.cpp"
    VERIFY(internal::plogical_shift_left<9>(j) == j * 512L);
#line 659 "upstream/test/array_cwise.cpp"
    VERIFY(internal::parithmetic_shift_right<2>(-i) == -i / 4 && internal::plogical_shift_right<2>(-i) == int(static_cast<unsigned>(-i) >> 2));
#line 661 "upstream/test/array_cwise.cpp"
    VERIFY(internal::parithmetic_shift_right<9>(-j) == -j / 512L && internal::plogical_shift_right<9>(-j) == static_cast<long>(static_cast<unsigned long>(-j) >> 9));
}

#line 1 "test_array_cwise_modi.cpp (precision_digits)"
// [VERIFICATION] Extend the precision checks to radix and decimal digits.
// Read through function pointers so constexpr calls are observable at runtime.
static void precision_digits() {
    auto volatile digits = &NumTraits<double>::digits;
    auto volatile decimal = &NumTraits<double>::digits10;
    auto volatile complex_digits = &NumTraits<std::complex<double>>::digits10;
    auto volatile array_digits = &NumTraits<ArrayXXf>::digits10;
#line 431 "upstream/test/array_cwise.cpp"
    VERIFY(decimal() == std::numeric_limits<double>::digits10 && complex_digits() == std::numeric_limits<double>::digits10);
#line 457 "upstream/test/array_cwise.cpp"
    VERIFY(digits() == std::numeric_limits<double>::digits && array_digits() == std::numeric_limits<float>::digits10);
}

#line 1 "test_array_cwise_modi.cpp (scalar_boundaries)"
// [VERIFICATION] Compare scalar forms with independent arithmetic and
// standard-library references using the upstream identities.
static void scalar_boundaries() {
    const int i = eigen_test::repeat;
    const double x = double(i) / 16.;
    const std::complex<double> z(x, -0.125);
#line 196 "upstream/test/array_cwise.cpp"
    VERIFY(numext::pow(-i, 3) == -i*i*i && numext::pow(i, 0) == 1);
#line 379 "upstream/test/array_cwise.cpp"
    VERIFY(numext::norm1(-x) == x);
#line 420 "upstream/test/array_cwise.cpp"
    VERIFY(numext::absdiff(-i, i) == 2*i && numext::absdiff(float(i), -1.f) == float(i+1) && numext::absdiff(-1.L, static_cast<long double>(i)) == i+1.L);
#line 433 "upstream/test/array_cwise.cpp"
    VERIFY(std::abs(numext::log1p(z) - std::log(1.0 + z)) < 1.e-12);
#line 521 "upstream/test/array_cwise.cpp"
    VERIFY(std::abs(numext::expm1(z) - (std::exp(z) - 1.0)) < 1.e-12);
}

#line 1 "test_array_cwise_modi.cpp (comparison_boundaries)"
// [VERIFICATION] Check exact and tolerant ordering separately. Exercise
// all four Boolean pairs through the array XOR expression and scalar functor.
static void comparison_boundaries() {
    const int i = eigen_test::repeat;
    const double x = double(i);
    Array<bool, 4, 1> a, b;
    a << false, false, true, true;
    b << false, true, false, true;
    const auto different = a ^ b;
#line 323 "upstream/test/array_cwise.cpp"
    VERIFY(!different.coeff(0) && different.coeff(1) && different.coeff(2) && !different.coeff(3));
#line 410 "upstream/test/array_cwise.cpp"
    VERIFY(internal::isApproxOrLessThan(x + 1.e-7, x, 1.e-6) && !internal::isApproxOrLessThan(x + 0.5, x, 1.e-6));
#line 411 "upstream/test/array_cwise.cpp"
    VERIFY(internal::isApproxOrLessThan(i, i, 0) && !internal::isApproxOrLessThan(i+1, i, 0));
#line 412 "upstream/test/array_cwise.cpp"
    VERIFY(internal::isApproxOrLessThan(false, true, false) && !internal::isApproxOrLessThan(true, false, false));
}

#line 1 "test_array_cwise_modi.cpp (scalar_compare_orders)"
// [VERIFICATION] Include equality and distinguish scalar-left friends from the member overload.
static void scalar_compare_orders() {
    const double pivot = double(eigen_test::repeat);
    Array<double,3,1> a;
    a << pivot-1., pivot, pivot+1.;
    const Array<bool,3,1> le = a <= pivot;
    const Array<bool,3,1> ge = pivot <= a;
    const Array<bool,3,1> reverse = pivot >= a;
#line 287 "upstream/test/array_cwise.cpp"
    VERIFY(le(0) && le(1) && !le(2));
#line 323 "upstream/test/array_cwise.cpp"
    VERIFY(!ge(0) && ge(1) && ge(2));
#line 325 "upstream/test/array_cwise.cpp"
    VERIFY(reverse(0) && reverse(1) && !reverse(2));
}

#line 1 "test_array_cwise_modi.cpp (unordered_comparisons)"
// [VERIFICATION] Compare each predicate against a scalar reference with NaN on either side.
static void unordered_comparisons() {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    Array<double,5,1> a,b;
    a << 1.,2.,3.,nan,4.;
    b << 3.,2.,1.,4.,nan;
    const Array<bool,5,1> gt = a.binaryExpr(b, internal::scalar_cmp_op<double,double,internal::cmp_GT>());
    const Array<bool,5,1> ge = a.binaryExpr(b, internal::scalar_cmp_op<double,double,internal::cmp_GE>());
    const Array<bool,5,1> unordered = a.binaryExpr(b, internal::scalar_cmp_op<double,double,internal::cmp_UNORD>());
#line 287 "upstream/test/array_cwise.cpp"
    VERIFY(!gt(0) && !gt(1) && gt(2) && !gt(3) && !gt(4));
#line 323 "upstream/test/array_cwise.cpp"
    VERIFY(!ge(0) && ge(1) && ge(2) && !ge(3) && !ge(4));
#line 375 "upstream/test/array_cwise.cpp"
    VERIFY(!unordered(0) && !unordered(1) && !unordered(2) && unordered(3) && unordered(4));
}

#line 1 "test_array_cwise_modi.cpp (bound_subtraction)"
// [VERIFICATION] Keep operand order observable when binding one operand of a difference.
static void bound_subtraction() {
    using Difference = internal::scalar_difference_op<double,double>;
    const internal::bind1st_op<Difference> from_two(2.);
    const internal::bind2nd_op<Difference> minus_two(2.);
    const double x = -double(eigen_test::repeat);
#line 420 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(from_two(x), 2.-x);
#line 421 "upstream/test/array_cwise.cpp"
    VERIFY_IS_EQUAL(minus_two(x), x-2.);
}

#line 1 "test_array_cwise_modi.cpp (integer_sign_double_logistic)"
// [VERIFICATION] Exercise the integer sign and double scalar logistic paths.
static void integer_sign_double_logistic() {
    Array<int,3,1> z;
    const int magnitude = static_cast<int>(eigen_test::repeat);
    z << -magnitude, 0, magnitude;
    const Array<int,3,1> signs = z.sign();
#line 384 "upstream/test/array_cwise.cpp"
    VERIFY(signs(0)==-1 && signs(1)==0 && signs(2)==1);
    const internal::scalar_logistic_op<double> sigmoid;
    const double x = eigen_test::repeat / 4.;
#line 368 "upstream/test/array_cwise.cpp"
    VERIFY_IS_APPROX(sigmoid(x), 1./(1.+std::exp(-x)));
#line 406 "upstream/test/array_cwise.cpp"
    VERIFY(sigmoid(0.) == 0.5 && std::abs(sigmoid(-x) - 1./(1.+std::exp(x))) < 1.e-12);
}

#line 1 "test_array_cwise_modi.cpp (driver)"
// [VERIFICATION] Record each selected upstream call separately.
int main() {
    return eigen_test::run_original([] {
        // [VERIFICATION] Keep the original random stream for the existing nine suites.
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("float_2x2", [] { array(Array22f()); });
            eigen_test::run("double_4x4", [] { array(Array44d()); });
            eigen_test::run("compare_float_2x2", [] { comparisons(Array22f()); });
            eigen_test::run("compare_double_4x4", [] { comparisons(Array44d()); });
            eigen_test::run("real_float_2x2", [] { array_real(Array22f()); });
            eigen_test::run("min_max_float_2x2", [] { min_max(Array22f()); });
            eigen_test::run("complex_float_dynamic", [] { array_complex(ArrayXXcf(internal::random<int>(1,EIGEN_TEST_MAX_SIZE), internal::random<int>(1,EIGEN_TEST_MAX_SIZE))); });
            eigen_test::run("signed_shifts", [] { array_integer(ArrayXXi(5,5)); });
            eigen_test::run("round_float_1x1", [] { array_real_round(Array<float, 1, 1>()); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("power_float_1x1", [] { array_scalar_powers(Array<float, 1, 1>()); });
            eigen_test::run("unary_float_1x1", [] { array_real_unary(Array<float, 1, 1>()); });
            eigen_test::run("unary_double_4x4", [] { array_real_unary(Array44d()); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("half_components", [] { half_real_components(); });
            eigen_test::run("bfloat16_components", [] { bfloat16_real_components(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("coefficient_math_views", [] { coefficient_math_views(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("inverse_hyperbolic_bfloat", [] { inverse_hyperbolic_bfloat(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("precision_and_fallbacks", [] { precision_and_fallbacks(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("packet_scalar_math", [] { packet_scalar_math(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("packet_binary_checks", [] { packet_binary_checks(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("packet_exponents", [] { packet_exponents(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("scalar_shift_widths", [] { scalar_shift_widths(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("precision_digits", [] { precision_digits(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("scalar_boundaries", [] { scalar_boundaries(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("comparison_boundaries", [] { comparison_boundaries(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("scalar_compare_orders", [] { scalar_compare_orders(); });
            eigen_test::run("unordered_comparisons", [] { unordered_comparisons(); });
            eigen_test::run("bound_subtraction", [] { bound_subtraction(); });
            eigen_test::run("integer_sign_double_logistic", [] { integer_sign_double_logistic(); });
        }
    });
}
