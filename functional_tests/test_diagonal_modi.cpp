// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2006-2010 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Selected diagonal cases with known sizes. Random-size and assertion cases require a separate check of the available operations.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 12 "upstream/test/diagonal.cpp"
template<typename MatrixType> void diagonal(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;

  Index rows = m.rows();
  Index cols = m.cols();

  MatrixType m1 = MatrixType::Random(rows, cols),
             m2 = MatrixType::Random(rows, cols);

  Scalar s1 = internal::random<Scalar>();

  //check diagonal()
  VERIFY_IS_APPROX(m1.diagonal(), m1.transpose().diagonal());
  m2.diagonal() = 2 * m1.diagonal();
  m2.diagonal()[0] *= 3;

  if (rows>2)
  {
    enum {
      N1 = MatrixType::RowsAtCompileTime>2 ?  2 : 0,
      N2 = MatrixType::RowsAtCompileTime>1 ? -1 : 0
    };

    // check sub/super diagonal
    if(MatrixType::SizeAtCompileTime!=Dynamic)
    {
      VERIFY(m1.template diagonal<N1>().RowsAtCompileTime == m1.diagonal(N1).size());
      VERIFY(m1.template diagonal<N2>().RowsAtCompileTime == m1.diagonal(N2).size());
    }

    m2.template diagonal<N1>() = 2 * m1.template diagonal<N1>();
    VERIFY_IS_APPROX(m2.template diagonal<N1>(), static_cast<Scalar>(2) * m1.diagonal(N1));
    m2.template diagonal<N1>()[0] *= 3;
    VERIFY_IS_APPROX(m2.template diagonal<N1>()[0], static_cast<Scalar>(6) * m1.template diagonal<N1>()[0]);


    m2.template diagonal<N2>() = 2 * m1.template diagonal<N2>();
    m2.template diagonal<N2>()[0] *= 3;
    VERIFY_IS_APPROX(m2.template diagonal<N2>()[0], static_cast<Scalar>(6) * m1.template diagonal<N2>()[0]);

    m2.diagonal(N1) = 2 * m1.diagonal(N1);
    VERIFY_IS_APPROX(m2.template diagonal<N1>(), static_cast<Scalar>(2) * m1.diagonal(N1));
    m2.diagonal(N1)[0] *= 3;
    VERIFY_IS_APPROX(m2.diagonal(N1)[0], static_cast<Scalar>(6) * m1.diagonal(N1)[0]);

    m2.diagonal(N2) = 2 * m1.diagonal(N2);
    VERIFY_IS_APPROX(m2.template diagonal<N2>(), static_cast<Scalar>(2) * m1.diagonal(N2));
    m2.diagonal(N2)[0] *= 3;
    VERIFY_IS_APPROX(m2.diagonal(N2)[0], static_cast<Scalar>(6) * m1.diagonal(N2)[0]);

    m2.diagonal(N2).x() = s1;
    VERIFY_IS_APPROX(m2.diagonal(N2).x(), s1);
    m2.diagonal(N2).coeffRef(0) = Scalar(2)*s1;
    VERIFY_IS_APPROX(m2.diagonal(N2).coeff(0), Scalar(2)*s1);
  }

  VERIFY( m1.diagonal( cols).size()==0 );
  VERIFY( m1.diagonal(-rows).size()==0 );
}

#line 1 "test_diagonal_modi.cpp (const_offset_views)"
// [VERIFICATION] Repeat the original offset checks with const matrices and explicit coefficient access.
static void const_offset_views() {
    Matrix3d m;
    m << 1., 2., 3., 4., 5., 6., 7., 8., 9.;
    const Matrix3d& original = m;
    auto upper = m.diagonal(1);
    const auto& readonly = upper;
#line 39 "upstream/test/diagonal.cpp"
    VERIFY(original.diagonal<1>().size() == original.diagonal(1).size());
#line 40 "upstream/test/diagonal.cpp"
    VERIFY(original.diagonal<-1>().size() == original.diagonal(-1).size());
    upper.coeffRef(0, 0) *= 2.;
#line 44 "upstream/test/diagonal.cpp"
    VERIFY_IS_APPROX(readonly.coeff(0, 0), 4.);
    upper.coeffRef(0, 0) *= 3.;
#line 46 "upstream/test/diagonal.cpp"
    VERIFY_IS_APPROX(readonly.coeffRef(0, 0), 12.);
#line 54 "upstream/test/diagonal.cpp"
    VERIFY_IS_APPROX(readonly.coeffRef(1), m(1, 2));
#line 64 "upstream/test/diagonal.cpp"
    VERIFY(readonly.data() == &m(0, 1));
#line 66 "upstream/test/diagonal.cpp"
    VERIFY_IS_APPROX(original.diagonal(-1).coeff(0), 4.);
}

#line 1 "test_diagonal_modi.cpp (diagonal_trace)"
// [VERIFICATION] Sum the original diagonal coordinates independently of diagonal().
static void diagonal_trace() {
    Matrix3d a;
    const double x = double(eigen_test::repeat);
    a << x, 4., 6., 9., -2., 7., 8., 2., 3.;
#line 25 "upstream/test/diagonal.cpp"
    VERIFY_IS_EQUAL(a.trace(), x+1.);
}

#line 1 "test_diagonal_modi.cpp (driver)"
// [VERIFICATION] Register the original calls and record their checks.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_1x1", [] { diagonal(Matrix<float, 1, 1>()); });
        eigen_test::run("float_4x9", [] { diagonal(Matrix<float, 4, 9>()); });
        eigen_test::run("float_7x3", [] { diagonal(Matrix<float, 7, 3>()); });
        eigen_test::run("double_4x4", [] { diagonal(Matrix4d()); });
        eigen_test::run("float_dynamic_rows_3x4", [] { diagonal(Matrix<float,Dynamic,4>(3, 4)); });
        eigen_test::run("const_offset_views", [] { const_offset_views(); });
        eigen_test::run("diagonal_trace", [] { diagonal_trace(); });
    });
}
