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

void run_inverse_fixed_cases() {
    eigen_test::run("inverse_double_4x4", [] { inverse(Matrix4d()); });
    eigen_test::run("inverse_double_4x4_dontalign", [] { inverse(Matrix<double,4,4,DontAlign>()); });
    eigen_test::run("inverse_complex_double_4x4", [] { inverse(Matrix4cd()); });
}
