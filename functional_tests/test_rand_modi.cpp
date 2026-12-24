// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2015 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Use the original -5..5 range for four integer types. No histogram or high-volume stress cases.
#include "support/support.hpp"

using namespace Eigen;

#line 14 "upstream/test/rand.cpp"
template<typename Scalar> Scalar check_in_range(Scalar x, Scalar y)
{
  Scalar r = internal::random<Scalar>(x,y);
  VERIFY(r>=x);
  if(y>=x)
  {
    VERIFY(r<=y);
  }
  return r;
}

template<typename Scalar> void check_all_in_range(Scalar x, Scalar y)
{
  Array<int,1,Dynamic> mask(y-x+1);
  mask.fill(0);
  long n = (y-x+1)*32;
  for(long k=0; k<n; ++k)
  {
    mask( check_in_range(x,y)-x )++;
  }
  // [VERIFICATION] Keep failure diagnostics out of the observation CSV.
#line 34 "upstream/test/rand.cpp"
  for(Index i=0; i<mask.size(); ++i)
    if(mask(i)==0)
      std::cerr << "WARNING: value " << x+i << " not reached." << std::endl;
  VERIFY( (mask>0).all() );
}

#line 1 "test_rand_modi.cpp (bounded_random_types)"
// [VERIFICATION] Keep the upstream bounds check without assuming an integer histogram for other types.
static void bounded_random_types() {
    bool unit = true, bounded = true, complex_bounds = true;
    using Complex = std::complex<double>;
    for (int j=0; j<32; ++j) {
        const float x = float(internal::random<half>());
        const float y = float(internal::random<half>(half(-3.f),half(2.f)));
        const Complex z = internal::random<Complex>(Complex(-2.,4.),Complex(-1.,7.));
        unit &= -1.f <= x && x <= 1.f;
        bounded &= -3.f <= y && y <= 2.f;
        complex_bounds &= -2. <= z.real() && z.real() <= -1. && 4. <= z.imag() && z.imag() <= 7.;
    }
#line 16 "upstream/test/rand.cpp"
    VERIFY(unit);
#line 17 "upstream/test/rand.cpp"
    VERIFY(bounded && float(internal::random<half>(half(2.f),half(2.f))) == 2.f);
#line 18 "upstream/test/rand.cpp"
    VERIFY(complex_bounds && internal::random<Complex>(Complex(2.,3.),Complex(2.,3.)) == Complex(2.,3.));
#line 20 "upstream/test/rand.cpp"
    VERIFY(!internal::random<bool>(false,false) && internal::random<bool>(true,true));
}

#line 1 "test_rand_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("signed_char", [&] { check_all_in_range<signed char>(-5,5); });
        eigen_test::run("short_int", [&] { check_all_in_range<short>(-5,5); });
        eigen_test::run("integer", [&] { check_all_in_range<int>(-5,5); });
        eigen_test::run("long_int", [&] { check_all_in_range<long>(-5,5); });
        eigen_test::run("bounded_random_types", [] { bounded_random_types(); });
    });
}
