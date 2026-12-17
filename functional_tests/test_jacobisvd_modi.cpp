// [VERIFICATION] Retain the one-time original MatrixBase test for singular values and SVD solves.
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

// [VERIFICATION] test/jacobisvd.cpp lines 100 and 142 call these shared tests.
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

// [VERIFICATION] Only the original square, real NoQR case (jacobisvd.cpp:33).
static void full_svd_2x2(const Matrix2d& m, bool) {
  using SvdType = JacobiSVD<Matrix2d, NoQRPreconditioner>;
#line 250 "upstream/test/svd_common.h"
  SvdType fullSvd(m, ComputeFullU|ComputeFullV);
  svd_check_full(m, fullSvd);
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

#line 1 "test_jacobisvd_modi.cpp (driver)"
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_3x3", [] { jacobisvd_method<Matrix3f>(); });
        eigen_test::run("full_svd_2x2", [] { svd_all_trivial_2x2<Matrix2d>(full_svd_2x2); });
        eigen_test::run("preallocate", [] { svd_preallocate<void>(); });
    });
}
