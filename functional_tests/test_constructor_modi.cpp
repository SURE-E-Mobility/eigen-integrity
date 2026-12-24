// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2017 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Selected scalar and dimension assertions. The upstream temporary-allocation instrumentation requires separate test harness support.
#include "support/support.hpp" // [VERIFICATION] Connect the original test to the runner.

using namespace Eigen;

#line 23 "upstream/test/constructor.cpp"
enum my_sizes { M = 12, N = 7};

#line 1 "test_constructor_modi.cpp (adapter)"
void constructor_values()
{
#line 50 "upstream/test/constructor.cpp"
  {
    Matrix<Index,1,1> a(123);
    VERIFY_IS_EQUAL(a[0], 123);
  }
  {
    Matrix<Index,1,1> a(123.0);
    VERIFY_IS_EQUAL(a[0], 123);
  }
  {
    Matrix<float,1,1> a(123);
    VERIFY_IS_EQUAL(a[0], 123.f);
  }
  {
    Array<Index,1,1> a(123);
    VERIFY_IS_EQUAL(a[0], 123);
  }
  {
    Array<Index,1,1> a(123.0);
    VERIFY_IS_EQUAL(a[0], 123);
  }
  {
    Array<float,1,1> a(123);
    VERIFY_IS_EQUAL(a[0], 123.f);
  }
  {
    Array<Index,3,3> a(123);
    VERIFY_IS_EQUAL(a(4), 123);
  }
  {
    Array<Index,3,3> a(123.0);
    VERIFY_IS_EQUAL(a(4), 123);
  }
  {
    Array<float,3,3> a(123);
    VERIFY_IS_EQUAL(a(4), 123.f);
  }
  {
    MatrixXi m1(M,N);
    VERIFY_IS_EQUAL(m1.rows(),M);
    VERIFY_IS_EQUAL(m1.cols(),N);
    ArrayXXi a1(M,N);
    VERIFY_IS_EQUAL(a1.rows(),M);
    VERIFY_IS_EQUAL(a1.cols(),N);
    VectorXi v1(M);
    VERIFY_IS_EQUAL(v1.size(),M);
    ArrayXi a2(M);
    VERIFY_IS_EQUAL(a2.size(),M);
  }
}

#line 1 "test_constructor_modi.cpp (constant_index_array)"
// [VERIFICATION] Supply an Index to the fixed-size Array scalar constructor.
static void constant_index_array() {
    const Index value = 3;
    const Array<float,2,2> a(value);
#line 33 "upstream/test/constructor.cpp"
    VERIFY(a.rows()==2 && a.cols()==2);
#line 35 "upstream/test/constructor.cpp"
    VERIFY(a(0,0)==3.f && a(1,0)==3.f && a(0,1)==3.f && a(1,1)==3.f);
}

#line 1 "test_constructor_modi.cpp (driver)"
// [VERIFICATION] Register the original calls and record their checks.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("scalar_and_dimensions", [] { constructor_values(); });
        eigen_test::run("constant_index_array", [] { constant_index_array(); });
    });
}
