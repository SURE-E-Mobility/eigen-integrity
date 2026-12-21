// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008-2009 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] The product has no selfadjoint_product_impl specialization. Compare reconstructed views before multiplication.
#include "support/support.hpp"

using namespace Eigen;

#line 12 "upstream/test/product_symm.cpp"
template<typename Scalar, int Size, int OtherSize> void symm(int size = Size, int othersize = OtherSize)
{
  typedef Matrix<Scalar, Size, Size> MatrixType;
  typedef Matrix<Scalar, Size, OtherSize> Rhs1;
  typedef Matrix<Scalar, OtherSize, Size> Rhs2;
  enum { order = OtherSize==1 ? 0 : RowMajor };
  typedef Matrix<Scalar, Size, OtherSize,order> Rhs3;

  Index rows = size;
  Index cols = size;

  MatrixType m1 = MatrixType::Random(rows, cols),
             m2 = MatrixType::Random(rows, cols), m3;

  m1 = (m1+m1.adjoint()).eval();
#line 35 "upstream/test/product_symm.cpp"
  m2 = m1.template triangularView<Lower>();
  m3 = m2.template selfadjointView<Lower>();
  VERIFY_IS_EQUAL(m1, m3);
  // [VERIFICATION] Omit unrelated rhs initialisation from line 59.
  m2 = m1.template triangularView<Upper>();
#line 60 "upstream/test/product_symm.cpp"
  m3 = m2.template selfadjointView<Upper>();
  VERIFY_IS_EQUAL(m1, m3);
#line 109 "upstream/test/product_symm.cpp"
}

// [VERIFICATION] Isolate the left-hand expressions of upstream lines
// 44, 50, 56 with unit scaling. Use complex entries to distinguish
// transpose from adjoint. No replacement product kernel is linked.
template<class Scalar>
static void symm_views() {
    using M = Matrix<Scalar, Dynamic, Dynamic>;
    M m1(4,4);
    for (Index i = 0; i < m1.size(); ++i)
        m1(i) = Scalar(i % 7, (i * 3) % 11);
    m1 = (m1 + m1.adjoint()).eval();
    const M m2 = m1.template triangularView<Lower>();
    const auto lower = m2.template selfadjointView<Lower>();
#line 44 "upstream/test/product_symm.cpp"
    VERIFY_IS_APPROX(M(lower.transpose()), m1.transpose());
#line 50 "upstream/test/product_symm.cpp"
    VERIFY_IS_APPROX(M(lower.conjugate()), m1.conjugate());
#line 56 "upstream/test/product_symm.cpp"
    VERIFY_IS_APPROX(M(lower.adjoint()), m1.adjoint());
}

#line 1 "test_product_symm_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_dynamic", [&] { symm<float,Dynamic,Dynamic>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE),internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
        eigen_test::run("double_dynamic", [&] { symm<double,Dynamic,Dynamic>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE),internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
        eigen_test::run("views_complex_float", [] { symm_views<std::complex<float>>(); });
        eigen_test::run("views_complex_double", [] { symm_views<std::complex<double>>(); });
    });
}
