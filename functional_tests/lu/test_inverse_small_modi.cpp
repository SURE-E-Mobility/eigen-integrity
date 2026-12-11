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

void run_inverse_small_cases() {
    eigen_test::run("inverse_double_1x1", [] { inverse(Matrix<double,1,1>()); });
    eigen_test::run("inverse_double_2x2", [] { inverse(Matrix2d()); });
    eigen_test::run("inverse_float_3x3", [] { inverse(Matrix3f()); });
    eigen_test::run("inverse_float_4x4", [] { inverse(Matrix4f()); });
    eigen_test::run("inverse_float_4x4_dontalign", [] { inverse(Matrix<float,4,4,DontAlign>()); });
}
