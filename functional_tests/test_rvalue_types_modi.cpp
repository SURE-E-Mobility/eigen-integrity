// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2013 Hauke Heibel <hauke.heibel@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Retain moved addresses, empty sources and values. The product omits the runtime malloc switch.
#include <utility>
#include "support/support.hpp"

using namespace Eigen;

#line 20 "upstream/test/rvalue_types.cpp"
using internal::UIntPtr;
#line 23 "upstream/test/rvalue_types.cpp"
template <typename MatrixType>
void rvalue_copyassign(const MatrixType& m)
{

  typedef typename internal::traits<MatrixType>::Scalar Scalar;

  // create a temporary which we are about to destroy by moving
  MatrixType tmp = m;
  UIntPtr src_address = reinterpret_cast<UIntPtr>(tmp.data());

#line 35 "upstream/test/rvalue_types.cpp"
  MatrixType n = std::move(tmp);
  UIntPtr dst_address = reinterpret_cast<UIntPtr>(n.data());
  if (MatrixType::RowsAtCompileTime==Dynamic|| MatrixType::ColsAtCompileTime==Dynamic)
  {
    // verify that we actually moved the guts
    VERIFY_IS_EQUAL(src_address, dst_address);
    VERIFY_IS_EQUAL(tmp.size(), 0);
    VERIFY_IS_EQUAL(reinterpret_cast<UIntPtr>(tmp.data()), UIntPtr(0));
  }

  // verify that the content did not change
  Scalar abs_diff = (m-n).array().abs().sum();
  VERIFY_IS_EQUAL(abs_diff, Scalar(0));
#line 49 "upstream/test/rvalue_types.cpp"
}

#line 1 "test_rvalue_types_modi.cpp (fixed_row_array_move)"
// [VERIFICATION] Exercise move assignment with different dynamic column counts.
static void fixed_row_array_move() {
    using T = Array<float,2,Dynamic>;
    T source(2,3), target(2,1);
    for (Index i=0; i<source.size(); ++i) source(i) = float(i+eigen_test::repeat);
    const T saved(source);
    target = std::move(source);
#line 101 "upstream/test/rvalue_types.cpp"
    VERIFY(target.rows()==2 && target.cols()==3);
#line 111 "upstream/test/rvalue_types.cpp"
    VERIFY_IS_APPROX(target,saved);
    source.resize(2,2);
    source.setConstant(-1.f);
#line 112 "upstream/test/rvalue_types.cpp"
    VERIFY(source(1,1)==-1.f && target(0,0)==saved(0,0));
}

#line 1 "test_rvalue_types_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("matrix", [&] { rvalue_copyassign( MatrixXf::Random(50,50).eval() ); });
        eigen_test::run("array", [&] { rvalue_copyassign( ArrayXXf::Random(50,50).eval() ); });
        eigen_test::run("matrix_row", [&] { rvalue_copyassign( Matrix<float,1,Dynamic>::Random(50).eval() ); });
        eigen_test::run("array_row", [&] { rvalue_copyassign( Array<float,1,Dynamic>::Random(50).eval() ); });
        eigen_test::run("matrix_col", [&] { rvalue_copyassign( Matrix<float,Dynamic,1>::Random(50).eval() ); });
        eigen_test::run("array_col", [&] { rvalue_copyassign( Array<float,Dynamic,1>::Random(50).eval() ); });
        eigen_test::run("array2", [&] { rvalue_copyassign( Array<float,2,1>::Random().eval() ); });
        eigen_test::run("array3", [&] { rvalue_copyassign( Array<float,3,1>::Random().eval() ); });
        eigen_test::run("array4", [&] { rvalue_copyassign( Array<float,4,1>::Random().eval() ); });
        eigen_test::run("array22", [&] { rvalue_copyassign( Array<float,2,2>::Random().eval() ); });
        eigen_test::run("array33", [&] { rvalue_copyassign( Array<float,3,3>::Random().eval() ); });
        eigen_test::run("array44", [&] { rvalue_copyassign( Array<float,4,4>::Random().eval() ); });
        eigen_test::run("fixed_row_array_move", [] { fixed_row_array_move(); });
    });
}
