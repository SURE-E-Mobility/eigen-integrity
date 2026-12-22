// [VERIFICATION] Selected original JacobiSVD checks for the retained product implementation.
// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008-2014 Gael Guennebaud <gael.guennebaud@inria.fr>
// Copyright (C) 2009 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "support/support.hpp" // [VERIFICATION] Shared test support.
#include <Eigen/Dense>

using namespace Eigen;

#line 62 "upstream/test/jacobisvd.cpp"
template<typename MatrixType>
void jacobisvd_method()
{
  enum { Size = MatrixType::RowsAtCompileTime };
  typedef typename MatrixType::RealScalar RealScalar;
  typedef Matrix<RealScalar, Size, 1> RealVecType;
  MatrixType m = MatrixType::Identity();
  VERIFY_IS_APPROX(m.jacobiSvd().singularValues(), RealVecType::Ones());
  VERIFY_RAISES_ASSERT(m.jacobiSvd().matrixU());
  VERIFY_RAISES_ASSERT(m.jacobiSvd().matrixV());
  VERIFY_IS_APPROX(m.jacobiSvd(ComputeFullU|ComputeFullV).solve(m), m);
  VERIFY_IS_APPROX(m.jacobiSvd(ComputeFullU|ComputeFullV).transpose().solve(m), m);
  VERIFY_IS_APPROX(m.jacobiSvd(ComputeFullU|ComputeFullV).adjoint().solve(m), m);
}

// [VERIFICATION] test/jacobisvd.cpp lines 99, 100 and 142 call these shared tests.
// Use the original test/main.h unitary predicate with the runner's precision.
template<typename Derived>
static bool test_isUnitary(const MatrixBase<Derived>& m) {
  return m.isUnitary(eigen_test::test_precision<typename internal::traits<Derived>::Scalar>());
}
#define VERIFY_IS_UNITARY(a) VERIFY(test_isUnitary(a))
#line 24 "upstream/test/svd_common.h"
template<typename SvdType, typename MatrixType>
void svd_check_full(const MatrixType& m, const SvdType& svd)
{
  Index rows = m.rows();
  Index cols = m.cols();

  enum {
    RowsAtCompileTime = MatrixType::RowsAtCompileTime,
    ColsAtCompileTime = MatrixType::ColsAtCompileTime
  };

  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;
  typedef Matrix<Scalar, RowsAtCompileTime, RowsAtCompileTime> MatrixUType;
  typedef Matrix<Scalar, ColsAtCompileTime, ColsAtCompileTime> MatrixVType;

  MatrixType sigma = MatrixType::Zero(rows,cols);
  sigma.diagonal() = svd.singularValues().template cast<Scalar>();
  MatrixUType u = svd.matrixU();
  MatrixVType v = svd.matrixV();
  RealScalar scaling = m.cwiseAbs().maxCoeff();
  if(scaling<(std::numeric_limits<RealScalar>::min)())
  {
    VERIFY(sigma.cwiseAbs().maxCoeff() <= (std::numeric_limits<RealScalar>::min)());
  }
  else
  {
    VERIFY_IS_APPROX(m/scaling, u * (sigma/scaling) * v.adjoint());
  }
  VERIFY_IS_UNITARY(u);
  VERIFY_IS_UNITARY(v);
}
#undef VERIFY_IS_UNITARY

// [VERIFICATION] Scalar comparisons from test/main.h:423-427 for Matrix2d.
static bool test_isApprox(double a, double b) {
  return internal::isApprox(a, b, eigen_test::test_precision<double>());
}
static bool test_isMuchSmallerThan(double a, double b) {
  return internal::isMuchSmallerThan(a, b, eigen_test::test_precision<double>());
}

// [VERIFICATION] Omit the float-only g_test_level changes for this double test.
#line 99 "upstream/test/svd_common.h"
template<typename SvdType, typename MatrixType>
void svd_least_square(const MatrixType& m, unsigned int computationOptions)
{
  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;
  Index rows = m.rows();
  Index cols = m.cols();

  enum {
    RowsAtCompileTime = MatrixType::RowsAtCompileTime,
    ColsAtCompileTime = MatrixType::ColsAtCompileTime
  };

  typedef Matrix<Scalar, RowsAtCompileTime, Dynamic> RhsType;
  typedef Matrix<Scalar, ColsAtCompileTime, Dynamic> SolutionType;

  RhsType rhs = RhsType::Random(rows, internal::random<Index>(1, cols));
  SvdType svd(m, computationOptions);

       if(internal::is_same<RealScalar,double>::value) svd.setThreshold(1e-8);
  else if(internal::is_same<RealScalar,float>::value)  svd.setThreshold(2e-4);

  SolutionType x = svd.solve(rhs);

  RealScalar residual = (m*x-rhs).norm();
  RealScalar rhs_norm = rhs.norm();
  if(!test_isMuchSmallerThan(residual,rhs.norm()))
  {
    // ^^^ If the residual is very small, then we have an exact solution, so we are already good.

    // evaluate normal equation which works also for least-squares solutions
    if(internal::is_same<RealScalar,double>::value || svd.rank()==m.diagonal().size())
    {
      using std::sqrt;
      // This test is not stable with single precision.
      // This is probably because squaring m signicantly affects the precision.
#line 137 "upstream/test/svd_common.h"
      VERIFY_IS_APPROX(m.adjoint()*(m*x),m.adjoint()*rhs);
#line 140 "upstream/test/svd_common.h"
    }

    // Check that there is no significantly better solution in the neighborhood of x
    for(Index k=0;k<x.rows();++k)
    {
      using std::abs;

      SolutionType y(x);
      y.row(k) = (RealScalar(1)+2*NumTraits<RealScalar>::epsilon())*x.row(k);
      RealScalar residual_y = (m*y-rhs).norm();
      VERIFY( test_isMuchSmallerThan(abs(residual_y-residual), rhs_norm) || residual < residual_y );
#line 152 "upstream/test/svd_common.h"
      VERIFY( test_isApprox(residual_y,residual) || residual < residual_y );
#line 154 "upstream/test/svd_common.h"

      y.row(k) = (RealScalar(1)-2*NumTraits<RealScalar>::epsilon())*x.row(k);
      residual_y = (m*y-rhs).norm();
      VERIFY( test_isMuchSmallerThan(abs(residual_y-residual), rhs_norm) || residual < residual_y );
#line 159 "upstream/test/svd_common.h"
      VERIFY( test_isApprox(residual_y,residual) || residual < residual_y );
#line 161 "upstream/test/svd_common.h"
    }
  }
}

// [VERIFICATION] Select the square NoQR case from jacobisvd.cpp:33,99-100.
template<typename MatrixType>
static void full_svd_2x2(const MatrixType& m, bool) {
  using SvdType = JacobiSVD<MatrixType, NoQRPreconditioner>;
#line 250 "upstream/test/svd_common.h"
  SvdType fullSvd(m, ComputeFullU|ComputeFullV);
  svd_check_full(m, fullSvd);
}

// [VERIFICATION] Keep the same full-U, full-V solve as svd_common.h:252.
static void least_svd_2x2(const Matrix2d& m, bool) {
  using SvdType = JacobiSVD<Matrix2d, NoQRPreconditioner>;
#line 252 "upstream/test/svd_common.h"
  svd_least_square<SvdType>(m, ComputeFullU | ComputeFullV);
}

#line 400 "upstream/test/svd_common.h"
template<typename MatrixType>
void svd_all_trivial_2x2( void (*cb)(const MatrixType&,bool) )
{
  MatrixType M;
  VectorXd value_set(3);
  value_set << 0, 1, -1;
  Array4i id(0,0,0,0);
  int k = 0;
  do
  {
    M << value_set(id(0)), value_set(id(1)), value_set(id(2)), value_set(id(3));

    cb(M,false);

    id(k)++;
    if(id(k)>=value_set.size())
    {
      while(k<3 && id(k)>=value_set.size()) id(++k)++;
      id.head(k).setZero();
      k=0;
    }

  } while((id<int(value_set.size())).all());
}

// [VERIFICATION] Keep the functional results only. The target does not
// supply the runtime allocation guard used by the original harness.
#define SVD_DEFAULT(M) JacobiSVD<M>
#line 425 "upstream/test/svd_common.h"
template<typename>
void svd_preallocate()
{
  Vector3f v(3.f, 2.f, 1.f);
  MatrixXf m = v.asDiagonal();

#line 433 "upstream/test/svd_common.h"
  SVD_DEFAULT(MatrixXf) svd;
#line 435 "upstream/test/svd_common.h"
  svd.compute(m);
  VERIFY_IS_APPROX(svd.singularValues(), v);

  SVD_DEFAULT(MatrixXf) svd2(3,3);
#line 440 "upstream/test/svd_common.h"
  svd2.compute(m);
#line 442 "upstream/test/svd_common.h"
  VERIFY_IS_APPROX(svd2.singularValues(), v);
  VERIFY_RAISES_ASSERT(svd2.matrixU());
  VERIFY_RAISES_ASSERT(svd2.matrixV());
  svd2.compute(m, ComputeFullU | ComputeFullV);
  VERIFY_IS_APPROX(svd2.matrixU(), Matrix3f::Identity());
  VERIFY_IS_APPROX(svd2.matrixV(), Matrix3f::Identity());
#line 449 "upstream/test/svd_common.h"
  svd2.compute(m);
#line 452 "upstream/test/svd_common.h"
  SVD_DEFAULT(MatrixXf) svd3(3,3,ComputeFullU|ComputeFullV);
#line 454 "upstream/test/svd_common.h"
  svd2.compute(m);
#line 456 "upstream/test/svd_common.h"
  VERIFY_IS_APPROX(svd2.singularValues(), v);
  VERIFY_IS_APPROX(svd2.matrixU(), Matrix3f::Identity());
  VERIFY_IS_APPROX(svd2.matrixV(), Matrix3f::Identity());
#line 460 "upstream/test/svd_common.h"
  svd2.compute(m, ComputeFullU|ComputeFullV);
#line 462 "upstream/test/svd_common.h"
}
#undef SVD_DEFAULT

// [VERIFICATION] The default JacobiSVD preconditioner is ColPivHouseholderQR.
// Retain the upstream invalid-input and assertion checks without the deleted QR variants.
#line 295 "upstream/test/svd_common.h"
template<typename Scalar>
EIGEN_DONT_INLINE Scalar zero() { return Scalar(0); }

// workaround aggressive optimization in ICC
template<typename T> EIGEN_DONT_INLINE  T sub(T a, T b) { return a - b; }

// This function verifies we don't iterate infinitely on nan/inf values,
// and that info() returns InvalidInput.
template<typename SvdType, typename MatrixType>
void svd_inf_nan()
{
  SvdType svd;
  typedef typename MatrixType::Scalar Scalar;
  Scalar some_inf = Scalar(1) / zero<Scalar>();
  VERIFY(sub(some_inf, some_inf) != sub(some_inf, some_inf));
  svd.compute(MatrixType::Constant(10,10,some_inf), ComputeFullU | ComputeFullV);
  VERIFY(svd.info() == InvalidInput);

  Scalar nan = std::numeric_limits<Scalar>::quiet_NaN();
  VERIFY(nan != nan);
  svd.compute(MatrixType::Constant(10,10,nan), ComputeFullU | ComputeFullV);
  VERIFY(svd.info() == InvalidInput);

  MatrixType m = MatrixType::Zero(10,10);
  m(internal::random<int>(0,9), internal::random<int>(0,9)) = some_inf;
  svd.compute(m, ComputeFullU | ComputeFullV);
  VERIFY(svd.info() == InvalidInput);

  m = MatrixType::Zero(10,10);
  m(internal::random<int>(0,9), internal::random<int>(0,9)) = nan;
  svd.compute(m, ComputeFullU | ComputeFullV);
  VERIFY(svd.info() == InvalidInput);

  // regression test for bug 791
  m.resize(3,3);
  m << 0,    2*NumTraits<Scalar>::epsilon(),  0.5,
       0,   -0.5,                             0,
       nan,  0,                               0;
  svd.compute(m, ComputeFullU | ComputeFullV);
  VERIFY(svd.info() == InvalidInput);

  m.resize(4,4);
  m <<  1, 0, 0, 0,
        0, 3, 1, 2e-308,
        1, 0, 1, nan,
        0, nan, nan, 0;
  svd.compute(m, ComputeFullU | ComputeFullV);
  VERIFY(svd.info() == InvalidInput);
}

#line 464 "upstream/test/svd_common.h"
template<typename SvdType,typename MatrixType>
void svd_verify_assert(const MatrixType& m, bool fullOnly = false)
{
  typedef typename MatrixType::Scalar Scalar;
  Index rows = m.rows();
  Index cols = m.cols();

  enum {
    RowsAtCompileTime = MatrixType::RowsAtCompileTime,
    ColsAtCompileTime = MatrixType::ColsAtCompileTime
  };

  typedef Matrix<Scalar, RowsAtCompileTime, 1> RhsType;
  RhsType rhs(rows);
  SvdType svd;
  VERIFY_RAISES_ASSERT(svd.matrixU())
  VERIFY_RAISES_ASSERT(svd.singularValues())
  VERIFY_RAISES_ASSERT(svd.matrixV())
  VERIFY_RAISES_ASSERT(svd.solve(rhs))
  VERIFY_RAISES_ASSERT(svd.transpose().solve(rhs))
  VERIFY_RAISES_ASSERT(svd.adjoint().solve(rhs))
  MatrixType a = MatrixType::Zero(rows, cols);
  a.setZero();
  svd.compute(a, 0);
  VERIFY_RAISES_ASSERT(svd.matrixU())
  VERIFY_RAISES_ASSERT(svd.matrixV())
  svd.singularValues();
  VERIFY_RAISES_ASSERT(svd.solve(rhs))

  svd.compute(a, ComputeFullU);
  svd.matrixU();
  VERIFY_RAISES_ASSERT(svd.matrixV())
  VERIFY_RAISES_ASSERT(svd.solve(rhs))
  svd.compute(a, ComputeFullV);
  svd.matrixV();
  VERIFY_RAISES_ASSERT(svd.matrixU())
  VERIFY_RAISES_ASSERT(svd.solve(rhs))

  if (!fullOnly && ColsAtCompileTime == Dynamic)
  {
    svd.compute(a, ComputeThinU);
    svd.matrixU();
    VERIFY_RAISES_ASSERT(svd.matrixV())
    VERIFY_RAISES_ASSERT(svd.solve(rhs))
    svd.compute(a, ComputeThinV);
    svd.matrixV();
    VERIFY_RAISES_ASSERT(svd.matrixU())
    VERIFY_RAISES_ASSERT(svd.solve(rhs))
  }
  else
  {
    VERIFY_RAISES_ASSERT(svd.compute(a, ComputeThinU))
    VERIFY_RAISES_ASSERT(svd.compute(a, ComputeThinV))
  }
}

#line 1 "test_jacobisvd_modi.cpp (restore_default_threshold)"
// [VERIFICATION] Extend svd_common.h's threshold and rank checks. Use
// two distinct singular values with a known rank on each side of the cutoff.
static void restore_default_threshold() {
    using Solver = JacobiSVD<Matrix2d, NoQRPreconditioner>;
    Matrix2d m;
    m << 1., 0., 0., 0.125;
    Solver svd(m, ComputeFullU | ComputeFullV);
    const SVDBase<Solver>& base = svd;
    const double initial = base.threshold();
    svd.setThreshold(0.25);
#line 118 "upstream/test/svd_common.h"
    VERIFY(base.derived().rank() == 1 && base.threshold() == 0.25);
    svd.setThreshold(Default);
#line 130 "upstream/test/svd_common.h"
    VERIFY(base.threshold() == initial && base.rank() == 2);
    const Vector2d rhs(2., 0.5);
    const Vector2d x = svd.solve(rhs);
#line 137 "upstream/test/svd_common.h"
    VERIFY_IS_APPROX(m.adjoint()*(m*x), m.adjoint()*rhs);
}

#line 1 "test_jacobisvd_modi.cpp (svd_exact_nonzero)"
// [VERIFICATION] Extend the upstream rank check. A threshold can lower
// the numerical rank without making the smaller singular value zero.
static void svd_exact_nonzero() {
    Matrix2d m;
    m << 1., 0., 0., 0.125;
    JacobiSVD<Matrix2d, NoQRPreconditioner> svd(m, ComputeFullU | ComputeFullV);
    svd.setThreshold(0.25);
#line 118 "upstream/test/svd_common.h"
    VERIFY(svd.nonzeroSingularValues() == 2 && svd.rank() == 1);
    m(1,1) = 0.;
    svd.compute(m, ComputeFullU | ComputeFullV);
#line 130 "upstream/test/svd_common.h"
    VERIFY(svd.nonzeroSingularValues() == 1 && svd.rank() == 1);
}

#line 1 "test_jacobisvd_modi.cpp (driver)"
int main() {
    return eigen_test::run_repeated([] {
        // [VERIFICATION] jacobisvd.cpp:96-97 and the existing checks are outside the repeat loop.
        if (eigen_test::repeat == 1) {
            eigen_test::run("wide_float_10x12", [] {
                svd_verify_assert<JacobiSVD<MatrixXf>>(MatrixXf(10,12));
            });
            eigen_test::run("tall_complex_7x5", [] {
                svd_verify_assert<JacobiSVD<MatrixXcd>>(MatrixXcd(7,5));
            });
            eigen_test::run("float_3x3", [] { jacobisvd_method<Matrix3f>(); });
            eigen_test::run("full_complex_2x2", [] {
                svd_all_trivial_2x2<Matrix2cd>(full_svd_2x2<Matrix2cd>);
            });
            eigen_test::run("full_svd_2x2", [] {
                svd_all_trivial_2x2<Matrix2d>(full_svd_2x2<Matrix2d>);
            });
            eigen_test::run("preallocate", [] { svd_preallocate<void>(); });
            eigen_test::run("least_squares_2x2", [] {
                svd_all_trivial_2x2<Matrix2d>(least_svd_2x2);
            });
        }
        // [VERIFICATION] jacobisvd.cpp:121 runs once per upstream repetition.
        eigen_test::run("inf_nan_float", [] { svd_inf_nan<JacobiSVD<MatrixXf>, MatrixXf>(); });
        eigen_test::run("restore_default_threshold", [] { restore_default_threshold(); });
        eigen_test::run("svd_exact_nonzero", [] { svd_exact_nonzero(); });
    });
}
