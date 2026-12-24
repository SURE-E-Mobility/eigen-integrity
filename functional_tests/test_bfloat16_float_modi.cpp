// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Original scalar arithmetic, comparison and basic math on the GCC target.
#include "support/support.hpp"
#include <sstream>

using Eigen::bfloat16;

#line 210 "upstream/test/bfloat16_float.cpp"
void test_arithmetic()
{
  VERIFY_IS_EQUAL(static_cast<float>(bfloat16(2) + bfloat16(2)), 4);
  VERIFY_IS_EQUAL(static_cast<float>(bfloat16(2) + bfloat16(-2)), 0);
  VERIFY_IS_APPROX(static_cast<float>(bfloat16(0.33333f) + bfloat16(0.66667f)), 1.0f);
  VERIFY_IS_EQUAL(static_cast<float>(bfloat16(2.0f) * bfloat16(-5.5f)), -11.0f);
  VERIFY_IS_APPROX(static_cast<float>(bfloat16(1.0f) / bfloat16(3.0f)), 0.3339f);
  VERIFY_IS_EQUAL(static_cast<float>(-bfloat16(4096.0f)), -4096.0f);
  VERIFY_IS_EQUAL(static_cast<float>(-bfloat16(-4096.0f)), 4096.0f);
}

#line 221 "upstream/test/bfloat16_float.cpp"
void test_comparison()
{
  VERIFY(bfloat16(1.0f) > bfloat16(0.5f));
  VERIFY(bfloat16(0.5f) < bfloat16(1.0f));
  VERIFY(!(bfloat16(1.0f) < bfloat16(0.5f)));
  VERIFY(!(bfloat16(0.5f) > bfloat16(1.0f)));

  VERIFY(!(bfloat16(4.0f) > bfloat16(4.0f)));
  VERIFY(!(bfloat16(4.0f) < bfloat16(4.0f)));

  VERIFY(!(bfloat16(0.0f) < bfloat16(-0.0f)));
  VERIFY(!(bfloat16(-0.0f) < bfloat16(0.0f)));
  VERIFY(!(bfloat16(0.0f) > bfloat16(-0.0f)));
  VERIFY(!(bfloat16(-0.0f) > bfloat16(0.0f)));

  VERIFY(bfloat16(0.2f) > bfloat16(-1.0f));
  VERIFY(bfloat16(-1.0f) < bfloat16(0.2f));
  VERIFY(bfloat16(-16.0f) < bfloat16(-15.0f));

  VERIFY(bfloat16(1.0f) == bfloat16(1.0f));
  VERIFY(bfloat16(1.0f) != bfloat16(2.0f));

  // Comparisons with NaNs and infinities.
#if !EIGEN_COMP_MSVC
  // Visual Studio errors out on divisions by 0
  VERIFY(!(bfloat16(0.0 / 0.0) == bfloat16(0.0 / 0.0)));
  VERIFY(bfloat16(0.0 / 0.0) != bfloat16(0.0 / 0.0));

  VERIFY(!(bfloat16(1.0) == bfloat16(0.0 / 0.0)));
  VERIFY(!(bfloat16(1.0) < bfloat16(0.0 / 0.0)));
  VERIFY(!(bfloat16(1.0) > bfloat16(0.0 / 0.0)));
  VERIFY(bfloat16(1.0) != bfloat16(0.0 / 0.0));

  VERIFY(bfloat16(1.0) < bfloat16(1.0 / 0.0));
  VERIFY(bfloat16(1.0) > bfloat16(-1.0 / 0.0));
#endif
}

namespace numext = Eigen::numext;

#line 259 "upstream/test/bfloat16_float.cpp"
void test_basic_functions()
{
  VERIFY_IS_EQUAL(static_cast<float>(numext::abs(bfloat16(3.5f))), 3.5f);
  VERIFY_IS_EQUAL(static_cast<float>(abs(bfloat16(3.5f))), 3.5f);
  VERIFY_IS_EQUAL(static_cast<float>(numext::abs(bfloat16(-3.5f))), 3.5f);
  VERIFY_IS_EQUAL(static_cast<float>(abs(bfloat16(-3.5f))), 3.5f);

  VERIFY_IS_EQUAL(static_cast<float>(numext::floor(bfloat16(3.5f))), 3.0f);
  VERIFY_IS_EQUAL(static_cast<float>(floor(bfloat16(3.5f))), 3.0f);
  VERIFY_IS_EQUAL(static_cast<float>(numext::floor(bfloat16(-3.5f))), -4.0f);
  VERIFY_IS_EQUAL(static_cast<float>(floor(bfloat16(-3.5f))), -4.0f);

  VERIFY_IS_EQUAL(static_cast<float>(numext::ceil(bfloat16(3.5f))), 4.0f);
  VERIFY_IS_EQUAL(static_cast<float>(ceil(bfloat16(3.5f))), 4.0f);
  VERIFY_IS_EQUAL(static_cast<float>(numext::ceil(bfloat16(-3.5f))), -3.0f);
  VERIFY_IS_EQUAL(static_cast<float>(ceil(bfloat16(-3.5f))), -3.0f);

  VERIFY_IS_APPROX(static_cast<float>(numext::sqrt(bfloat16(0.0f))), 0.0f);
  VERIFY_IS_APPROX(static_cast<float>(sqrt(bfloat16(0.0f))), 0.0f);
  VERIFY_IS_APPROX(static_cast<float>(numext::sqrt(bfloat16(4.0f))), 2.0f);
  VERIFY_IS_APPROX(static_cast<float>(sqrt(bfloat16(4.0f))), 2.0f);

  VERIFY_IS_APPROX(static_cast<float>(numext::pow(bfloat16(0.0f), bfloat16(1.0f))), 0.0f);
  VERIFY_IS_APPROX(static_cast<float>(pow(bfloat16(0.0f), bfloat16(1.0f))), 0.0f);
  VERIFY_IS_APPROX(static_cast<float>(numext::pow(bfloat16(2.0f), bfloat16(2.0f))), 4.0f);
  VERIFY_IS_APPROX(static_cast<float>(pow(bfloat16(2.0f), bfloat16(2.0f))), 4.0f);

  VERIFY_IS_EQUAL(static_cast<float>(numext::exp(bfloat16(0.0f))), 1.0f);
  VERIFY_IS_EQUAL(static_cast<float>(exp(bfloat16(0.0f))), 1.0f);
  VERIFY_IS_APPROX(static_cast<float>(numext::exp(bfloat16(EIGEN_PI))), 20.f + static_cast<float>(EIGEN_PI));
  VERIFY_IS_APPROX(static_cast<float>(exp(bfloat16(EIGEN_PI))), 20.f + static_cast<float>(EIGEN_PI));

  VERIFY_IS_EQUAL(static_cast<float>(numext::expm1(bfloat16(0.0f))), 0.0f);
  VERIFY_IS_EQUAL(static_cast<float>(expm1(bfloat16(0.0f))), 0.0f);
  VERIFY_IS_APPROX(static_cast<float>(numext::expm1(bfloat16(2.0f))), 6.375f);
  VERIFY_IS_APPROX(static_cast<float>(expm1(bfloat16(2.0f))), 6.375f);

  VERIFY_IS_EQUAL(static_cast<float>(numext::log(bfloat16(1.0f))), 0.0f);
  VERIFY_IS_EQUAL(static_cast<float>(log(bfloat16(1.0f))), 0.0f);
  VERIFY_IS_APPROX(static_cast<float>(numext::log(bfloat16(10.0f))), 2.296875f);
  VERIFY_IS_APPROX(static_cast<float>(log(bfloat16(10.0f))), 2.296875f);

  VERIFY_IS_EQUAL(static_cast<float>(numext::log1p(bfloat16(0.0f))), 0.0f);
  VERIFY_IS_EQUAL(static_cast<float>(log1p(bfloat16(0.0f))), 0.0f);
  VERIFY_IS_APPROX(static_cast<float>(numext::log1p(bfloat16(10.0f))), 2.390625f);
  VERIFY_IS_APPROX(static_cast<float>(log1p(bfloat16(10.0f))), 2.390625f);
}

// [VERIFICATION] Keep the original conversion and numeric limit checks, without diagnostic output.
using Eigen::NumTraits;
// Compare the original operands. Widen only when writing the report.
namespace eigen_test {
template<class B>
inline void equal(const Eigen::bfloat16& a, const B& b, int line) {
    record(line, a == b, [&] { write_scalar(static_cast<float>(a)); },
           [&] { write_scalar(static_cast<float>(b)); });
}
}

#line 48 "upstream/test/bfloat16_float.cpp"
void test_conversion()
{
  using Eigen::bfloat16_impl::__bfloat16_raw;
  // [VERIFICATION] Check the original round trips through uint16_t.
#line 52 "upstream/test/bfloat16_float.cpp"
  // Round-trip casts
  VERIFY_IS_EQUAL(
    numext::bit_cast<bfloat16>(numext::bit_cast<numext::uint16_t>(bfloat16(1.0f))),
    bfloat16(1.0f));
  VERIFY_IS_EQUAL(
    numext::bit_cast<bfloat16>(numext::bit_cast<numext::uint16_t>(bfloat16(0.5f))),
    bfloat16(0.5f));
  VERIFY_IS_EQUAL(
    numext::bit_cast<bfloat16>(numext::bit_cast<numext::uint16_t>(bfloat16(-0.33333f))),
    bfloat16(-0.33333f));
   VERIFY_IS_EQUAL(
    numext::bit_cast<bfloat16>(numext::bit_cast<numext::uint16_t>(bfloat16(0.0f))),
    bfloat16(0.0f));
#line 93 "upstream/test/bfloat16_float.cpp"
  VERIFY_IS_EQUAL(static_cast<bool>(bfloat16(3)), true);
  VERIFY_IS_EQUAL(static_cast<bool>(bfloat16(0.33333f)), true);
  VERIFY_IS_EQUAL(bfloat16(-0.0), false);
  VERIFY_IS_EQUAL(static_cast<bool>(bfloat16(0.0)), false);

  // Explicit conversion to float.
  VERIFY_IS_EQUAL(static_cast<float>(bfloat16(__bfloat16_raw(0x0000))), 0.0f);
  VERIFY_IS_EQUAL(static_cast<float>(bfloat16(__bfloat16_raw(0x3f80))), 1.0f);
#line 107 "upstream/test/bfloat16_float.cpp"
  VERIFY_IS_EQUAL(bfloat16(0.0f), bfloat16(0.0f));
  VERIFY_IS_EQUAL(bfloat16(-0.0f), bfloat16(0.0f));
  VERIFY_IS_EQUAL(bfloat16(-0.0f), bfloat16(-0.0f));
#line 114 "upstream/test/bfloat16_float.cpp"
  VERIFY_IS_EQUAL(static_cast<float>(bfloat16()), 0.0f);
  // [VERIFICATION] Preserve the upstream <= comparisons with this runner's logger.
  using Eigen::Array;
#define VERIFY_LE(a, b) VERIFY((a) <= (b))
#line 122 "upstream/test/bfloat16_float.cpp"
  // Conversion
  Array<float,1,100> a;
  for (int i = 0; i < 100; i++) a(i) = i + 1.25;
  Array<bfloat16,1,100> b = a.cast<bfloat16>();
  Array<float,1,100> c = b.cast<float>();
  for (int i = 0; i < 100; ++i) {
    VERIFY_LE(numext::abs(c(i) - a(i)), a(i) / 128);
  }

  // Epsilon
  VERIFY_LE(1.0f, static_cast<float>((std::numeric_limits<bfloat16>::epsilon)() + bfloat16(1.0f)));
  VERIFY_IS_EQUAL(1.0f, static_cast<float>((std::numeric_limits<bfloat16>::epsilon)() / bfloat16(2.0f) + bfloat16(1.0f)));
#undef VERIFY_LE
#line 136 "upstream/test/bfloat16_float.cpp"
  VERIFY_IS_EQUAL(static_cast<float>(-bfloat16(3.0f)), -3.0f);
  VERIFY_IS_EQUAL(static_cast<float>(-bfloat16(-4.5f)), 4.5f);


#if !EIGEN_COMP_MSVC
  // Visual Studio errors out on divisions by 0
  VERIFY((numext::isnan)(static_cast<float>(bfloat16(0.0 / 0.0))));
  VERIFY((numext::isinf)(static_cast<float>(bfloat16(1.0 / 0.0))));
  VERIFY((numext::isinf)(static_cast<float>(bfloat16(-1.0 / 0.0))));

  // Visual Studio errors out on divisions by 0
  VERIFY((numext::isnan)(bfloat16(0.0 / 0.0)));
  VERIFY((numext::isinf)(bfloat16(1.0 / 0.0)));
  VERIFY((numext::isinf)(bfloat16(-1.0 / 0.0)));
#endif

  // NaNs and infinities.
  VERIFY(!(numext::isinf)(static_cast<float>(bfloat16(3.38e38f))));  // Largest finite number.
  VERIFY(!(numext::isnan)(static_cast<float>(bfloat16(0.0f))));
  VERIFY((numext::isinf)(static_cast<float>(bfloat16(__bfloat16_raw(0xff80)))));
  VERIFY((numext::isnan)(static_cast<float>(bfloat16(__bfloat16_raw(0xffc0)))));
  VERIFY((numext::isinf)(static_cast<float>(bfloat16(__bfloat16_raw(0x7f80)))));
  VERIFY((numext::isnan)(static_cast<float>(bfloat16(__bfloat16_raw(0x7fc0)))));

  // Exactly same checks as above, just directly on the bfloat16 representation.
  VERIFY(!(numext::isinf)(bfloat16(__bfloat16_raw(0x7bff))));
  VERIFY(!(numext::isnan)(bfloat16(__bfloat16_raw(0x0000))));
  VERIFY((numext::isinf)(bfloat16(__bfloat16_raw(0xff80))));
  VERIFY((numext::isnan)(bfloat16(__bfloat16_raw(0xffc0))));
  VERIFY((numext::isinf)(bfloat16(__bfloat16_raw(0x7f80))));
  VERIFY((numext::isnan)(bfloat16(__bfloat16_raw(0x7fc0))));
#line 170 "upstream/test/bfloat16_float.cpp"
}

void test_numtraits()
{
#line 183 "upstream/test/bfloat16_float.cpp"
  VERIFY(NumTraits<bfloat16>::IsSigned);

  VERIFY_IS_EQUAL(
    numext::bit_cast<numext::uint16_t>(std::numeric_limits<bfloat16>::infinity()),
    numext::bit_cast<numext::uint16_t>(bfloat16(std::numeric_limits<float>::infinity())) );
  // There is no guarantee that casting a 32-bit NaN to bfloat16 has a precise
  // bit pattern.  We test that it is in fact a NaN, then test the signaling
  // bit (msb of significand is 1 for quiet, 0 for signaling).
  const numext::uint16_t BFLOAT16_QUIET_BIT = 0x0040;
  VERIFY(
    (numext::isnan)(std::numeric_limits<bfloat16>::quiet_NaN())
    && (numext::isnan)(bfloat16(std::numeric_limits<float>::quiet_NaN()))
    && ((numext::bit_cast<numext::uint16_t>(std::numeric_limits<bfloat16>::quiet_NaN()) & BFLOAT16_QUIET_BIT) > 0)
    && ((numext::bit_cast<numext::uint16_t>(bfloat16(std::numeric_limits<float>::quiet_NaN())) & BFLOAT16_QUIET_BIT) > 0) );
  // After a cast to bfloat16, a signaling NaN may become non-signaling. Thus,
  // we check that both are NaN, and that only the `numeric_limits` version is
  // signaling.
  VERIFY(
    (numext::isnan)(std::numeric_limits<bfloat16>::signaling_NaN())
    && (numext::isnan)(bfloat16(std::numeric_limits<float>::signaling_NaN()))
    && ((numext::bit_cast<numext::uint16_t>(std::numeric_limits<bfloat16>::signaling_NaN()) & BFLOAT16_QUIET_BIT) == 0) );

  VERIFY( (std::numeric_limits<bfloat16>::min)() > bfloat16(0.f) );
  VERIFY( (std::numeric_limits<bfloat16>::denorm_min)() > bfloat16(0.f) );
  VERIFY_IS_EQUAL( (std::numeric_limits<bfloat16>::denorm_min)()/bfloat16(2), bfloat16(0.f) );
}

// [VERIFICATION] Match test/main.h scalar comparison and precision.
// Widen only for printing the two values in the report.
namespace eigen_test {
inline void verify(const Eigen::bfloat16& a, const Eigen::bfloat16& b, int line) {
    const bool passed = Eigen::internal::isApprox(a, b, Eigen::NumTraits<Eigen::bfloat16>::dummy_precision());
    record(line, passed, [&] { write_scalar(float(a)); }, [&] { write_scalar(float(b)); });
}
}  // namespace eigen_test

#line 307 "upstream/test/bfloat16_float.cpp"
void test_trigonometric_functions()
{
  VERIFY_IS_APPROX(numext::cos(bfloat16(0.0f)), bfloat16(cosf(0.0f)));
  VERIFY_IS_APPROX(cos(bfloat16(0.0f)), bfloat16(cosf(0.0f)));
  VERIFY_IS_APPROX(numext::cos(bfloat16(EIGEN_PI)), bfloat16(cosf(EIGEN_PI)));
  // VERIFY_IS_APPROX(numext::cos(bfloat16(EIGEN_PI/2)), bfloat16(cosf(EIGEN_PI/2)));
  // VERIFY_IS_APPROX(numext::cos(bfloat16(3*EIGEN_PI/2)), bfloat16(cosf(3*EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::cos(bfloat16(3.5f)), bfloat16(cosf(3.5f)));

  VERIFY_IS_APPROX(numext::sin(bfloat16(0.0f)), bfloat16(sinf(0.0f)));
  VERIFY_IS_APPROX(sin(bfloat16(0.0f)), bfloat16(sinf(0.0f)));
  // VERIFY_IS_APPROX(numext::sin(bfloat16(EIGEN_PI)), bfloat16(sinf(EIGEN_PI)));
  VERIFY_IS_APPROX(numext::sin(bfloat16(EIGEN_PI/2)), bfloat16(sinf(EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::sin(bfloat16(3*EIGEN_PI/2)), bfloat16(sinf(3*EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::sin(bfloat16(3.5f)), bfloat16(sinf(3.5f)));

  VERIFY_IS_APPROX(numext::tan(bfloat16(0.0f)), bfloat16(tanf(0.0f)));
  VERIFY_IS_APPROX(tan(bfloat16(0.0f)), bfloat16(tanf(0.0f)));
  // VERIFY_IS_APPROX(numext::tan(bfloat16(EIGEN_PI)), bfloat16(tanf(EIGEN_PI)));
  // VERIFY_IS_APPROX(numext::tan(bfloat16(EIGEN_PI/2)), bfloat16(tanf(EIGEN_PI/2)));
  // VERIFY_IS_APPROX(numext::tan(bfloat16(3*EIGEN_PI/2)), bfloat16(tanf(3*EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::tan(bfloat16(3.5f)), bfloat16(tanf(3.5f)));
}

// [VERIFICATION] The original test prints NumTraits values. Capture its
// stream locally so observations.csv stays valid. Check the bit patterns
// against numeric_limits, including the quiet NaN which cannot compare equal.
static void check_trait_bits() {
    using T = bfloat16;
    using Limits = std::numeric_limits<T>;
    using Traits = Eigen::NumTraits<T>;
    const auto bits = [](T value) { return Eigen::numext::bit_cast<Eigen::numext::uint16_t>(value); };
    std::ostringstream actual, reference;
    actual << Traits::highest();
    reference << static_cast<float>((Limits::max)());
#line 174 "upstream/test/bfloat16_float.cpp"
    VERIFY(bits(Traits::epsilon()) == bits((Limits::epsilon)()));
#line 175 "upstream/test/bfloat16_float.cpp"
    VERIFY(bits(Traits::highest()) == bits((Limits::max)()) && actual.str() == reference.str());
#line 176 "upstream/test/bfloat16_float.cpp"
    VERIFY(bits(Traits::lowest()) == bits((Limits::lowest)()));
#line 179 "upstream/test/bfloat16_float.cpp"
    VERIFY(bits(Traits::infinity()) == bits((Limits::infinity)()));
#line 180 "upstream/test/bfloat16_float.cpp"
    VERIFY(bits(Traits::quiet_NaN()) == bits((Limits::quiet_NaN)()));
}

// [VERIFICATION] Keep the original expected bit constants. Log
// unsigned integers through the shared observation writer.
#define VERIFY_BFLOAT16_BITS_EQUAL(value, expected) \
    VERIFY_IS_EQUAL(numext::bit_cast<numext::uint16_t>(value), static_cast<numext::uint16_t>(expected))
static void conversion_bits() {
    using Eigen::bfloat16_impl::__bfloat16_raw;
#line 67 "upstream/test/bfloat16_float.cpp"
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(1.0f), 0x3f80);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(0.5f), 0x3f00);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(0.33333f), 0x3eab);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(3.38e38f), 0x7f7e);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(3.40e38f), 0x7f80);  // Becomes infinity.

  // Verify round-to-nearest-even behavior.
  float val1 = static_cast<float>(bfloat16(__bfloat16_raw(0x3c00)));
  float val2 = static_cast<float>(bfloat16(__bfloat16_raw(0x3c01)));
  float val3 = static_cast<float>(bfloat16(__bfloat16_raw(0x3c02)));
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(0.5f * (val1 + val2)), 0x3c00);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(0.5f * (val2 + val3)), 0x3c02);

  // Conversion from int.
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(-1), 0xbf80);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(0), 0x0000);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(1), 0x3f80);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(2), 0x4000);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(3), 0x4040);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(12), 0x4140);

  // Conversion from bool.
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(false), 0x0000);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(true), 0x3f80);
#line 110 "upstream/test/bfloat16_float.cpp"
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(0.0f), 0x0000);
  VERIFY_BFLOAT16_BITS_EQUAL(bfloat16(-0.0f), 0x8000);
}
#undef VERIFY_BFLOAT16_BITS_EQUAL

#line 1 "test_bfloat16_float_modi.cpp (complex_and_finite_bfloat)"
// [VERIFICATION] Apply the conversion and classification checks to the
// complex constructor and the bfloat16 specialization of numext::isfinite.
static void complex_and_finite_bfloat() {
    const bfloat16 value(std::complex<float>(0.5f, -4.f));
#line 68 "upstream/test/bfloat16_float.cpp"
    VERIFY(numext::bit_cast<numext::uint16_t>(value) == 0x3f00);
#line 153 "upstream/test/bfloat16_float.cpp"
    VERIFY((numext::isfinite)(value));
#line 165 "upstream/test/bfloat16_float.cpp"
    VERIFY(!(numext::isfinite)(std::numeric_limits<bfloat16>::infinity()));
#line 166 "upstream/test/bfloat16_float.cpp"
    VERIFY(!(numext::isfinite)(std::numeric_limits<bfloat16>::quiet_NaN()));
}

#line 1 "test_bfloat16_float_modi.cpp (bfloat_remainder)"
// [VERIFICATION] Extend the half_float remainder check to the retained
// bfloat16 implementation using exactly representable fractional inputs.
static void bfloat_remainder() {
#line 273 "upstream/test/half_float.cpp"
    VERIFY(float(Eigen::bfloat16_impl::fmod(bfloat16(5.5f), bfloat16(2.f))) == 1.5f);
#line 275 "upstream/test/half_float.cpp"
    VERIFY(float(Eigen::bfloat16_impl::fmod(bfloat16(-5.5f), bfloat16(-2.f))) == -1.5f);
}

#line 1 "test_bfloat16_float_modi.cpp (mixed_bfloat_arithmetic)"
// [VERIFICATION] Extend the original arithmetic checks with both integer operand orders and compound results.
static void mixed_bfloat_arithmetic() {
    const int i = eigen_test::repeat;
    const bfloat16 two(2);
#line 212 "upstream/test/bfloat16_float.cpp"
    VERIFY_IS_EQUAL(float(two + i), 2.f + i);
#line 213 "upstream/test/bfloat16_float.cpp"
    VERIFY_IS_EQUAL(float(-i + two), 2.f - i);
    bfloat16 value(i);
    bfloat16& product = (value *= two);
#line 215 "upstream/test/bfloat16_float.cpp"
    VERIFY(&product == &value && float(value) == 2.f*i);
    bfloat16& difference = (value -= two);
#line 214 "upstream/test/bfloat16_float.cpp"
    VERIFY(&difference == &value && float(value) == 2.f*i-2.f);
    bfloat16& quotient = (value /= two);
#line 216 "upstream/test/bfloat16_float.cpp"
    VERIFY(&quotient == &value && float(value) == i-1.f);
#line 217 "upstream/test/bfloat16_float.cpp"
    VERIFY_IS_EQUAL(float(value / Eigen::Index(2)), (i-1.f)*0.5f);
}

#line 1 "test_bfloat16_float_modi.cpp (bfloat_increment)"
// [VERIFICATION] Apply the half increment checks to bfloat16, observing both returned and stored values.
static void bfloat_increment() {
    const float x = float(eigen_test::repeat);
    bfloat16 v(x);
    const bfloat16 a = ++v;
#line 175 "upstream/test/half_float.cpp"
    VERIFY(float(a)==x+1 && float(v)==x+1);
    const bfloat16 b = v++;
#line 181 "upstream/test/half_float.cpp"
    VERIFY(float(b)==x+1 && float(v)==x+2);
    const bfloat16 c = --v;
#line 178 "upstream/test/half_float.cpp"
    VERIFY(float(c)==x+1 && float(v)==x+1);
    const bfloat16 d = v--;
#line 184 "upstream/test/half_float.cpp"
    VERIFY(float(d)==x+1 && float(v)==x);
}

#line 1 "test_bfloat16_float_modi.cpp (bfloat_minmax)"
// [VERIFICATION] Extend scalar comparisons to a single NaN in either operand.
static void bfloat_minmax() {
    const bfloat16 lo(-static_cast<int>(eigen_test::repeat)), hi(3), nan = std::numeric_limits<bfloat16>::quiet_NaN();
    using Eigen::bfloat16_impl::fmin;
    using Eigen::bfloat16_impl::fmax;
#line 223 "upstream/test/bfloat16_float.cpp"
    VERIFY(fmin(lo,hi)==lo && fmin(hi,lo)==lo);
#line 224 "upstream/test/bfloat16_float.cpp"
    VERIFY(fmax(lo,hi)==hi && fmax(hi,lo)==hi);
#line 205 "upstream/test/bfloat16_float.cpp"
    VERIFY(fmin(lo,nan)==lo && fmin(nan,hi)==hi);
#line 206 "upstream/test/bfloat16_float.cpp"
    VERIFY(fmax(hi,nan)==hi && fmax(nan,lo)==lo);
}

#line 1 "test_bfloat16_float_modi.cpp (bfloat_cut_and_cast)"
// [VERIFICATION] Discard more than half an ulp and check truncation separately from rounding.
static void bfloat_cut_and_cast() {
    const float x = 1.f + 3.f/512.f;
    const auto cut = Eigen::bfloat16_impl::truncate_to_bfloat16(x);
#line 54 "upstream/test/bfloat16_float.cpp"
    VERIFY(cut.value == 0x3f80 && float(bfloat16(x)) == 1.f + 1.f/128.f);
    const int i = -static_cast<int>(eigen_test::repeat);
    const bfloat16 y = Eigen::internal::scalar_cast_op<int,bfloat16>()(i);
#line 84 "upstream/test/bfloat16_float.cpp"
    VERIFY_IS_EQUAL(float(y), float(i));
}

#line 1 "test_bfloat16_float_modi.cpp (driver)"
// [VERIFICATION] Use the original repeat count through the existing report runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("arithmetic", [] { test_arithmetic(); });
        eigen_test::run("comparison", [] { test_comparison(); });
        eigen_test::run("basic_functions", [] { test_basic_functions(); });
        eigen_test::run("limits", [] { test_numtraits(); });
        eigen_test::run("conversion", [] { test_conversion(); });
        eigen_test::run("trigonometry", [] { test_trigonometric_functions(); });
        eigen_test::run("trait_bits", [] { check_trait_bits(); });
        eigen_test::run("conversion_bits", [] { conversion_bits(); });
        eigen_test::run("complex_and_finite_bfloat", [] { complex_and_finite_bfloat(); });
        eigen_test::run("bfloat_remainder", [] { bfloat_remainder(); });
        eigen_test::run("mixed_bfloat_arithmetic", [] { mixed_bfloat_arithmetic(); });
        eigen_test::run("bfloat_increment", [] { bfloat_increment(); });
        eigen_test::run("bfloat_minmax", [] { bfloat_minmax(); });
        eigen_test::run("bfloat_cut_and_cast", [] { bfloat_cut_and_cast(); });
    });
}
