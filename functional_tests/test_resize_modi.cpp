// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2009 Keir Mierle <mierle@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 12 "upstream/test/resize.cpp"
template<DenseIndex rows, DenseIndex cols>
void resizeLikeTest()
{
  MatrixXf A(rows, cols);
  MatrixXf B;
  Matrix<double, rows, cols> C;
  B.resizeLike(A);
  C.resizeLike(B);  // Shouldn't crash.
  VERIFY(B.rows() == rows && B.cols() == cols);

  VectorXf x(rows);
  RowVectorXf y;
  y.resizeLike(x);
  VERIFY(y.rows() == 1 && y.cols() == rows);

  y.resize(cols);
  x.resizeLike(y);
  VERIFY(x.rows() == cols && x.cols() == 1);
}

void resizeLikeTest12() { resizeLikeTest<1,2>(); }
void resizeLikeTest1020() { resizeLikeTest<10,20>(); }
void resizeLikeTest31() { resizeLikeTest<3,1>(); }

#line 1 "test_resize_modi.cpp (resize_view_dimensions)"
// [VERIFICATION] Repeat resizeLike shape checks through dense base references. View extents must stay unchanged.
static void resize_view_dimensions() {
    MatrixXf matrix = MatrixXf::Ones(2, 3);
    auto view = matrix.block(0, 1, 2, 2);
    DenseBase<decltype(view)>& base = view;
    base.resize(2, 2);
#line 20 "upstream/test/resize.cpp"
    VERIFY(view.rows() == 2 && view.cols() == 2 && base.nonZeros() == 4);
    auto row = matrix.row(0);
    DenseBase<decltype(row)>& rowBase = row;
    rowBase.resize(3);
#line 25 "upstream/test/resize.cpp"
    VERIFY(row.rows() == 1 && row.cols() == 3);
    auto col = matrix.col(1);
    DenseBase<decltype(col)>& colBase = col;
    colBase.resize(2);
#line 29 "upstream/test/resize.cpp"
    VERIFY(col.rows() == 2 && col.cols() == 1);
}

#line 1 "test_resize_modi.cpp (fixed_axis_resize)"
// [VERIFICATION] Extend dimension checks to both NoChange overloads. Old contents are unspecified.
static void fixed_axis_resize() {
    MatrixXd m(2,3);
    m.resize(NoChange,5);
#line 27 "upstream/test/resize.cpp"
    VERIFY(m.rows()==2 && m.cols()==5);
    m.resize(1,NoChange);
#line 28 "upstream/test/resize.cpp"
    VERIFY(m.rows()==1 && m.cols()==5);
}

#line 1 "test_resize_modi.cpp (driver)"
// [VERIFICATION] Register the original calls and record their checks.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_1x2", [] { resizeLikeTest12(); });
        eigen_test::run("float_10x20", [] { resizeLikeTest1020(); });
        eigen_test::run("float_3x1", [] { resizeLikeTest31(); });
        eigen_test::run("resize_view_dimensions", [] { resize_view_dimensions(); });
        eigen_test::run("fixed_axis_resize", [] { fixed_axis_resize(); });
    });
}
