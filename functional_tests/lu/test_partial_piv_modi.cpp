// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Benoit Jacob <jacob.benoit.1@gmail.com>
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "lu_support.hpp"

using namespace Eigen;

#include "support/solverbase.h"
#include "support/upstream_helpers.hpp"
#include "test_partial_piv_modi.hpp"

void run_partial_piv_cases() {
    eigen_test::run("partial_piv_double_2x2", [] { lu_partial_piv<Matrix2d>(); });
    eigen_test::run("partial_piv_float_3x3", [] { lu_partial_piv<Matrix3f>(); });
    eigen_test::run("partial_piv_double_4x4", [] { lu_partial_piv<Matrix4d>(); });
    eigen_test::run("partial_piv_double_6x6", [] { lu_partial_piv<Matrix<double, 6, 6>>(); });
    eigen_test::run("partial_piv_double_dynamic", [] { lu_partial_piv<MatrixXd>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
    eigen_test::run("partial_piv_complex_double_dynamic", [] { lu_partial_piv<MatrixXcd>(internal::random<int>(1,EIGEN_TEST_MAX_SIZE)); });
    eigen_test::run("uninitialized_partial_piv_float_3x3", [] { lu_verify_assert<Matrix3f>(); });
    eigen_test::run("uninitialized_partial_piv_double_dynamic", [] { lu_verify_assert<MatrixXd>(); });
    eigen_test::run("uninitialized_partial_piv_complex_double_dynamic", [] { lu_verify_assert<MatrixXcd>(); });
}
