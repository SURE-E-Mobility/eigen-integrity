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

void run_determinant_cases();
void run_partial_piv_cases();
void run_inverse_small_cases();
void run_inverse_fixed_cases();
void run_inverse_dynamic_cases();
void run_inplace_cases();
void run_prec_inverse_cases();

int main() {
    std::srand(12345);
    std::cout << "matrix,repeat,upstream_line,actual,expected,result\n";
    for (eigen_test::repeat = 1; eigen_test::repeat <= 10; ++eigen_test::repeat) {
        run_determinant_cases();
        run_partial_piv_cases();
        run_inverse_small_cases();
        run_inverse_fixed_cases();
        run_inverse_dynamic_cases();
        run_inplace_cases();
        run_prec_inverse_cases();
    }
    return eigen_test::failures == 0 ? 0 : 1;
}
