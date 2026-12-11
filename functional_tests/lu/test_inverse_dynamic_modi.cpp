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

#include "support/upstream_helpers.hpp"
#include "test_inverse_modi.hpp"

void run_inverse_dynamic_cases() {
    eigen_test::run("inverse_float_dynamic", [] { int s = internal::random<int>(50,320); inverse(MatrixXf(s, s)); });
    eigen_test::run("inverse_complex_double_dynamic", [] { int s = internal::random<int>(25,100); inverse(MatrixXcd(s, s)); });
    eigen_test::run("inverse_float_dynamic_empty", [] { inverse(MatrixXf(0, 0)); });
    eigen_test::run("inverse_float_dynamic_1x1", [] { inverse(MatrixXf(1, 1)); });
    eigen_test::run("inverse_zero_rhs", [] { inverse_zerosized<float>(); });
}
