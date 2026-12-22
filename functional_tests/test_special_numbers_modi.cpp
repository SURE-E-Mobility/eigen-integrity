// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2013 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep the selected upstream checks and their original line numbers.
#include "support/support.hpp"

using namespace Eigen;

#line 12 "upstream/test/special_numbers.cpp"
template<typename Scalar> void special_numbers()
{
  typedef Matrix<Scalar, Dynamic,Dynamic> MatType;
  int rows = internal::random<int>(1,300);
  int cols = internal::random<int>(1,300);

  Scalar nan = std::numeric_limits<Scalar>::quiet_NaN();
  Scalar inf = std::numeric_limits<Scalar>::infinity();
  Scalar s1 = internal::random<Scalar>();

  MatType m1    = MatType::Random(rows,cols),
          mnan  = MatType::Random(rows,cols),
          minf  = MatType::Random(rows,cols),
          mboth = MatType::Random(rows,cols);

  int n = internal::random<int>(1,10);
  for(int k=0; k<n; ++k)
  {
    mnan(internal::random<int>(0,rows-1), internal::random<int>(0,cols-1)) = nan;
    minf(internal::random<int>(0,rows-1), internal::random<int>(0,cols-1)) = inf;
  }
  mboth = mnan + minf;

  VERIFY(!m1.hasNaN());
  VERIFY(m1.allFinite());

  VERIFY(mnan.hasNaN());
  VERIFY((s1*mnan).hasNaN());
  VERIFY(!minf.hasNaN());
  VERIFY(!(2*minf).hasNaN());
  VERIFY(mboth.hasNaN());
  VERIFY(mboth.array().hasNaN());

  VERIFY(!mnan.allFinite());
  VERIFY(!minf.allFinite());
  VERIFY(!(minf-mboth).allFinite());
  VERIFY(!mboth.allFinite());
  VERIFY(!mboth.array().allFinite());
}

#line 1 "test_special_numbers_modi.cpp (complex_special_values)"
// [VERIFICATION] Place infinity and NaN in separate components of a scalar.
static void complex_special_values() {
    using C = std::complex<double>;
    const double x = double(eigen_test::repeat);
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
#line 36 "upstream/test/special_numbers.cpp"
    VERIFY((numext::isfinite)(C(x,-x)) && !(numext::isinf)(C(x,-x)));
#line 40 "upstream/test/special_numbers.cpp"
    VERIFY((numext::isinf)(C(inf,x)) && (numext::isinf)(C(x,-inf)));
#line 45 "upstream/test/special_numbers.cpp"
    VERIFY(!(numext::isfinite)(C(nan,x)) && !(numext::isinf)(C(x,nan)));
#line 46 "upstream/test/special_numbers.cpp"
    VERIFY(!(numext::isfinite)(C(x,inf)) && !(numext::isfinite)(C(-inf,x)));
}

#line 1 "test_special_numbers_modi.cpp (driver)"
// [VERIFICATION] Record each selected upstream call separately.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_dynamic", [] { special_numbers<float>(); });
        eigen_test::run("double_dynamic", [] { special_numbers<double>(); });
        eigen_test::run("complex_special_values", [] { complex_special_values(); });
    });
}
