// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2015 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain real storage-identity checks. The writable complex real view is omitted.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 12 "upstream/test/is_same_dense.cpp"
using internal::is_same_dense;

#line 14 "upstream/test/is_same_dense.cpp"
void test_is_same_dense()

#line 15 "upstream/test/is_same_dense.cpp"
{
  typedef Matrix<double,Dynamic,Dynamic,ColMajor> ColMatrixXd;

#line 18 "upstream/test/is_same_dense.cpp"
  ColMatrixXd m1(10,10);

#line 20 "upstream/test/is_same_dense.cpp"
  Ref<ColMatrixXd> ref_m1(m1);

#line 22 "upstream/test/is_same_dense.cpp"
  Ref<const ColMatrixXd> const_ref_m1(m1);

  VERIFY(is_same_dense(m1,m1));
  VERIFY(is_same_dense(m1,ref_m1));
  VERIFY(is_same_dense(const_ref_m1,m1));
  VERIFY(is_same_dense(const_ref_m1,ref_m1));

  VERIFY(is_same_dense(m1.block(0,0,m1.rows(),m1.cols()),m1));
  VERIFY(!is_same_dense(m1.row(0),m1.col(0)));

  Ref<const ColMatrixXd> const_ref_m1_row(m1.row(1));
  VERIFY(!is_same_dense(m1.row(1),const_ref_m1_row));

  Ref<const ColMatrixXd> const_ref_m1_col(m1.col(1));
  VERIFY(is_same_dense(m1.col(1),const_ref_m1_col));

#line 41 "upstream/test/is_same_dense.cpp"
}

#line 1 "test_is_same_dense_modi.cpp (driver)"
// [VERIFICATION] Register the selected original calls with the test runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("real_matrix_views", [] { test_is_same_dense(); });
    });
}
