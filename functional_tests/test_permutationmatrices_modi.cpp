// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2009 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep bug 890 once, and repeat the two original fixed-size permutation cases.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 145 "upstream/test/permutationmatrices.cpp"
template<typename T>
void bug890()
{
  typedef Matrix<T, Dynamic, Dynamic> MatrixType;
  typedef Matrix<T, Dynamic, 1> VectorType;
  typedef Stride<Dynamic,Dynamic> S;
  typedef Map<MatrixType, Aligned, S> MapType;
  typedef PermutationMatrix<Dynamic> Perm;

  VectorType v1(2), v2(2), op(4), rhs(2);
  v1 << 666,667;
  op << 1,0,0,1;
  rhs << 42,42;

  Perm P(2);
  P.indices() << 1, 0;

  MapType(v1.data(),2,1,S(1,1)) = P * MapType(rhs.data(),2,1,S(1,1));
  VERIFY_IS_APPROX(v1, (P * rhs).eval());

  MapType(v1.data(),2,1,S(1,1)) = P.inverse() * MapType(rhs.data(),2,1,S(1,1));
  VERIFY_IS_APPROX(v1, (P.inverse() * rhs).eval());
}

// [VERIFICATION] Local copy of the original test/main.h input helper.
template<typename PermutationVectorType>
void randomPermutationVector(PermutationVectorType& v, Index size)
{
  typedef typename PermutationVectorType::Scalar Scalar;
  v.resize(size);
  for(Index i = 0; i < size; ++i) v(i) = Scalar(i);
  if(size == 1) return;
  for(Index n = 0; n < 3 * size; ++n)
  {
    Index i = internal::random<Index>(0, size-1);
    Index j;
    do j = internal::random<Index>(0, size-1); while(j==i);
    std::swap(v(i), v(j));
  }
}

// [VERIFICATION] Keep permutation identities, products and row/column swaps.
#line 15 "upstream/test/permutationmatrices.cpp"
template<typename MatrixType> void permutationmatrices(const MatrixType& m)
{
  typedef typename MatrixType::Scalar Scalar;
  enum { Rows = MatrixType::RowsAtCompileTime, Cols = MatrixType::ColsAtCompileTime,
         Options = MatrixType::Options };
  typedef PermutationMatrix<Rows> LeftPermutationType;
  typedef Transpositions<Rows> LeftTranspositionsType;
  typedef Matrix<int, Rows, 1> LeftPermutationVectorType;
  typedef Map<LeftPermutationType> MapLeftPerm;
  typedef PermutationMatrix<Cols> RightPermutationType;
  typedef Transpositions<Cols> RightTranspositionsType;
  typedef Matrix<int, Cols, 1> RightPermutationVectorType;
  typedef Map<RightPermutationType> MapRightPerm;

  Index rows = m.rows();
  Index cols = m.cols();
#line 32 "upstream/test/permutationmatrices.cpp"
  MatrixType m_original = MatrixType::Random(rows,cols);
  LeftPermutationVectorType lv;
  randomPermutationVector(lv, rows);
  LeftPermutationType lp(lv);
  RightPermutationVectorType rv;
  randomPermutationVector(rv, cols);
  RightPermutationType rp(rv);
  LeftTranspositionsType lt(lv);
  RightTranspositionsType rt(rv);
  MatrixType m_permuted = MatrixType::Random(rows,cols);
  // [VERIFICATION] Keep the original assignments without the temporary-count instrumentation.
  m_permuted = lp * m_original * rp;
#line 45 "upstream/test/permutationmatrices.cpp"
  for (int i=0; i<rows; i++)
    for (int j=0; j<cols; j++)
        VERIFY_IS_APPROX(m_permuted(lv(i),j), m_original(i,rv(j)));

  Matrix<Scalar,Rows,Rows> lm(lp);
  Matrix<Scalar,Cols,Cols> rm(rp);

  VERIFY_IS_APPROX(m_permuted, lm*m_original*rm);
#line 54 "upstream/test/permutationmatrices.cpp"
  m_permuted = m_original;
  m_permuted = lp * m_permuted * rp;
#line 56 "upstream/test/permutationmatrices.cpp"
  VERIFY_IS_APPROX(m_permuted, lm*m_original*rm);

  LeftPermutationType lpi;
  lpi = lp.inverse();
  VERIFY_IS_APPROX(lpi*m_permuted,lp.inverse()*m_permuted);

  VERIFY_IS_APPROX(lp.inverse()*m_permuted*rp.inverse(), m_original);
  VERIFY_IS_APPROX(lv.asPermutation().inverse()*m_permuted*rv.asPermutation().inverse(), m_original);
  VERIFY_IS_APPROX(MapLeftPerm(lv.data(),lv.size()).inverse()*m_permuted*MapRightPerm(rv.data(),rv.size()).inverse(), m_original);
#line 66 "upstream/test/permutationmatrices.cpp"
  VERIFY((lp*lp.inverse()).toDenseMatrix().isIdentity());
  VERIFY((lv.asPermutation()*lv.asPermutation().inverse()).toDenseMatrix().isIdentity());
  VERIFY((MapLeftPerm(lv.data(),lv.size())*MapLeftPerm(lv.data(),lv.size()).inverse()).toDenseMatrix().isIdentity());

  LeftPermutationVectorType lv2;
  randomPermutationVector(lv2, rows);
  LeftPermutationType lp2(lv2);
  Matrix<Scalar,Rows,Rows> lm2(lp2);
  VERIFY_IS_APPROX((lp*lp2).toDenseMatrix().template cast<Scalar>(), lm*lm2);
  VERIFY_IS_APPROX((lv.asPermutation()*lv2.asPermutation()).toDenseMatrix().template cast<Scalar>(), lm*lm2);
  VERIFY_IS_APPROX((MapLeftPerm(lv.data(),lv.size())*MapLeftPerm(lv2.data(),lv2.size())).toDenseMatrix().template cast<Scalar>(), lm*lm2);
#line 78 "upstream/test/permutationmatrices.cpp"
  LeftPermutationType identityp;
  identityp.setIdentity(rows);
  VERIFY_IS_APPROX(m_original, identityp*m_original);
#line 99 "upstream/test/permutationmatrices.cpp"
  if(rows>1 && cols>1)
  {
    lp2 = lp;
    Index i = internal::random<Index>(0, rows-1);
    Index j;
    do j = internal::random<Index>(0, rows-1); while(j==i);
    lp2.applyTranspositionOnTheLeft(i, j);
    lm = lp;
    lm.row(i).swap(lm.row(j));
    VERIFY_IS_APPROX(lm, lp2.toDenseMatrix().template cast<Scalar>());

    RightPermutationType rp2 = rp;
    i = internal::random<Index>(0, cols-1);
    do j = internal::random<Index>(0, cols-1); while(j==i);
    rp2.applyTranspositionOnTheRight(i, j);
    rm = rp;
    rm.col(i).swap(rm.col(j));
    VERIFY_IS_APPROX(rm, rp2.toDenseMatrix().template cast<Scalar>());
  }
#line 126 "upstream/test/permutationmatrices.cpp"
  m_permuted = m_original;
  lp = lt;
  rp = rt;
  // [VERIFICATION] Same assignment as line 129 without counting temporaries.
  m_permuted = lt * m_permuted * rt;
#line 130 "upstream/test/permutationmatrices.cpp"
  VERIFY_IS_APPROX(m_permuted, lp*m_original*rp.transpose());

  VERIFY_IS_APPROX(lt.inverse()*m_permuted*rt.inverse(), m_original);

  // Check inplace transpositions
  m_permuted = m_original;
  VERIFY_IS_APPROX(m_permuted = lt * m_permuted, lp * m_original);
  m_permuted = m_original;
  VERIFY_IS_APPROX(m_permuted = lt.inverse() * m_permuted, lp.inverse() * m_original);
  m_permuted = m_original;
  VERIFY_IS_APPROX(m_permuted = m_permuted * rt, m_original * rt);
  m_permuted = m_original;
  VERIFY_IS_APPROX(m_permuted = m_permuted * rt.inverse(), m_original * rt.inverse());
}

#line 1 "test_permutationmatrices_modi.cpp (mapped_permutations_and_swaps)"
// [VERIFICATION] Use one row swap in the original mapping, inverse and identity checks. Maps stay read-only.
static void mapped_permutations_and_swaps() {
    int indices[] = {1, 0, 2};
    const Map<PermutationMatrix<3>> mapped(indices);
    PermutationMatrix<3> p(mapped);
    PermutationMatrix<Dynamic> assigned(3);
    assigned = mapped;
    Matrix3d original;
    original << 1., 2., 3., 4., 5., 6., 7., 8., 9.;
    Matrix3d swapped;
    swapped << 4., 5., 6., 1., 2., 3., 7., 8., 9.;
#line 47 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_APPROX(p * original, swapped);
#line 52 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_APPROX(assigned * original, swapped);
#line 60 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_APPROX((p.inverse().toDenseMatrix().cast<double>() * swapped).eval(), original);
#line 66 "upstream/test/permutationmatrices.cpp"
    VERIFY((p.inverse() * p).toDenseMatrix().isIdentity());
#line 68 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_EQUAL(p.determinant(), Index(-1));
    Transpositions<3> tr;
    tr.setIdentity();
#line 80 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_APPROX(tr * original, original);
    tr(0) = 1;
    tr[1] = 1;
    const auto& view = tr;
#line 108 "upstream/test/permutationmatrices.cpp"
    VERIFY(view(0) == 1 && view[1] == 1);
    const Map<Transpositions<3>> fixed(tr.indices().data());
    const Map<Transpositions<Dynamic>> dynamic(tr.indices().data(), 3);
    Transpositions<3> copied(fixed);
    Transpositions<Dynamic> other(3);
    other = dynamic;
#line 130 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_APPROX(copied * original, swapped);
#line 132 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_APPROX(other.inverse() * swapped, original);
}

#line 1 "test_permutationmatrices_modi.cpp (permutation_from_swaps)"
// [VERIFICATION] Construct the permutation from two non-commuting row swaps.
static void permutation_from_swaps() {
    Transpositions<3> swaps;
    swaps.setIdentity();
    swaps(0) = 1;
    swaps(1) = 2;
    const PermutationMatrix<3> p(swaps);
    Vector3d input, expected;
    input << 4., 8., -double(eigen_test::repeat);
    expected << input(1), input(2), input(0);
#line 39 "upstream/test/permutationmatrices.cpp"
    VERIFY(p.indices()(0)==2 && p.indices()(1)==0 && p.indices()(2)==1);
#line 43 "upstream/test/permutationmatrices.cpp"
    VERIFY_IS_APPROX(p*input,expected);
}

#line 1 "test_permutationmatrices_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("permutation_matrix3f", [] { permutationmatrices(Matrix3f()); });
        eigen_test::run("permutation_matrix4d", [] { permutationmatrices(Matrix4d()); });
        if (eigen_test::repeat == 1)
            eigen_test::run("map_permutation", [] { bug890<double>(); });
        eigen_test::run("mapped_permutations_and_swaps", [] { mapped_permutations_and_swaps(); });
        eigen_test::run("permutation_from_swaps", [] { permutation_from_swaps(); });
    });
}
