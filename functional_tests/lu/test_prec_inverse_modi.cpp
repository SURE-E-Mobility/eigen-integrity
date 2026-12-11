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
#include <algorithm>

using namespace Eigen;

#include "test_prec_inverse_modi.hpp"

void run_prec_inverse_cases() {
    eigen_test::run("inverse_permutation_float", [] { inverse_permutation_4x4<Matrix4f>(); });
    eigen_test::run("inverse_permutation_double_rowmajor", [] { inverse_permutation_4x4<Matrix<double,4,4,RowMajor>>(); });
    eigen_test::run("inverse_permutation_complex_float", [] { inverse_permutation_4x4<Matrix4cf>(); });
}
