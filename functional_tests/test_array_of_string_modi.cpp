// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2016 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] The product omits stream formatting. Retain string arithmetic, comparison and swap.
#include <string>
#include "support/support.hpp"

using namespace Eigen;

static void string_array_cases()
#line 13 "upstream/test/array_of_string.cpp"
{
  typedef Array<std::string,1,Dynamic> ArrayXs;
  ArrayXs a1(3), a2(3), a3(3), a3ref(3);
  a1 << "one", "two", "three";
  a2 << "1", "2", "3";
  a3ref << "one (1)", "two (2)", "three (3)";
#line 22 "upstream/test/array_of_string.cpp"
  a3 = a1 + std::string(" (") + a2 + std::string(")");
  VERIFY((a3==a3ref).all());

  a3 = a1;
  a3 += std::string(" (") + a2 + std::string(")");
  VERIFY((a3==a3ref).all());

  a1.swap(a3);
  VERIFY((a1==a3ref).all());
  VERIFY((a3!=a3ref).all());
}

#line 1 "test_array_of_string_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("string_array", [&] { string_array_cases(); });
    });
}
