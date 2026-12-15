// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep all storage size and complex layout checks. The gcov anchor covers dynamic object construction only.
#include "support/support.hpp"

using namespace Eigen;

#line 12 "upstream/test/sizeof.cpp"
template<typename MatrixType> void verifySizeOf(const MatrixType&)
{
  typedef typename MatrixType::Scalar Scalar;
  if (MatrixType::RowsAtCompileTime!=Dynamic && MatrixType::ColsAtCompileTime!=Dynamic)
    VERIFY_IS_EQUAL(std::ptrdiff_t(sizeof(MatrixType)),std::ptrdiff_t(sizeof(Scalar))*std::ptrdiff_t(MatrixType::SizeAtCompileTime));
  else
    VERIFY_IS_EQUAL(sizeof(MatrixType),sizeof(Scalar*) + 2 * sizeof(Index));
}
static void complex_size()
{
#line 45 "upstream/test/sizeof.cpp"
  VERIFY(sizeof(std::complex<float>) == 2*sizeof(float));
  VERIFY(sizeof(std::complex<double>) == 2*sizeof(double));
}

#line 1 "test_sizeof_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("object_23", [&] { verifySizeOf(Matrix<float, 1, 1>()); });
        eigen_test::run("object_24", [&] { verifySizeOf(Array<float, 2, 1>()); });
        eigen_test::run("object_25", [&] { verifySizeOf(Array<float, 3, 1>()); });
        eigen_test::run("object_26", [&] { verifySizeOf(Array<float, 4, 1>()); });
        eigen_test::run("object_27", [&] { verifySizeOf(Array<float, 5, 1>()); });
        eigen_test::run("object_28", [&] { verifySizeOf(Array<float, 6, 1>()); });
        eigen_test::run("object_29", [&] { verifySizeOf(Array<float, 7, 1>()); });
        eigen_test::run("object_30", [&] { verifySizeOf(Array<float, 8, 1>()); });
        eigen_test::run("object_31", [&] { verifySizeOf(Array<float, 9, 1>()); });
        eigen_test::run("object_32", [&] { verifySizeOf(Array<float, 10, 1>()); });
        eigen_test::run("object_33", [&] { verifySizeOf(Array<float, 11, 1>()); });
        eigen_test::run("object_34", [&] { verifySizeOf(Array<float, 12, 1>()); });
        eigen_test::run("object_35", [&] { verifySizeOf(Vector2d()); });
        eigen_test::run("object_36", [&] { verifySizeOf(Vector4f()); });
        eigen_test::run("object_37", [&] { verifySizeOf(Matrix4d()); });
        eigen_test::run("object_38", [&] { verifySizeOf(Matrix<double, 4, 2>()); });
        eigen_test::run("object_39", [&] { verifySizeOf(Matrix<bool, 7, 5>()); });
        eigen_test::run("object_40", [&] { verifySizeOf(MatrixXcf(3, 3)); });
        eigen_test::run("object_41", [&] { verifySizeOf(MatrixXi(8, 12)); });
        eigen_test::run("object_42", [&] { verifySizeOf(MatrixXcd(20, 20)); });
        eigen_test::run("object_43", [&] { verifySizeOf(Matrix<float, 100, 100>()); });
        eigen_test::run("complex_layout", [&] { complex_size(); });
    });
}
