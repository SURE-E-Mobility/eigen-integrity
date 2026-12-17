// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2019 David Tellenbach <david.tellenbach@tellnotes.org>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep the selected upstream checks and their original line numbers.
#include "support/support.hpp"

using namespace Eigen;

#line 60 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
template<typename Scalar>
void constructorTest()
{
  typedef DiagonalMatrix<Scalar, 0> DiagonalMatrix0;
  typedef DiagonalMatrix<Scalar, 3> DiagonalMatrix3;
  typedef DiagonalMatrix<Scalar, 4> DiagonalMatrix4;
  typedef DiagonalMatrix<Scalar, Dynamic> DiagonalMatrixX;

  Scalar raw[7];
  for (int k = 0; k < 7; ++k) raw[k] = internal::random<Scalar>();

  // Fixed-sized matrices
#line 72 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrix0 a {{}};
    VERIFY(a.rows() == 0);
    VERIFY(a.cols() == 0);
#line 78 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  }
#line 79 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrix3 a {{raw[0], raw[1], raw[2]}};
    VERIFY(a.rows() == 3);
    VERIFY(a.cols() == 3);
    typename DiagonalMatrix3::DenseMatrixType m = a.toDenseMatrix();
    for (Index k = 0; k < a.rows(); ++k) VERIFY(m(k, k) == raw[k]);
  }
  {
    DiagonalMatrix4 a {{raw[0], raw[1], raw[2], raw[3]}};
    VERIFY(a.rows() == 4);
    VERIFY(a.cols() == 4);
    typename DiagonalMatrix4::DenseMatrixType m = a.toDenseMatrix();
    for (Index k = 0; k < a.rows(); ++k) VERIFY(m(k, k) == raw[k]);
  }

  // dynamically sized matrices
#line 95 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrixX a{{}};
    VERIFY(a.rows() == 0);
    VERIFY(a.rows() == 0);
#line 101 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  }
#line 102 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrixX a{{raw[0], raw[1], raw[2], raw[3], raw[4], raw[5], raw[6]}};
    VERIFY(a.rows() == 7);
    VERIFY(a.rows() == 7);
    typename DiagonalMatrixX::DenseMatrixType m = a.toDenseMatrix();
    for (Index k = 0; k < a.rows(); ++k) VERIFY(m(k, k) == raw[k]);
  }
}

// [VERIFICATION] Preserve the upstream float specialization for the same sizes.
#line 111 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
template<>
void constructorTest<float>()
{
  typedef float Scalar;

  typedef DiagonalMatrix<Scalar, 0> DiagonalMatrix0;
  typedef DiagonalMatrix<Scalar, 3> DiagonalMatrix3;
  typedef DiagonalMatrix<Scalar, 4> DiagonalMatrix4;
  typedef DiagonalMatrix<Scalar, 5> DiagonalMatrix5;
  typedef DiagonalMatrix<Scalar, Dynamic> DiagonalMatrixX;

  Scalar raw[7];
  for (int k = 0; k < 7; ++k) raw[k] = internal::random<Scalar>();

  // Fixed-sized matrices
#line 126 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrix0 a {{}};
    VERIFY(a.rows() == 0);
    VERIFY(a.cols() == 0);
#line 132 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  }
#line 133 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrix3 a {{raw[0], raw[1], raw[2]}};
    VERIFY(a.rows() == 3);
    VERIFY(a.cols() == 3);
    typename DiagonalMatrix3::DenseMatrixType m = a.toDenseMatrix();
    for (Index k = 0; k < a.rows(); ++k) VERIFY(m(k, k) == raw[k]);
  }
  {
    DiagonalMatrix4 a {{raw[0], raw[1], raw[2], raw[3]}};
    VERIFY(a.rows() == 4);
    VERIFY(a.cols() == 4);
    typename DiagonalMatrix4::DenseMatrixType m = a.toDenseMatrix();
    for (Index k = 0; k < a.rows(); ++k) VERIFY(m(k, k) == raw[k]);
  }

  // dynamically sized matrices
#line 149 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrixX a{{}};
    VERIFY(a.rows() == 0);
    VERIFY(a.rows() == 0);
#line 155 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  }
#line 156 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
  {
    DiagonalMatrixX a{{raw[0], raw[1], raw[2], raw[3], raw[4], raw[5], raw[6]}};
    VERIFY(a.rows() == 7);
    VERIFY(a.rows() == 7);
    typename DiagonalMatrixX::DenseMatrixType m = a.toDenseMatrix();
    for (Index k = 0; k < a.rows(); ++k) VERIFY(m(k, k) == raw[k]);
  }
#line 166 "upstream/test/diagonal_matrix_variadic_ctor.cpp"
}

#line 1 "test_diagonal_matrix_variadic_ctor_modi.cpp (driver)"
// [VERIFICATION] Record each selected upstream call separately.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_diagonal", [] { constructorTest<float>(); });
        eigen_test::run("int_diagonal", [] { constructorTest<int>(); });
    });
}
