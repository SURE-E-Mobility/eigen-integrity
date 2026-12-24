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
// [VERIFICATION] The original view is required to assign the product's real()/imag() expressions.
#include "../data/upstream/Eigen/src/Core/CwiseUnaryView.h"
#include "../data/upstream/test/random_without_cast_overflow.h"

using namespace Eigen;

#line 15 "upstream/test/basicstuff.cpp"
template<typename MatrixType> void basicStuff(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, 1> VectorType;
  typedef Matrix<Scalar, MatrixType::RowsAtCompileTime, MatrixType::RowsAtCompileTime> SquareMatrixType;

  Index rows = m.rows();
  Index cols = m.cols();

  // this test relies a lot on Random.h, and there's not much more that we can do
  // to test it, hence I consider that we will have tested Random.h
  MatrixType m1 = MatrixType::Random(rows, cols),
             m2 = MatrixType::Random(rows, cols),
             m3(rows, cols),
             mzero = MatrixType::Zero(rows, cols),
             square = Matrix<Scalar, MatrixType::RowsAtCompileTime, MatrixType::RowsAtCompileTime>::Random(rows, rows);
  VectorType v1 = VectorType::Random(rows),
             vzero = VectorType::Zero(rows);
  SquareMatrixType sm1 = SquareMatrixType::Random(rows,rows), sm2(rows,rows);

  Scalar x = 0;
  while(x == Scalar(0)) x = internal::random<Scalar>();

  Index r = internal::random<Index>(0, rows-1),
        c = internal::random<Index>(0, cols-1);

  m1.coeffRef(r,c) = x;
  VERIFY_IS_APPROX(x, m1.coeff(r,c));
  m1(r,c) = x;
  VERIFY_IS_APPROX(x, m1(r,c));
  v1.coeffRef(r) = x;
  VERIFY_IS_APPROX(x, v1.coeff(r));
  v1(r) = x;
  VERIFY_IS_APPROX(x, v1(r));
  v1[r] = x;
  VERIFY_IS_APPROX(x, v1[r]);

  // test fetching with various index types.
  Index r1 = internal::random<Index>(0, numext::mini(Index(127),rows-1));
  x = v1(static_cast<char>(r1));
  x = v1(static_cast<signed char>(r1));
  x = v1(static_cast<unsigned char>(r1));
  x = v1(static_cast<signed short>(r1));
  x = v1(static_cast<unsigned short>(r1));
  x = v1(static_cast<signed int>(r1));
  x = v1(static_cast<unsigned int>(r1));
  x = v1(static_cast<signed long>(r1));
  x = v1(static_cast<unsigned long>(r1));
#if EIGEN_HAS_CXX11
  x = v1(static_cast<long long int>(r1));
  x = v1(static_cast<unsigned long long int>(r1));
#endif

  VERIFY_IS_APPROX(               v1,    v1);
  VERIFY_IS_NOT_APPROX(           v1,    2*v1);
#line 73 "upstream/test/basicstuff.cpp"
  VERIFY_IS_APPROX(               vzero, v1-v1);
  VERIFY_IS_APPROX(               m1,    m1);
  VERIFY_IS_NOT_APPROX(           m1,    2*m1);
#line 78 "upstream/test/basicstuff.cpp"
  VERIFY_IS_APPROX(               mzero, m1-m1);
#line 80 "upstream/test/basicstuff.cpp"
  // always test operator() on each read-only expression class,
  // in order to check const-qualifiers.
  // indeed, if an expression class (here Zero) is meant to be read-only,
  // hence has no _write() method, the corresponding MatrixBase method (here zero())
  // should return a const-qualified object so that it is the const-qualified
  // operator() that gets called, which in turn calls _read().
  VERIFY_IS_MUCH_SMALLER_THAN(MatrixType::Zero(rows,cols)(r,c), static_cast<Scalar>(1));

  // now test copying a row-vector into a (column-)vector and conversely.
  square.col(r) = square.row(r).eval();
  Matrix<Scalar, 1, MatrixType::RowsAtCompileTime> rv(rows);
  Matrix<Scalar, MatrixType::RowsAtCompileTime, 1> cv(rows);
  rv = square.row(r);
  cv = square.col(r);

  VERIFY_IS_APPROX(rv, cv.transpose());
#line 108 "upstream/test/basicstuff.cpp"
  VERIFY_IS_APPROX(m3 = m1,m1);
  MatrixType m4;
  VERIFY_IS_APPROX(m4 = m1,m1);

  m3.real() = m1.real();
  VERIFY_IS_APPROX(static_cast<const MatrixType&>(m3).real(), static_cast<const MatrixType&>(m1).real());
  VERIFY_IS_APPROX(static_cast<const MatrixType&>(m3).real(), m1.real());

  // check == / != operators
  VERIFY(m1==m1);
  VERIFY(m1!=m2);
  VERIFY(!(m1==m2));
  VERIFY(!(m1!=m1));
  m1 = m2;
  VERIFY(m1==m2);
  VERIFY(!(m1!=m2));

  // check automatic transposition
  sm2.setZero();
  for(Index i=0;i<rows;++i)
    sm2.col(i) = sm1.row(i);
  VERIFY_IS_APPROX(sm2,sm1.transpose());

  sm2.setZero();
  for(Index i=0;i<rows;++i)
    sm2.col(i).noalias() = sm1.row(i);
  VERIFY_IS_APPROX(sm2,sm1.transpose());

  sm2.setZero();
  for(Index i=0;i<rows;++i)
    sm2.col(i).noalias() += sm1.row(i);
  VERIFY_IS_APPROX(sm2,sm1.transpose());

  sm2.setZero();
  for(Index i=0;i<rows;++i)
    sm2.col(i).noalias() -= sm1.row(i);
  VERIFY_IS_APPROX(sm2,-sm1.transpose());
#line 159 "upstream/test/basicstuff.cpp"
}

// [VERIFICATION] Original float instantiation, including pointer and scalar constructors.
#line 271 "upstream/test/basicstuff.cpp"
template <typename Scalar>
void fixedSizeMatrixConstruction()
{
  Scalar raw[4];
  for(int k=0; k<4; ++k)
    raw[k] = internal::random<Scalar>();

  {
    Matrix<Scalar,4,1> m(raw);
    Array<Scalar,4,1> a(raw);
    for(int k=0; k<4; ++k) VERIFY(m(k) == raw[k]);
    for(int k=0; k<4; ++k) VERIFY(a(k) == raw[k]);
    VERIFY_IS_EQUAL(m,(Matrix<Scalar,4,1>(raw[0],raw[1],raw[2],raw[3])));
    VERIFY((a==(Array<Scalar,4,1>(raw[0],raw[1],raw[2],raw[3]))).all());
  }
  {
    Matrix<Scalar,3,1> m(raw);
    Array<Scalar,3,1> a(raw);
    for(int k=0; k<3; ++k) VERIFY(m(k) == raw[k]);
    for(int k=0; k<3; ++k) VERIFY(a(k) == raw[k]);
    VERIFY_IS_EQUAL(m,(Matrix<Scalar,3,1>(raw[0],raw[1],raw[2])));
    VERIFY((a==Array<Scalar,3,1>(raw[0],raw[1],raw[2])).all());
  }
  {
    Matrix<Scalar,2,1> m(raw), m2( (DenseIndex(raw[0])), (DenseIndex(raw[1])) );
    Array<Scalar,2,1> a(raw),  a2( (DenseIndex(raw[0])), (DenseIndex(raw[1])) );
    for(int k=0; k<2; ++k) VERIFY(m(k) == raw[k]);
    for(int k=0; k<2; ++k) VERIFY(a(k) == raw[k]);
    VERIFY_IS_EQUAL(m,(Matrix<Scalar,2,1>(raw[0],raw[1])));
    VERIFY((a==Array<Scalar,2,1>(raw[0],raw[1])).all());
    for(int k=0; k<2; ++k) VERIFY(m2(k) == DenseIndex(raw[k]));
    for(int k=0; k<2; ++k) VERIFY(a2(k) == DenseIndex(raw[k]));
  }
  {
    Matrix<Scalar,1,2> m(raw),
                       m2( (DenseIndex(raw[0])), (DenseIndex(raw[1])) ),
                       m3( (int(raw[0])), (int(raw[1])) ),
                       m4( (float(raw[0])), (float(raw[1])) );
    Array<Scalar,1,2> a(raw),  a2( (DenseIndex(raw[0])), (DenseIndex(raw[1])) );
    for(int k=0; k<2; ++k) VERIFY(m(k) == raw[k]);
    for(int k=0; k<2; ++k) VERIFY(a(k) == raw[k]);
    VERIFY_IS_EQUAL(m,(Matrix<Scalar,1,2>(raw[0],raw[1])));
    VERIFY((a==Array<Scalar,1,2>(raw[0],raw[1])).all());
    for(int k=0; k<2; ++k) VERIFY(m2(k) == DenseIndex(raw[k]));
    for(int k=0; k<2; ++k) VERIFY(a2(k) == DenseIndex(raw[k]));
    for(int k=0; k<2; ++k) VERIFY(m3(k) == int(raw[k]));
    for(int k=0; k<2; ++k) VERIFY((m4(k)) == Scalar(float(raw[k])));
  }
  {
    Matrix<Scalar,1,1> m(raw), m1(raw[0]), m2( (DenseIndex(raw[0])) ), m3( (int(raw[0])) );
    Array<Scalar,1,1> a(raw), a1(raw[0]), a2( (DenseIndex(raw[0])) );
    VERIFY(m(0) == raw[0]);
    VERIFY(a(0) == raw[0]);
    VERIFY(m1(0) == raw[0]);
    VERIFY(a1(0) == raw[0]);
    VERIFY(m2(0) == DenseIndex(raw[0]));
    VERIFY(a2(0) == DenseIndex(raw[0]));
    VERIFY(m3(0) == int(raw[0]));
    VERIFY_IS_EQUAL(m,(Matrix<Scalar,1,1>(raw[0])));
    VERIFY((a==Array<Scalar,1,1>(raw[0])).all());
  }
}

// [VERIFICATION] Use the upstream input helper only for representable source/target casts.
#line 198 "upstream/test/basicstuff.cpp"
template<typename SrcScalar, typename TgtScalar>
struct casting_test {
  static void run() {
    Matrix<SrcScalar,4,4> m;
    for (int i=0; i<m.rows(); ++i) {
      for (int j=0; j<m.cols(); ++j) {
        m(i, j) = internal::random_without_cast_overflow<SrcScalar,TgtScalar>::value();
      }
    }
    Matrix<TgtScalar,4,4> n = m.template cast<TgtScalar>();
    for (int i=0; i<m.rows(); ++i) {
      for (int j=0; j<m.cols(); ++j) {
        VERIFY_IS_APPROX(n(i, j), (internal::cast<SrcScalar,TgtScalar>(m(i, j))));
      }
    }
  }
};

// [VERIFICATION] Retain the scalar part of basicStuffComplex.
#line 161 "upstream/test/basicstuff.cpp"
template<typename MatrixType> void basicStuffComplex(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;
  typedef typename NumTraits<Scalar>::Real RealScalar;
  typedef Matrix<RealScalar, MatrixType::RowsAtCompileTime, MatrixType::ColsAtCompileTime> RealMatrixType;

  Index rows = m.rows();
  Index cols = m.cols();

  Scalar s1 = internal::random<Scalar>(),
         s2 = internal::random<Scalar>();

  VERIFY(numext::real(s1)==numext::real_ref(s1));
  VERIFY(numext::imag(s1)==numext::imag_ref(s1));
  numext::real_ref(s1) = numext::real(s2);
  numext::imag_ref(s1) = numext::imag(s2);
  VERIFY(internal::isApprox(s1, s2, NumTraits<RealScalar>::epsilon()));
}

// [VERIFICATION] Matrix part of basicStuffComplex (upstream calls 346-347).
// Run after the scalar and conversion suites so their random inputs stay unchanged.
template<typename MatrixType> void basicStuffComplexMatrix(const MatrixType& m)
{
#line 163 "upstream/test/basicstuff.cpp"
  typedef typename MatrixType::Scalar Scalar;
  typedef typename NumTraits<Scalar>::Real RealScalar;
  typedef Matrix<RealScalar, MatrixType::RowsAtCompileTime, MatrixType::ColsAtCompileTime> RealMatrixType;

  Index rows = m.rows();
  Index cols = m.cols();
#line 180 "upstream/test/basicstuff.cpp"
  RealMatrixType rm1 = RealMatrixType::Random(rows,cols),
                 rm2 = RealMatrixType::Random(rows,cols);
  MatrixType cm(rows,cols);
  cm.real() = rm1;
  cm.imag() = rm2;
  VERIFY_IS_APPROX(static_cast<const MatrixType&>(cm).real(), rm1);
  VERIFY_IS_APPROX(static_cast<const MatrixType&>(cm).imag(), rm2);
  rm1.setZero();
  rm2.setZero();
  rm1 = cm.real();
  rm2 = cm.imag();
  VERIFY_IS_APPROX(static_cast<const MatrixType&>(cm).real(), rm1);
  VERIFY_IS_APPROX(static_cast<const MatrixType&>(cm).imag(), rm2);
  cm.real().setZero();
  VERIFY(static_cast<const MatrixType&>(cm).real().isZero());
  VERIFY(!static_cast<const MatrixType&>(cm).imag().isZero());
}

#line 1 "test_basicstuff_modi.cpp (scalar_reference_inputs)"
// [VERIFICATION] Check read-only real access, Boolean comparisons and
// component storage using the original raw-array and complex-value checks.
static void scalar_reference_inputs() {
    const std::complex<double> s1(2.5, -7.);
#line 173 "upstream/test/basicstuff.cpp"
    VERIFY(numext::real_ref(s1) == s1.real());
    MatrixXcd cm(2,2);
    cm.setConstant(s1);
    auto view = cm.real();
    internal::evaluator<decltype(view)> real_eval(view);
    real_eval.coeffRef(1,0) = 6.;
#line 185 "upstream/test/basicstuff.cpp"
    VERIFY(cm(1,0) == std::complex<double>(6., -7.) && cm(0,0) == s1);
    const bool value = (eigen_test::repeat % 2) != 0;
#line 117 "upstream/test/basicstuff.cpp"
    VERIFY(internal::isApprox(value, value, false) && !internal::isApprox(value, !value, false));
#line 194 "upstream/test/basicstuff.cpp"
    VERIFY(internal::isMuchSmallerThan(value, true, false) == !value);
    Array<double,4,1> a{internal::constructor_without_unaligned_array_assert()};
    const double raw[] = {1., -2., 0., 4.};
    for (int i=0; i<4; ++i) a(i) = raw[i];
#line 282 "upstream/test/basicstuff.cpp"
    VERIFY(a(0) == raw[0] && a(1) == raw[1] && a(2) == raw[2] && a(3) == raw[3]);
}

#line 1 "test_basicstuff_modi.cpp (write_outer_inner)"
// [VERIFICATION] Apply the coefficient reference check to both storage orders.
static void write_outer_inner() {
    Matrix<int,2,3,RowMajor> row;
    Matrix<int,2,3,ColMajor> col;
    row.setZero();
    col.setZero();
    const int x = eigen_test::repeat;
    row.coeffRefByOuterInner(1,2) = x;
    col.coeffRefByOuterInner(2,1) = -x;
#line 41 "upstream/test/basicstuff.cpp"
    VERIFY(row(1,2)==x && row(1,1)==0 && row.sum()==x);
#line 42 "upstream/test/basicstuff.cpp"
    VERIFY(col(1,2)==-x && col(0,2)==0 && col.sum()==-x);
}

#line 1 "test_basicstuff_modi.cpp (driver)"
// [VERIFICATION] Record each selected upstream call separately.
int main() {
    return eigen_test::run_original([] {
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("float_1x1", [] { basicStuff(Matrix<float, 1, 1>()); });
            eigen_test::run("double_4x4", [] { basicStuff(Matrix4d()); });
            eigen_test::run("fixed_float", [] { fixedSizeMatrixConstruction<float>(); });
            eigen_test::run("float_to_double", [] { casting_test<float,double>::run(); });
            eigen_test::run("int32_to_double", [] { casting_test<int32_t,double>::run(); });
            eigen_test::run("matrixxcf_refs", [] { basicStuffComplex(MatrixXcf(internal::random<int>(1,EIGEN_TEST_MAX_SIZE), internal::random<int>(1,EIGEN_TEST_MAX_SIZE))); });
            eigen_test::run("matrixxcd_refs", [] { basicStuffComplex(MatrixXcd(internal::random<int>(1,EIGEN_TEST_MAX_SIZE), internal::random<int>(1,EIGEN_TEST_MAX_SIZE))); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("matrixxcf_parts", [] {
                basicStuffComplexMatrix(MatrixXcf(internal::random<int>(1,EIGEN_TEST_MAX_SIZE),
                                                 internal::random<int>(1,EIGEN_TEST_MAX_SIZE)));
            });
            eigen_test::run("matrixxcd_parts", [] {
                basicStuffComplexMatrix(MatrixXcd(internal::random<int>(1,EIGEN_TEST_MAX_SIZE),
                                                 internal::random<int>(1,EIGEN_TEST_MAX_SIZE)));
            });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("scalar_reference_inputs", [] { scalar_reference_inputs(); });
        }
        for (eigen_test::repeat = 1; eigen_test::repeat <= EIGEN_FUNCTIONAL_TEST_REPEATS; ++eigen_test::repeat) {
            eigen_test::run("write_outer_inner", [] { write_outer_inner(); });
        }
    });
}
