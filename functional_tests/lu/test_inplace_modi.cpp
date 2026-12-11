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

#include "test_inplace_modi.hpp"

void run_inplace_cases() {
    eigen_test::run("inplace_double_dynamic", [] { inplace<PartialPivLU<Ref<MatrixXd> >, MatrixXd>(true,false); });
    eigen_test::run("inplace_double_4x4", [] { inplace<PartialPivLU<Ref<Matrix4d> >, Matrix4d>(true,false); });
}
