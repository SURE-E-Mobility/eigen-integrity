// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Original scalar arithmetic, comparison and basic math on the GCC target.
#define EIGEN_TEST_HALF_SCALAR
#include "support/support.hpp"
#include <new>
#include <sstream>

using Eigen::half;

#line 162 "upstream/test/half_float.cpp"
void test_arithmetic()
{
  VERIFY_IS_EQUAL(float(half(2) + half(2)), 4);
  VERIFY_IS_EQUAL(float(half(2) + half(-2)), 0);
  VERIFY_IS_APPROX(float(half(0.33333f) + half(0.66667f)), 1.0f);
  VERIFY_IS_EQUAL(float(half(2.0f) * half(-5.5f)), -11.0f);
  VERIFY_IS_APPROX(float(half(1.0f) / half(3.0f)), 0.33333f);
  VERIFY_IS_EQUAL(float(-half(4096.0f)), -4096.0f);
  VERIFY_IS_EQUAL(float(-half(-4096.0f)), 4096.0f);

  half x(3);
  half y = ++x;
  VERIFY_IS_EQUAL(x, half(4));
  VERIFY_IS_EQUAL(y, half(4));
  y = --x;
  VERIFY_IS_EQUAL(x, half(3));
  VERIFY_IS_EQUAL(y, half(3));
  y = x++;
  VERIFY_IS_EQUAL(x, half(4));
  VERIFY_IS_EQUAL(y, half(3));
  y = x--;
  VERIFY_IS_EQUAL(x, half(3));
  VERIFY_IS_EQUAL(y, half(4));
}

#line 187 "upstream/test/half_float.cpp"
void test_comparison()
{
  VERIFY(half(1.0f) > half(0.5f));
  VERIFY(half(0.5f) < half(1.0f));
  VERIFY(!(half(1.0f) < half(0.5f)));
  VERIFY(!(half(0.5f) > half(1.0f)));

  VERIFY(!(half(4.0f) > half(4.0f)));
  VERIFY(!(half(4.0f) < half(4.0f)));

  VERIFY(!(half(0.0f) < half(-0.0f)));
  VERIFY(!(half(-0.0f) < half(0.0f)));
  VERIFY(!(half(0.0f) > half(-0.0f)));
  VERIFY(!(half(-0.0f) > half(0.0f)));

  VERIFY(half(0.2f) > half(-1.0f));
  VERIFY(half(-1.0f) < half(0.2f));
  VERIFY(half(-16.0f) < half(-15.0f));

  VERIFY(half(1.0f) == half(1.0f));
  VERIFY(half(1.0f) != half(2.0f));

  // Comparisons with NaNs and infinities.
#if !EIGEN_COMP_MSVC
  // Visual Studio errors out on divisions by 0
  VERIFY(!(half(0.0 / 0.0) == half(0.0 / 0.0)));
  VERIFY(half(0.0 / 0.0) != half(0.0 / 0.0));

  VERIFY(!(half(1.0) == half(0.0 / 0.0)));
  VERIFY(!(half(1.0) < half(0.0 / 0.0)));
  VERIFY(!(half(1.0) > half(0.0 / 0.0)));
  VERIFY(half(1.0) != half(0.0 / 0.0));

  VERIFY(half(1.0) < half(1.0 / 0.0));
  VERIFY(half(1.0) > half(-1.0 / 0.0));
#endif
}

namespace numext = Eigen::numext;

#line 225 "upstream/test/half_float.cpp"
void test_basic_functions()
{
  VERIFY_IS_EQUAL(float(numext::abs(half(3.5f))), 3.5f);
  VERIFY_IS_EQUAL(float(abs(half(3.5f))), 3.5f);
  VERIFY_IS_EQUAL(float(numext::abs(half(-3.5f))), 3.5f);
  VERIFY_IS_EQUAL(float(abs(half(-3.5f))), 3.5f);

  VERIFY_IS_EQUAL(float(numext::floor(half(3.5f))), 3.0f);
  VERIFY_IS_EQUAL(float(floor(half(3.5f))), 3.0f);
  VERIFY_IS_EQUAL(float(numext::floor(half(-3.5f))), -4.0f);
  VERIFY_IS_EQUAL(float(floor(half(-3.5f))), -4.0f);

  VERIFY_IS_EQUAL(float(numext::ceil(half(3.5f))), 4.0f);
  VERIFY_IS_EQUAL(float(ceil(half(3.5f))), 4.0f);
  VERIFY_IS_EQUAL(float(numext::ceil(half(-3.5f))), -3.0f);
  VERIFY_IS_EQUAL(float(ceil(half(-3.5f))), -3.0f);

  VERIFY_IS_APPROX(float(numext::sqrt(half(0.0f))), 0.0f);
  VERIFY_IS_APPROX(float(sqrt(half(0.0f))), 0.0f);
  VERIFY_IS_APPROX(float(numext::sqrt(half(4.0f))), 2.0f);
  VERIFY_IS_APPROX(float(sqrt(half(4.0f))), 2.0f);

  VERIFY_IS_APPROX(float(numext::pow(half(0.0f), half(1.0f))), 0.0f);
  VERIFY_IS_APPROX(float(pow(half(0.0f), half(1.0f))), 0.0f);
  VERIFY_IS_APPROX(float(numext::pow(half(2.0f), half(2.0f))), 4.0f);
  VERIFY_IS_APPROX(float(pow(half(2.0f), half(2.0f))), 4.0f);

  VERIFY_IS_EQUAL(float(numext::exp(half(0.0f))), 1.0f);
  VERIFY_IS_EQUAL(float(exp(half(0.0f))), 1.0f);
  VERIFY_IS_APPROX(float(numext::exp(half(EIGEN_PI))), 20.f + float(EIGEN_PI));
  VERIFY_IS_APPROX(float(exp(half(EIGEN_PI))), 20.f + float(EIGEN_PI));

  VERIFY_IS_EQUAL(float(numext::expm1(half(0.0f))), 0.0f);
  VERIFY_IS_EQUAL(float(expm1(half(0.0f))), 0.0f);
  VERIFY_IS_APPROX(float(numext::expm1(half(2.0f))), 6.3890561f);
  VERIFY_IS_APPROX(float(expm1(half(2.0f))), 6.3890561f);

  VERIFY_IS_EQUAL(float(numext::log(half(1.0f))), 0.0f);
  VERIFY_IS_EQUAL(float(log(half(1.0f))), 0.0f);
  VERIFY_IS_APPROX(float(numext::log(half(10.0f))), 2.30273f);
  VERIFY_IS_APPROX(float(log(half(10.0f))), 2.30273f);

  VERIFY_IS_EQUAL(float(numext::log1p(half(0.0f))), 0.0f);
  VERIFY_IS_EQUAL(float(log1p(half(0.0f))), 0.0f);
  VERIFY_IS_APPROX(float(numext::log1p(half(10.0f))), 2.3978953f);
  VERIFY_IS_APPROX(float(log1p(half(10.0f))), 2.3978953f);
}

// [VERIFICATION] Keep the original conversion and numeric limit checks, without diagnostic output.
using Eigen::NumTraits;
#line 24 "upstream/test/half_float.cpp"
void test_conversion()
{
  using Eigen::half_impl::__half_raw;
  // [VERIFICATION] Check the original round trips through uint16_t.
#line 28 "upstream/test/half_float.cpp"
  // Round-trip bit-cast with uint16.
  VERIFY_IS_EQUAL(
    numext::bit_cast<half>(numext::bit_cast<numext::uint16_t>(half(1.0f))),
    half(1.0f));
  VERIFY_IS_EQUAL(
    numext::bit_cast<half>(numext::bit_cast<numext::uint16_t>(half(0.5f))),
    half(0.5f));
  VERIFY_IS_EQUAL(
    numext::bit_cast<half>(numext::bit_cast<numext::uint16_t>(half(-0.33333f))),
    half(-0.33333f));
   VERIFY_IS_EQUAL(
    numext::bit_cast<half>(numext::bit_cast<numext::uint16_t>(half(0.0f))),
    half(0.0f));
#line 83 "upstream/test/half_float.cpp"
  // NaNs and infinities.
  VERIFY(!(numext::isinf)(float(half(65504.0f))));  // Largest finite number.
  VERIFY(!(numext::isnan)(float(half(0.0f))));
  VERIFY((numext::isinf)(float(half(__half_raw(0xfc00)))));
  VERIFY((numext::isnan)(float(half(__half_raw(0xfc01)))));
  VERIFY((numext::isinf)(float(half(__half_raw(0x7c00)))));
  VERIFY((numext::isnan)(float(half(__half_raw(0x7c01)))));

#if !EIGEN_COMP_MSVC
  // Visual Studio errors out on divisions by 0
  VERIFY((numext::isnan)(float(half(0.0 / 0.0))));
  VERIFY((numext::isinf)(float(half(1.0 / 0.0))));
  VERIFY((numext::isinf)(float(half(-1.0 / 0.0))));
#endif

  // Exactly same checks as above, just directly on the half representation.
  VERIFY(!(numext::isinf)(half(__half_raw(0x7bff))));
  VERIFY(!(numext::isnan)(half(__half_raw(0x0000))));
  VERIFY((numext::isinf)(half(__half_raw(0xfc00))));
  VERIFY((numext::isnan)(half(__half_raw(0xfc01))));
  VERIFY((numext::isinf)(half(__half_raw(0x7c00))));
  VERIFY((numext::isnan)(half(__half_raw(0x7c01))));

#if !EIGEN_COMP_MSVC
  // Visual Studio errors out on divisions by 0
  VERIFY((numext::isnan)(half(0.0 / 0.0)));
  VERIFY((numext::isinf)(half(1.0 / 0.0)));
  VERIFY((numext::isinf)(half(-1.0 / 0.0)));
#endif

  // Conversion to bool
  VERIFY(!static_cast<bool>(half(0.0)));
  VERIFY(!static_cast<bool>(half(-0.0)));
  VERIFY(static_cast<bool>(half(__half_raw(0x7bff))));
  VERIFY(static_cast<bool>(half(-0.33333)));
  VERIFY(static_cast<bool>(half(1.0)));
  VERIFY(static_cast<bool>(half(-1.0)));
  VERIFY(static_cast<bool>(half(-5.96046e-08f)));
}
#line 123 "upstream/test/half_float.cpp"
void test_numtraits()
{
#line 134 "upstream/test/half_float.cpp"
  VERIFY(NumTraits<half>::IsSigned);

  VERIFY_IS_EQUAL(
    numext::bit_cast<numext::uint16_t>(std::numeric_limits<half>::infinity()),
    numext::bit_cast<numext::uint16_t>(half(std::numeric_limits<float>::infinity())) );
  // There is no guarantee that casting a 32-bit NaN to 16-bit has a precise
  // bit pattern.  We test that it is in fact a NaN, then test the signaling
  // bit (msb of significand is 1 for quiet, 0 for signaling).
  const numext::uint16_t HALF_QUIET_BIT = 0x0200;
  VERIFY(
    (numext::isnan)(std::numeric_limits<half>::quiet_NaN())
    && (numext::isnan)(half(std::numeric_limits<float>::quiet_NaN()))
    && ((numext::bit_cast<numext::uint16_t>(std::numeric_limits<half>::quiet_NaN()) & HALF_QUIET_BIT) > 0)
    && ((numext::bit_cast<numext::uint16_t>(half(std::numeric_limits<float>::quiet_NaN())) & HALF_QUIET_BIT) > 0) );
  // After a cast to half, a signaling NaN may become non-signaling
  // (e.g. in the case of casting float to native __fp16). Thus, we check that
  // both are NaN, and that only the `numeric_limits` version is signaling.
  VERIFY(
    (numext::isnan)(std::numeric_limits<half>::signaling_NaN())
    && (numext::isnan)(half(std::numeric_limits<float>::signaling_NaN()))
    && ((numext::bit_cast<numext::uint16_t>(std::numeric_limits<half>::signaling_NaN()) & HALF_QUIET_BIT) == 0) );

  VERIFY( (std::numeric_limits<half>::min)() > half(0.f) );
  VERIFY( (std::numeric_limits<half>::denorm_min)() > half(0.f) );
  VERIFY( (std::numeric_limits<half>::min)()/half(2) > half(0.f) );
  VERIFY_IS_EQUAL( (std::numeric_limits<half>::denorm_min)()/half(2), half(0.f) );
}

// [VERIFICATION] Match test/main.h scalar comparison and precision.
// Widen only for printing the two values in the report.
namespace eigen_test {
inline void verify(const Eigen::half& a, const Eigen::half& b, int line) {
    const bool passed = Eigen::internal::isApprox(a, b, Eigen::NumTraits<Eigen::half>::dummy_precision());
    record(line, passed, [&] { write_scalar(float(a)); }, [&] { write_scalar(float(b)); });
}
}  // namespace eigen_test

static void remainder_cases() {
#line 272 "upstream/test/half_float.cpp"
  VERIFY_IS_APPROX(numext::fmod(half(5.3f), half(2.0f)), half(1.3f));
  VERIFY_IS_APPROX(fmod(half(5.3f), half(2.0f)), half(1.3f));
  VERIFY_IS_APPROX(numext::fmod(half(-18.5f), half(-4.2f)), half(-1.7f));
  VERIFY_IS_APPROX(fmod(half(-18.5f), half(-4.2f)), half(-1.7f));
}

#line 278 "upstream/test/half_float.cpp"
void test_trigonometric_functions()
{
  VERIFY_IS_APPROX(numext::cos(half(0.0f)), half(cosf(0.0f)));
  VERIFY_IS_APPROX(cos(half(0.0f)), half(cosf(0.0f)));
  VERIFY_IS_APPROX(numext::cos(half(EIGEN_PI)), half(cosf(EIGEN_PI)));
  // VERIFY_IS_APPROX(numext::cos(half(EIGEN_PI/2)), half(cosf(EIGEN_PI/2)));
  // VERIFY_IS_APPROX(numext::cos(half(3*EIGEN_PI/2)), half(cosf(3*EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::cos(half(3.5f)), half(cosf(3.5f)));

  VERIFY_IS_APPROX(numext::sin(half(0.0f)), half(sinf(0.0f)));
  VERIFY_IS_APPROX(sin(half(0.0f)), half(sinf(0.0f)));
  //  VERIFY_IS_APPROX(numext::sin(half(EIGEN_PI)), half(sinf(EIGEN_PI)));
  VERIFY_IS_APPROX(numext::sin(half(EIGEN_PI/2)), half(sinf(EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::sin(half(3*EIGEN_PI/2)), half(sinf(3*EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::sin(half(3.5f)), half(sinf(3.5f)));

  VERIFY_IS_APPROX(numext::tan(half(0.0f)), half(tanf(0.0f)));
  VERIFY_IS_APPROX(tan(half(0.0f)), half(tanf(0.0f)));
  //  VERIFY_IS_APPROX(numext::tan(half(EIGEN_PI)), half(tanf(EIGEN_PI)));
  //  VERIFY_IS_APPROX(numext::tan(half(EIGEN_PI/2)), half(tanf(EIGEN_PI/2)));
  //VERIFY_IS_APPROX(numext::tan(half(3*EIGEN_PI/2)), half(tanf(3*EIGEN_PI/2)));
  VERIFY_IS_APPROX(numext::tan(half(3.5f)), half(tanf(3.5f)));
}

// [VERIFICATION] The original test prints NumTraits values. Capture its
// stream locally so observations.csv stays valid. Check the bit patterns
// against numeric_limits, including the quiet NaN which cannot compare equal.
static void check_trait_bits() {
    using T = half;
    using Limits = std::numeric_limits<T>;
    using Traits = Eigen::NumTraits<T>;
    const auto bits = [](T value) { return Eigen::numext::bit_cast<Eigen::numext::uint16_t>(value); };
    std::ostringstream actual, reference;
    actual << Traits::highest();
    reference << static_cast<float>((Limits::max)());
#line 125 "upstream/test/half_float.cpp"
    VERIFY(bits(Traits::epsilon()) == bits((Limits::epsilon)()));
#line 126 "upstream/test/half_float.cpp"
    VERIFY(bits(Traits::highest()) == bits((Limits::max)()) && actual.str() == reference.str());
#line 127 "upstream/test/half_float.cpp"
    VERIFY(bits(Traits::lowest()) == bits((Limits::lowest)()));
#line 130 "upstream/test/half_float.cpp"
    VERIFY(bits(Traits::infinity()) == bits((Limits::infinity)()));
#line 131 "upstream/test/half_float.cpp"
    VERIFY(bits(Traits::quiet_NaN()) == bits((Limits::quiet_NaN)()));
}

// [VERIFICATION] Keep the original expected bit constants. Log
// unsigned integers through the shared observation writer.
#define VERIFY_HALF_BITS_EQUAL(value, expected) \
    VERIFY_IS_EQUAL(numext::bit_cast<numext::uint16_t>(value), static_cast<numext::uint16_t>(expected))
static void conversion_bits() {
    using Eigen::half_impl::__half_raw;
#line 43 "upstream/test/half_float.cpp"
  VERIFY_HALF_BITS_EQUAL(half(1.0f), 0x3c00);
  VERIFY_HALF_BITS_EQUAL(half(0.5f), 0x3800);
  VERIFY_HALF_BITS_EQUAL(half(0.33333f), 0x3555);
  VERIFY_HALF_BITS_EQUAL(half(0.0f), 0x0000);
  VERIFY_HALF_BITS_EQUAL(half(-0.0f), 0x8000);
  VERIFY_HALF_BITS_EQUAL(half(65504.0f), 0x7bff);
  VERIFY_HALF_BITS_EQUAL(half(65536.0f), 0x7c00);  // Becomes infinity.

  // Denormals.
  VERIFY_HALF_BITS_EQUAL(half(-5.96046e-08f), 0x8001);
  VERIFY_HALF_BITS_EQUAL(half(5.96046e-08f), 0x0001);
  VERIFY_HALF_BITS_EQUAL(half(1.19209e-07f), 0x0002);

  // Verify round-to-nearest-even behavior.
  float val1 = float(half(__half_raw(0x3c00)));
  float val2 = float(half(__half_raw(0x3c01)));
  float val3 = float(half(__half_raw(0x3c02)));
  VERIFY_HALF_BITS_EQUAL(half(0.5f * (val1 + val2)), 0x3c00);
  VERIFY_HALF_BITS_EQUAL(half(0.5f * (val2 + val3)), 0x3c02);

  // Conversion from int.
  VERIFY_HALF_BITS_EQUAL(half(-1), 0xbc00);
  VERIFY_HALF_BITS_EQUAL(half(0), 0x0000);
  VERIFY_HALF_BITS_EQUAL(half(1), 0x3c00);
  VERIFY_HALF_BITS_EQUAL(half(2), 0x4000);
  VERIFY_HALF_BITS_EQUAL(half(3), 0x4200);

  // Conversion from bool.
  VERIFY_HALF_BITS_EQUAL(half(false), 0x0000);
  VERIFY_HALF_BITS_EQUAL(half(true), 0x3c00);
}
#undef VERIFY_HALF_BITS_EQUAL

#line 1 "test_half_float_modi.cpp (complex_and_default_half)"
// [VERIFICATION] Reuse the original expected half bits for a complex
// source with a nonzero imaginary component and a default raw value.
static void complex_and_default_half() {
    const half value(std::complex<float>(0.5f, -4.f));
    half zero;
#line 44 "upstream/test/half_float.cpp"
    VERIFY(numext::bit_cast<numext::uint16_t>(value) == 0x3800);
#line 46 "upstream/test/half_float.cpp"
    VERIFY(numext::bit_cast<numext::uint16_t>(zero) == 0x0000);
}

#line 1 "test_half_float_modi.cpp (default_raw_half)"
// [VERIFICATION] Keep the public half check above. Construct the raw
// representation directly in nonzero storage and check the same zero bits.
static void default_raw_half() {
    using Raw = Eigen::half_impl::__half_raw;
    alignas(Raw) unsigned char storage[sizeof(Raw)];
    for (auto& byte : storage) byte = 0xff;
    const Raw* raw = ::new (static_cast<void*>(storage)) Raw;
#line 46 "upstream/test/half_float.cpp"
    VERIFY(numext::bit_cast<numext::uint16_t>(half(*raw)) == 0x0000);
}

#line 1 "test_half_float_modi.cpp (half_compound)"
// [VERIFICATION] Extend representable arithmetic to compound assignment, Index division and equal operands.
static void half_compound() {
    const half two(2.f);
    half v{float(eigen_test::repeat)};
    half& product = (v *= two);
#line 166 "upstream/test/half_float.cpp"
    VERIFY(&product == &v && float(v) == 2.f*eigen_test::repeat);
    half& quotient = (v /= two);
#line 167 "upstream/test/half_float.cpp"
    VERIFY(&quotient == &v && float(v) == float(eigen_test::repeat));
#line 168 "upstream/test/half_float.cpp"
    VERIFY_IS_EQUAL(float(v / Eigen::Index(2)), 0.5f*eigen_test::repeat);
#line 189 "upstream/test/half_float.cpp"
    VERIFY(v >= v && half(-0.f) >= half(0.f) && !(half(-1.f) >= v));
#line 190 "upstream/test/half_float.cpp"
    VERIFY((Eigen::half_impl::max)(v,half(-1.f)) == v && (Eigen::half_impl::max)(half(-1.f),v) == v);
#line 156 "upstream/test/half_float.cpp"
    VERIFY_IS_EQUAL(float(std::numeric_limits<half>::round_error()), 0.5f);
}

#line 1 "test_half_float_modi.cpp (half_scalar_cast)"
// [VERIFICATION] Use the scalar conversion functors on known binary16 patterns.
static void half_scalar_cast() {
    const half x = Eigen::internal::scalar_cast_op<float,half>()(0.5f);
    const half y = Eigen::internal::scalar_cast_op<int,half>()(-2);
#line 44 "upstream/test/half_float.cpp"
    VERIFY(numext::bit_cast<numext::uint16_t>(x) == 0x3800);
#line 67 "upstream/test/half_float.cpp"
    VERIFY(numext::bit_cast<numext::uint16_t>(y) == 0xc000);
    const Eigen::internal::scalar_cast_op<half,float> widen;
#line 43 "upstream/test/half_float.cpp"
    VERIFY(widen(x)==0.5f && widen(y)==-2.f);
}

#line 1 "test_half_float_modi.cpp (driver)"
// [VERIFICATION] Use the original repeat count through the existing report runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("arithmetic", [] { test_arithmetic(); });
        eigen_test::run("comparison", [] { test_comparison(); });
        eigen_test::run("basic_functions", [] { test_basic_functions(); });
        eigen_test::run("limits", [] { test_numtraits(); });
        eigen_test::run("conversion", [] { test_conversion(); });
        eigen_test::run("remainder", [] { remainder_cases(); });
        eigen_test::run("trigonometry", [] { test_trigonometric_functions(); });
        eigen_test::run("trait_bits", [] { check_trait_bits(); });
        eigen_test::run("conversion_bits", [] { conversion_bits(); });
        eigen_test::run("complex_and_default_half", [] { complex_and_default_half(); });
        eigen_test::run("default_raw_half", [] { default_raw_half(); });
        eigen_test::run("half_compound", [] { half_compound(); });
        eigen_test::run("half_scalar_cast", [] { half_scalar_cast(); });
    });
}
