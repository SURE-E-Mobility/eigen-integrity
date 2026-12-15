// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2006-2008 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Product DenseStorage has no temporary counter hooks. Execute each operation and check its numerical result only.
#include "support/support.hpp"

using namespace Eigen;

#line 14 "upstream/test/product_notemporary.cpp"
template<typename Dst, typename Lhs, typename Rhs>
void check_scalar_multiple3(Dst &dst, const Lhs& A, const Rhs& B)
{
  dst.noalias()  = A * B;
#line 18 "upstream/test/product_notemporary.cpp"
  VERIFY_IS_APPROX( dst, (A.eval() * B.eval()).eval() );
  dst.noalias() += A * B;
#line 20 "upstream/test/product_notemporary.cpp"
  VERIFY_IS_APPROX( dst, 2*(A.eval() * B.eval()).eval() );
  dst.noalias() -= A * B;
#line 22 "upstream/test/product_notemporary.cpp"
  VERIFY_IS_APPROX( dst, (A.eval() * B.eval()).eval() );
#line 23 "upstream/test/product_notemporary.cpp"
}

#define CALL_SUBTEST(expr) do { expr; } while (false)
#line 25 "upstream/test/product_notemporary.cpp"
template<typename Dst, typename Lhs, typename Rhs, typename S2>
void check_scalar_multiple2(Dst &dst, const Lhs& A, const Rhs& B, S2 s2)
{
  CALL_SUBTEST( check_scalar_multiple3(dst, A,    B) );
  CALL_SUBTEST( check_scalar_multiple3(dst, A,   -B) );
  CALL_SUBTEST( check_scalar_multiple3(dst, A, s2*B) );
  CALL_SUBTEST( check_scalar_multiple3(dst, A, B*s2) );
  CALL_SUBTEST( check_scalar_multiple3(dst, A, (B*s2).conjugate()) );
}

template<typename Dst, typename Lhs, typename Rhs, typename S1, typename S2>
void check_scalar_multiple1(Dst &dst, const Lhs& A, const Rhs& B, S1 s1, S2 s2)
{
  CALL_SUBTEST( check_scalar_multiple2(dst,    A, B, s2) );
  CALL_SUBTEST( check_scalar_multiple2(dst,   -A, B, s2) );
  CALL_SUBTEST( check_scalar_multiple2(dst, s1*A, B, s2) );
  CALL_SUBTEST( check_scalar_multiple2(dst, A*s1, B, s2) );
  CALL_SUBTEST( check_scalar_multiple2(dst, (A*s1).conjugate(), B, s2) );
}

template<typename MatrixType> void product_notemporary(const MatrixType& m)
{
#line 49 "upstream/test/product_notemporary.cpp"
  typedef typename MatrixType::Scalar Scalar;
  typedef typename MatrixType::RealScalar RealScalar;
  typedef Matrix<Scalar, 1, Dynamic> RowVectorType;
  typedef Matrix<Scalar, Dynamic, 1> ColVectorType;
  typedef Matrix<Scalar, Dynamic, Dynamic, ColMajor> ColMajorMatrixType;
  typedef Matrix<Scalar, Dynamic, Dynamic, RowMajor> RowMajorMatrixType;

  Index rows = m.rows();
  Index cols = m.cols();

  ColMajorMatrixType m1 = MatrixType::Random(rows, cols),
                     m2 = MatrixType::Random(rows, cols),
                     m3(rows, cols);
  RowVectorType rv1 = RowVectorType::Random(rows), rvres(rows);
  ColVectorType cv1 = ColVectorType::Random(cols), cvres(cols);
  RowMajorMatrixType rm3(rows, cols);

  Scalar s1 = internal::random<Scalar>(),
         s2 = internal::random<Scalar>(),
         s3 = internal::random<Scalar>();

  Index c0 = internal::random<Index>(4,cols-8),
        c1 = internal::random<Index>(8,cols-c0),
        r0 = internal::random<Index>(4,cols-8),
        r1 = internal::random<Index>(8,rows-r0);
#line 185 "upstream/test/product_notemporary.cpp"
  // exhaustively check all scalar multiple combinations:
  {
    // Generic path:
    check_scalar_multiple1(m3, m1, m2, s1, s2);
    // Force fall back to coeff-based:
    typename ColMajorMatrixType::BlockXpr m3_blck = m3.block(r0,r0,1,1);
    check_scalar_multiple1(m3_blck, m1.block(r0,c0,1,1), m2.block(c0,r0,1,1), s1, s2);
  }
}
#undef CALL_SUBTEST

#line 1 "test_product_notemporary_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        const int s = internal::random<int>(16, EIGEN_TEST_MAX_SIZE);
        eigen_test::run("float_scalar_multiples", [&] { product_notemporary(MatrixXf(s, s)); });
        eigen_test::run("double_scalar_multiples", [&] { product_notemporary(MatrixXd(s, s)); });
    });
}
