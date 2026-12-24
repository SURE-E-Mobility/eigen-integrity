// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008-2009 Gael Guennebaud <gael.guennebaud@inria.fr>
// Copyright (C) 2006-2008 Benoit Jacob <jacob.benoit.1@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] ARM64 NEON real, integer and complex packets. Keep original scalar references, packet checks and scatter/gather.
#include <vector>
#include "support/support.hpp"
#include "../data/upstream/test/packetmath_test_shared.h"
#include "../data/upstream/test/random_without_cast_overflow.h"
#if !defined(EIGEN_VECTORIZE_NEON) || !EIGEN_ARCH_ARM64
#error "packetmath requires the ARM64 NEON SDK"
#endif

using namespace Eigen;

static_assert(internal::packet_traits<float>::size == 4 && internal::packet_traits<double>::size == 2,
              "Packet sizes must match the observation counts");

#ifdef EIGEN_FUNCTIONAL_PACKETMATH_NEON
#include <cstring>

// [VERIFICATION] Separate executable for additional packetmath checks.
// Keep the existing packetmath run and any failures in its own report.
// Extend the scalar reference and packet-store checks from packetmath.cpp.
// Use small, exactly representable inputs so signed products cannot overflow.
template<class Packet>
static void integer_multiply_add() {
    using Scalar = typename internal::unpacket_traits<Packet>::type;
    constexpr int size = internal::unpacket_traits<Packet>::size;
    EIGEN_ALIGN_MAX Scalar a[size], b[size], c[size], ref[size], result[size];
    for (int i = 0; i < size; ++i) {
        const int x = (i + int(eigen_test::repeat)) % 11;
        a[i] = Scalar(std::is_signed<Scalar>::value ? x - 5 : x);
        b[i] = Scalar(2 + i % 4);
        c[i] = Scalar(1 + i);
        ref[i] = Scalar(a[i] * b[i] + c[i]);
    }
    internal::pstore(result, internal::pmadd(internal::pload<Packet>(a),
        internal::pload<Packet>(b), internal::pload<Packet>(c)));
#line 1136 "upstream/test/packetmath.cpp"
    VERIFY(std::memcmp(ref, result, sizeof(ref)) == 0);
}

// [VERIFICATION] Combine the original addition and subtraction references
// in alternating lanes. Each parity is verified independently.
template<class Packet>
static void alternating_sum() {
    using Scalar = typename internal::unpacket_traits<Packet>::type;
    constexpr int size = internal::unpacket_traits<Packet>::size;
    EIGEN_ALIGN_MAX Scalar a[size], b[size], result[size];
    for (int i = 0; i < size; ++i) {
        a[i] = Scalar(int(eigen_test::repeat) - 5 + i);
        b[i] = Scalar(2 * i + 1);
    }
    internal::pstore(result, internal::paddsub(internal::pload<Packet>(a), internal::pload<Packet>(b)));
    bool even = true, odd = true;
    for (int i = 0; i < size; i += 2) {
        even &= result[i] == a[i] - b[i];
        odd &= result[i+1] == a[i+1] + b[i+1];
    }
#line 462 "upstream/test/packetmath.cpp"
    VERIFY(odd);
    VERIFY(even);
}

// [VERIFICATION] Extend the load/convert/store check at upstream line 170.
// preinterpret must preserve every byte, including signed zero and sign bits.
// The reference is the source byte sequence, not a numeric pcast result.
template<class To, class From>
static void preserve_bits() {
    using Src = typename internal::unpacket_traits<From>::type;
    using Dst = typename internal::unpacket_traits<To>::type;
    EIGEN_ALIGN_MAX Src input[internal::unpacket_traits<From>::size];
    EIGEN_ALIGN_MAX Dst output[internal::unpacket_traits<To>::size];
    static_assert(sizeof(input) == sizeof(output), "Mismatched packet widths");
    unsigned char bytes[sizeof(input)] = {};
    for (unsigned i = 0; i < sizeof(input); ++i) {
        if (eigen_test::repeat == 1) bytes[i] = i % 4 == 3 ? 0x80 : 0;
        else bytes[i] = static_cast<unsigned char>((i * 37 + eigen_test::repeat * 17) & 0xfd);
    }
    std::memcpy(input, bytes, sizeof(input));
    const From src = internal::pload<From>(input);
    internal::pstore(output, internal::preinterpret<To>(src));
#line 170 "upstream/test/packetmath.cpp"
    VERIFY(std::memcmp(bytes, output, sizeof(output)) == 0);
}

// [VERIFICATION] Compare the scalar packet fallback to an independent
// conversion. Unused source positions are distinct from the first value.
static void scalar_cast_widths() {
    const int x = int(eigen_test::repeat) - 6;
    const float expected = static_cast<float>(x);
#line 170 "upstream/test/packetmath.cpp"
    VERIFY((internal::pcast<int, float>(x) == expected));
#line 170 "upstream/test/packetmath.cpp"
    VERIFY((internal::pcast<int, float>(x, 11) == expected));
#line 170 "upstream/test/packetmath.cpp"
    VERIFY((internal::pcast<int, float>(x, 11, 12, 13) == expected));
#line 170 "upstream/test/packetmath.cpp"
    VERIFY((internal::pcast<int, float>(x, 11, 12, 13, 14, 15, 16, 17) == expected));
}

// [VERIFICATION] Mixed scalar types select the generic conjugation helpers.
static void mixed_conjugation() {
    using Complex = std::complex<double>;
    const Complex x(1., double(eigen_test::repeat)), z(-1., 2.);
    const double y = -2.;
    const internal::conj_helper<Complex, double, true, true> both;
    const internal::conj_helper<Complex, double, false, true> rhs;
#line 1124 "upstream/test/packetmath.cpp"
    VERIFY(both.pmul(x, y) == std::conj(x) * y);
#line 1132 "upstream/test/packetmath.cpp"
    VERIFY(both.pmadd(x, y, z) == std::conj(x) * y + z);
#line 1132 "upstream/test/packetmath.cpp"
    VERIFY(rhs.pmadd(x, y, z) == x * y + z);
#line 1165 "upstream/test/packetmath.cpp"
    VERIFY(internal::pcplxflip(x) == Complex(x.imag(), x.real()));
}

#line 1 "test_packetmath_modi.cpp (packet_memory_and_xor)"
// [VERIFICATION] Check all lanes of the generic load and broadcast helpers.
// Toggle the sign bit using the scalar form of the upstream packet XOR.
static void packet_memory_and_xor() {
    using Packet = internal::Packet4f;
    const float x = float(eigen_test::repeat);
    EIGEN_ALIGN_MAX float src[4] = {x, -x, x+1.f, x+2.f};
    EIGEN_ALIGN_MAX float dst[4];
    internal::pstore(dst, internal::ploadt_ro<Packet, Aligned>(src));
#line 419 "upstream/test/packetmath.cpp"
    VERIFY(dst[0]==src[0] && dst[1]==src[1] && dst[2]==src[2] && dst[3]==src[3]);
    internal::pstore1<Packet>(dst, x);
#line 473 "upstream/test/packetmath.cpp"
    VERIFY(dst[0]==x && dst[1]==x && dst[2]==x && dst[3]==x);
#line 607 "upstream/test/packetmath.cpp"
    VERIFY(internal::pxor(x, -0.0f) == -x);
}

#line 1 "test_packetmath_modi.cpp (neon_swizzle)"
// [VERIFICATION] Extend the packet permutation check with an explicit reverse-lane mask.
static void neon_swizzle() {
    alignas(16) float src[] = {float(eigen_test::repeat),-3.f,7.f,0.f};
    alignas(16) float out[4];
    const auto a = internal::pload<internal::Packet4f>(src);
    internal::pstore(out,internal::vec4f_swizzle1(a,3,2,1,0));
#line 541 "upstream/test/packetmath.cpp"
    VERIFY(out[0]==src[3] && out[1]==src[2] && out[2]==src[1] && out[3]==src[0]);
}

#line 1 "test_packetmath_modi.cpp (neon_minimum_nan)"
// [VERIFICATION] Apply the upstream NaN propagation check lane by lane for each retained packet width.
static void neon_minimum_nan() {
    auto check = [](auto packet, auto scalar) {
        using P = decltype(packet);
        using T = decltype(scalar);
        constexpr int lanes = internal::unpacket_traits<P>::size;
        alignas(16) T a[lanes], b[lanes], result[lanes];
        for (int i=0; i<lanes; ++i) {
            a[i] = T(i%2 ? -3 : 4);
            b[i] = T(i%2 ? -1 : 2);
        }
        internal::pstore(result,internal::pmin<PropagateNaN>(internal::pload<P>(a),internal::pload<P>(b)));
        bool ok = true;
        for (int i=0; i<lanes; ++i) ok &= result[i] == T(i%2 ? -3 : 2);
        a[0] = b[1] = NumTraits<T>::quiet_NaN();
        internal::pstore(result,internal::pmin<PropagateNaN>(internal::pload<P>(a),internal::pload<P>(b)));
        return ok && (numext::isnan)(result[0]) && (numext::isnan)(result[1]);
    };
#line 1076 "upstream/test/packetmath.cpp"
    VERIFY(check(internal::Packet4f{},float{}));
#line 1088 "upstream/test/packetmath.cpp"
    VERIFY(check(internal::Packet2f{},float{}));
#line 1094 "upstream/test/packetmath.cpp"
    VERIFY(check(internal::Packet2d{},double{}));
#line 1089 "upstream/test/packetmath.cpp"
    VERIFY(check(internal::Packet4bf{},bfloat16(0)));
}

#line 1 "test_packetmath_modi.cpp (real_to_complex_packets)"
// [VERIFICATION] Check both real-to-complex packet widths against scalar construction.
static void real_to_complex_packets() {
    alignas(16) float in[] = {-float(eigen_test::repeat),2.5f};
    alignas(16) std::complex<float> out[2];
    internal::pstore(out,internal::pcast<float,internal::Packet1cf>(in[0]));
#line 170 "upstream/test/packetmath.cpp"
    VERIFY(out[0] == std::complex<float>(in[0],0.f));
    internal::pstore(out,internal::pcast<internal::Packet2f,internal::Packet2cf>(internal::pload<internal::Packet2f>(in)));
#line 168 "upstream/test/packetmath.cpp"
    VERIFY(out[0] == std::complex<float>(in[0],0.f) && out[1] == std::complex<float>(in[1],0.f));
}

#line 1 "test_packetmath_modi.cpp (NEON extension)"
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("paddsub_Packet2f", [] { alternating_sum<internal::Packet2f>(); });
        eigen_test::run("paddsub_Packet4f", [] { alternating_sum<internal::Packet4f>(); });
        eigen_test::run("pmadd_Packet4c", [] { integer_multiply_add<internal::Packet4c>(); });
        eigen_test::run("pmadd_Packet8c", [] { integer_multiply_add<internal::Packet8c>(); });
        eigen_test::run("pmadd_Packet16c", [] { integer_multiply_add<internal::Packet16c>(); });
        eigen_test::run("pmadd_Packet4uc", [] { integer_multiply_add<internal::Packet4uc>(); });
        eigen_test::run("pmadd_Packet8uc", [] { integer_multiply_add<internal::Packet8uc>(); });
        eigen_test::run("pmadd_Packet16uc", [] { integer_multiply_add<internal::Packet16uc>(); });
        eigen_test::run("pmadd_Packet4s", [] { integer_multiply_add<internal::Packet4s>(); });
        eigen_test::run("pmadd_Packet8s", [] { integer_multiply_add<internal::Packet8s>(); });
        eigen_test::run("pmadd_Packet4us", [] { integer_multiply_add<internal::Packet4us>(); });
        eigen_test::run("pmadd_Packet8us", [] { integer_multiply_add<internal::Packet8us>(); });
        eigen_test::run("pmadd_Packet2i", [] { integer_multiply_add<internal::Packet2i>(); });
        eigen_test::run("pmadd_Packet4i", [] { integer_multiply_add<internal::Packet4i>(); });
        eigen_test::run("pmadd_Packet2ui", [] { integer_multiply_add<internal::Packet2ui>(); });
        eigen_test::run("pmadd_Packet4ui", [] { integer_multiply_add<internal::Packet4ui>(); });
        eigen_test::run("paddsub_Packet2d", [] { alternating_sum<internal::Packet2d>(); });
        eigen_test::run("bits_Packet2ui_to_Packet2f", [] { preserve_bits<internal::Packet2f, internal::Packet2ui>(); });
        eigen_test::run("bits_Packet4ui_to_Packet4f", [] { preserve_bits<internal::Packet4f, internal::Packet4ui>(); });
        eigen_test::run("bits_Packet4uc_to_Packet4c", [] { preserve_bits<internal::Packet4c, internal::Packet4uc>(); });
        eigen_test::run("bits_Packet8uc_to_Packet8c", [] { preserve_bits<internal::Packet8c, internal::Packet8uc>(); });
        eigen_test::run("bits_Packet16uc_to_Packet16c", [] { preserve_bits<internal::Packet16c, internal::Packet16uc>(); });
        eigen_test::run("bits_Packet4c_to_Packet4uc", [] { preserve_bits<internal::Packet4uc, internal::Packet4c>(); });
        eigen_test::run("bits_Packet8c_to_Packet8uc", [] { preserve_bits<internal::Packet8uc, internal::Packet8c>(); });
        eigen_test::run("bits_Packet16c_to_Packet16uc", [] { preserve_bits<internal::Packet16uc, internal::Packet16c>(); });
        eigen_test::run("bits_Packet4us_to_Packet4s", [] { preserve_bits<internal::Packet4s, internal::Packet4us>(); });
        eigen_test::run("bits_Packet8us_to_Packet8s", [] { preserve_bits<internal::Packet8s, internal::Packet8us>(); });
        eigen_test::run("bits_Packet4s_to_Packet4us", [] { preserve_bits<internal::Packet4us, internal::Packet4s>(); });
        eigen_test::run("bits_Packet8s_to_Packet8us", [] { preserve_bits<internal::Packet8us, internal::Packet8s>(); });
        eigen_test::run("bits_Packet2ui_to_Packet2i", [] { preserve_bits<internal::Packet2i, internal::Packet2ui>(); });
        eigen_test::run("bits_Packet4ui_to_Packet4i", [] { preserve_bits<internal::Packet4i, internal::Packet4ui>(); });
        eigen_test::run("bits_Packet2f_to_Packet2ui", [] { preserve_bits<internal::Packet2ui, internal::Packet2f>(); });
        eigen_test::run("bits_Packet2i_to_Packet2ui", [] { preserve_bits<internal::Packet2ui, internal::Packet2i>(); });
        eigen_test::run("bits_Packet4f_to_Packet4ui", [] { preserve_bits<internal::Packet4ui, internal::Packet4f>(); });
        eigen_test::run("bits_Packet4i_to_Packet4ui", [] { preserve_bits<internal::Packet4ui, internal::Packet4i>(); });
        eigen_test::run("bits_Packet2ul_to_Packet2l", [] { preserve_bits<internal::Packet2l, internal::Packet2ul>(); });
        eigen_test::run("bits_Packet2l_to_Packet2ul", [] { preserve_bits<internal::Packet2ul, internal::Packet2l>(); });
        eigen_test::run("bits_Packet2ul_to_Packet2d", [] { preserve_bits<internal::Packet2d, internal::Packet2ul>(); });
        eigen_test::run("bits_Packet2d_to_Packet2ul", [] { preserve_bits<internal::Packet2ul, internal::Packet2d>(); });
        eigen_test::run("bits_Packet4i_to_Packet2d", [] { preserve_bits<internal::Packet2d, internal::Packet4i>(); });
        eigen_test::run("bits_Packet2d_to_Packet4i", [] { preserve_bits<internal::Packet4i, internal::Packet2d>(); });
        eigen_test::run("scalar_cast_widths", [] { scalar_cast_widths(); });
        eigen_test::run("mixed_conjugation", [] { mixed_conjugation(); });
        eigen_test::run("packet_memory_and_xor", [] { packet_memory_and_xor(); });
        eigen_test::run("neon_swizzle", [] { neon_swizzle(); });
        eigen_test::run("neon_minimum_nan", [] { neon_minimum_nan(); });
        eigen_test::run("real_to_complex_packets", [] { real_to_complex_packets(); });
    });
}
#else

#line 14 "upstream/test/packetmath.cpp"
template <typename T>
inline T REF_ADD(const T& a, const T& b) {
  return a + b;
}
template <typename T>
inline T REF_SUB(const T& a, const T& b) {
  return a - b;
}
template <typename T>
inline T REF_MUL(const T& a, const T& b) {
  return a * b;
}
template <typename T>
inline T REF_DIV(const T& a, const T& b) {
  return a / b;
}
template <typename T>
inline T REF_ABS_DIFF(const T& a, const T& b) {
  return a > b ? a - b : b - a;
}
// [VERIFICATION] Original scalar-vs-NEON mask checks for float and double.
#line 247 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet>
void packetmath_boolean_mask_ops() {
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  const int size = 2 * PacketSize;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
  EIGEN_ALIGN_MAX Scalar ref[size];

  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>();
  }
  CHECK_CWISE1(internal::ptrue, internal::ptrue);
  CHECK_CWISE2_IF(true, internal::pandnot, internal::pandnot);
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(i);
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }

  CHECK_CWISE2_IF(true, internal::pcmp_eq, internal::pcmp_eq);

  //Test (-0) == (0) for signed operations
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(-0.0);
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }
  CHECK_CWISE2_IF(true, internal::pcmp_eq, internal::pcmp_eq);

  //Test NaN
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = NumTraits<Scalar>::quiet_NaN();
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }
  CHECK_CWISE2_IF(true, internal::pcmp_eq, internal::pcmp_eq);
}

#line 282 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet>
void packetmath_boolean_mask_ops_real() {
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  const int size = 2 * PacketSize;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
  EIGEN_ALIGN_MAX Scalar ref[size];

  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = internal::random<Scalar>();
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }

  CHECK_CWISE2_IF(true, internal::pcmp_lt_or_nan, internal::pcmp_lt_or_nan);

  //Test (-0) <=/< (0) for signed operations
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(-0.0);
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }
  CHECK_CWISE2_IF(true, internal::pcmp_lt_or_nan, internal::pcmp_lt_or_nan);

  //Test NaN
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = NumTraits<Scalar>::quiet_NaN();
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }
  CHECK_CWISE2_IF(true, internal::pcmp_lt_or_nan, internal::pcmp_lt_or_nan);
}

template <typename Scalar, typename Packet>
void packetmath_boolean_mask_ops_notcomplex() {
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  const int size = 2 * PacketSize;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
  EIGEN_ALIGN_MAX Scalar ref[size];

  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = internal::random<Scalar>();
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }

  CHECK_CWISE2_IF(true, internal::pcmp_le, internal::pcmp_le);
  CHECK_CWISE2_IF(true, internal::pcmp_lt, internal::pcmp_lt);

  //Test (-0) <=/< (0) for signed operations
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(-0.0);
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }
  CHECK_CWISE2_IF(true, internal::pcmp_le, internal::pcmp_le);
  CHECK_CWISE2_IF(true, internal::pcmp_lt, internal::pcmp_lt);

  //Test NaN
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = NumTraits<Scalar>::quiet_NaN();
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }
  CHECK_CWISE2_IF(true, internal::pcmp_le, internal::pcmp_le);
  CHECK_CWISE2_IF(true, internal::pcmp_lt, internal::pcmp_lt);
}

#line 352 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet>
void packetmath_minus_zero_add() {
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  const int size = 2 * PacketSize;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
  EIGEN_ALIGN_MAX Scalar ref[size];

  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(-0.0);
    data1[i + PacketSize] = Scalar(-0.0);
  }
  CHECK_CWISE2_IF(internal::packet_traits<Scalar>::HasAdd, REF_ADD, internal::padd);
}
#line 391 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet>
void packetmath() {
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  typedef typename NumTraits<Scalar>::Real RealScalar;

#line 401 "upstream/test/packetmath.cpp"
  const int max_size = PacketSize > 4 ? PacketSize : 4;
  const int size = PacketSize * max_size;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
  EIGEN_ALIGN_MAX Scalar data3[size];
  EIGEN_ALIGN_MAX Scalar ref[size];
  RealScalar refvalue = RealScalar(0);

#line 412 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>() / RealScalar(PacketSize);
    data2[i] = internal::random<Scalar>() / RealScalar(PacketSize);
    refvalue = (std::max)(refvalue, numext::abs(data1[i]));
  }

  internal::pstore(data2, internal::pload<Packet>(data1));
  VERIFY(test::areApprox(data1, data2, PacketSize) && "aligned load/store");

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstore(data2, internal::ploadu<Packet>(data1 + offset));
    VERIFY(test::areApprox(data1 + offset, data2, PacketSize) && "internal::ploadu");
  }

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstoreu(data2 + offset, internal::pload<Packet>(data1));
    VERIFY(test::areApprox(data1, data2 + offset, PacketSize) && "internal::pstoreu");
  }

#line 458 "upstream/test/packetmath.cpp"
  VERIFY((!PacketTraits::Vectorizable) || PacketTraits::HasAdd);
  VERIFY((!PacketTraits::Vectorizable) || PacketTraits::HasSub);
  VERIFY((!PacketTraits::Vectorizable) || PacketTraits::HasMul);

  CHECK_CWISE2_IF(PacketTraits::HasAdd, REF_ADD, internal::padd);
  CHECK_CWISE2_IF(PacketTraits::HasSub, REF_SUB, internal::psub);
  CHECK_CWISE2_IF(PacketTraits::HasMul, REF_MUL, internal::pmul);
  CHECK_CWISE2_IF(PacketTraits::HasDiv, REF_DIV, internal::pdiv);

  if (PacketTraits::HasNegate) CHECK_CWISE1(internal::negate, internal::pnegate);
  CHECK_CWISE1(numext::conj, internal::pconj);

  for (int offset = 0; offset < 3; ++offset) {
    for (int i = 0; i < PacketSize; ++i) ref[i] = data1[offset];
    internal::pstore(data2, internal::pset1<Packet>(data1[offset]));
    VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::pset1");
  }

  {
    for (int i = 0; i < PacketSize * 4; ++i) ref[i] = data1[i / PacketSize];
    Packet A0, A1, A2, A3;
    internal::pbroadcast4<Packet>(data1, A0, A1, A2, A3);
    internal::pstore(data2 + 0 * PacketSize, A0);
    internal::pstore(data2 + 1 * PacketSize, A1);
    internal::pstore(data2 + 2 * PacketSize, A2);
    internal::pstore(data2 + 3 * PacketSize, A3);
    VERIFY(test::areApprox(ref, data2, 4 * PacketSize) && "internal::pbroadcast4");
  }

  {
    for (int i = 0; i < PacketSize * 2; ++i) ref[i] = data1[i / PacketSize];
    Packet A0, A1;
    internal::pbroadcast2<Packet>(data1, A0, A1);
    internal::pstore(data2 + 0 * PacketSize, A0);
    internal::pstore(data2 + 1 * PacketSize, A1);
    VERIFY(test::areApprox(ref, data2, 2 * PacketSize) && "internal::pbroadcast2");
  }

  VERIFY(internal::isApprox(data1[0], internal::pfirst(internal::pload<Packet>(data1))) && "internal::pfirst");

  if (PacketSize > 1) {
    // apply different offsets to check that ploaddup is robust to unaligned inputs
    for (int offset = 0; offset < 4; ++offset) {
      for (int i = 0; i < PacketSize / 2; ++i) ref[2 * i + 0] = ref[2 * i + 1] = data1[offset + i];
      internal::pstore(data2, internal::ploaddup<Packet>(data1 + offset));
      VERIFY(test::areApprox(ref, data2, PacketSize) && "ploaddup");
    }
  }

  if (PacketSize > 2) {
    // apply different offsets to check that ploadquad is robust to unaligned inputs
    for (int offset = 0; offset < 4; ++offset) {
      for (int i = 0; i < PacketSize / 4; ++i)
        ref[4 * i + 0] = ref[4 * i + 1] = ref[4 * i + 2] = ref[4 * i + 3] = data1[offset + i];
      internal::pstore(data2, internal::ploadquad<Packet>(data1 + offset));
      VERIFY(test::areApprox(ref, data2, PacketSize) && "ploadquad");
    }
  }

  ref[0] = Scalar(0);
  for (int i = 0; i < PacketSize; ++i) ref[0] += data1[i];
  VERIFY(test::isApproxAbs(ref[0], internal::predux(internal::pload<Packet>(data1)), refvalue) && "internal::predux");
#line 529 "upstream/test/packetmath.cpp"
  ref[0] = Scalar(1);
  for (int i = 0; i < PacketSize; ++i) ref[0] = REF_MUL(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_mul(internal::pload<Packet>(data1))) && "internal::predux_mul");

  for (int i = 0; i < PacketSize; ++i) ref[i] = data1[PacketSize - i - 1];
  internal::pstore(data2, internal::preverse(internal::pload<Packet>(data1)));
  VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::preverse");

  internal::PacketBlock<Packet> kernel;
  for (int i = 0; i < PacketSize; ++i) {
    kernel.packet[i] = internal::pload<Packet>(data1 + i * PacketSize);
  }
  ptranspose(kernel);
  for (int i = 0; i < PacketSize; ++i) {
    internal::pstore(data2, kernel.packet[i]);
    for (int j = 0; j < PacketSize; ++j) {
      VERIFY(test::isApproxAbs(data2[j], data1[i + j * PacketSize], refvalue) && "ptranspose");
    }
  }
#line 602 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>();
  }
  CHECK_CWISE1(internal::pzero, internal::pzero);
  CHECK_CWISE2_IF(true, test::reference_or, internal::por);
  CHECK_CWISE2_IF(true, test::reference_xor, internal::pxor);
  CHECK_CWISE2_IF(true, test::reference_and, internal::pand);

#line 610 "upstream/test/packetmath.cpp"
  packetmath_boolean_mask_ops<Scalar, Packet>();
#line 612 "upstream/test/packetmath.cpp"
  packetmath_minus_zero_add<Scalar, Packet>();

  for (int i = 0; i < size; ++i) {
    data1[i] = numext::abs(internal::random<Scalar>());
  }
  CHECK_CWISE1_IF(PacketTraits::HasSqrt, numext::sqrt, internal::psqrt);
#line 618 "upstream/test/packetmath.cpp"
  CHECK_CWISE1_IF(PacketTraits::HasRsqrt, numext::rsqrt, internal::prsqrt);
#line 619 "upstream/test/packetmath.cpp"
}

// [VERIFICATION] Use the upstream exact per-lane comparator for NEON rounding.
#line 628 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet>
void packetmath_real() {
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;

  const int size = PacketSize * 4;
  EIGEN_ALIGN_MAX Scalar data1[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar data2[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar ref[PacketSize * 4];
#line 649 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
    data2[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
  }
#line 658 "upstream/test/packetmath.cpp"
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasCeil, numext::ceil, internal::pceil);
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasFloor, numext::floor, internal::pfloor);
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasRint, numext::rint, internal::print);
#line 665 "upstream/test/packetmath.cpp"
  if (PacketTraits::HasRound || PacketTraits::HasCeil || PacketTraits::HasFloor || PacketTraits::HasRint) {
    typedef typename internal::make_integer<Scalar>::type IntType;
    // Start with values that cannot fit inside an integer, work down to less than one.
    Scalar val = numext::mini(
        Scalar(2) * static_cast<Scalar>(NumTraits<IntType>::highest()),
        NumTraits<Scalar>::highest());
    std::vector<Scalar> values;
    while (val > Scalar(0.25)) {
      // Cover both even and odd, positive and negative cases.
      values.push_back(val);
      values.push_back(val + Scalar(0.3));
      values.push_back(val + Scalar(0.5));
      values.push_back(val + Scalar(0.8));
      values.push_back(val + Scalar(1));
      values.push_back(val + Scalar(1.3));
      values.push_back(val + Scalar(1.5));
      values.push_back(val + Scalar(1.8));
      values.push_back(-val);
      values.push_back(-val - Scalar(0.3));
      values.push_back(-val - Scalar(0.5));
      values.push_back(-val - Scalar(0.8));
      values.push_back(-val - Scalar(1));
      values.push_back(-val - Scalar(1.3));
      values.push_back(-val - Scalar(1.5));
      values.push_back(-val - Scalar(1.8));
      values.push_back(Scalar(-1.5) + val);  // Bug 1785.
      val = val / Scalar(2);
    }
    values.push_back(NumTraits<Scalar>::infinity());
    values.push_back(-NumTraits<Scalar>::infinity());
    values.push_back(NumTraits<Scalar>::quiet_NaN());

    for (size_t k=0; k<values.size(); ++k) {
      data1[0] = values[k];
#line 700 "upstream/test/packetmath.cpp"
      CHECK_CWISE1_EXACT_IF(PacketTraits::HasCeil, numext::ceil, internal::pceil);
      CHECK_CWISE1_EXACT_IF(PacketTraits::HasFloor, numext::floor, internal::pfloor);
      CHECK_CWISE1_EXACT_IF(PacketTraits::HasRint, numext::rint, internal::print);
    }
  }
}

#line 1013 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet>
void packetmath_notcomplex() {
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;

  EIGEN_ALIGN_MAX Scalar data1[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar data2[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar ref[PacketSize * 4];

  Array<Scalar, Dynamic, 1>::Map(data1, PacketSize * 4).setRandom();

  VERIFY((!PacketTraits::Vectorizable) || PacketTraits::HasMin);
  VERIFY((!PacketTraits::Vectorizable) || PacketTraits::HasMax);

  CHECK_CWISE2_IF(PacketTraits::HasMin, (std::min), internal::pmin);
  CHECK_CWISE2_IF(PacketTraits::HasMax, (std::max), internal::pmax);

#line 1032 "upstream/test/packetmath.cpp"
  CHECK_CWISE1(numext::abs, internal::pabs);
#line 1035 "upstream/test/packetmath.cpp"
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmin(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_min(internal::pload<Packet>(data1))) && "internal::predux_min");
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmax(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_max(internal::pload<Packet>(data1))) && "internal::predux_max");

  for (int i = 0; i < PacketSize; ++i) ref[i] = data1[0] + Scalar(i);
  internal::pstore(data2, internal::plset<Packet>(data1[0]));
  VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::plset");
#line 1046 "upstream/test/packetmath.cpp"
  {
    unsigned char* data1_bits = reinterpret_cast<unsigned char*>(data1);
#line 1058 "upstream/test/packetmath.cpp"
    // predux_any
    for (unsigned int i = 0; i < PacketSize * sizeof(Scalar); ++i) data1_bits[i] = 0x0;
    VERIFY((!internal::predux_any(internal::pload<Packet>(data1))) && "internal::predux_any(0000)");
    for (int k = 0; k < PacketSize; ++k) {
      for (unsigned int i = 0; i < sizeof(Scalar); ++i) data1_bits[k * sizeof(Scalar) + i] = 0xff;
      VERIFY(internal::predux_any(internal::pload<Packet>(data1)) && "internal::predux_any(0101)");
      for (unsigned int i = 0; i < sizeof(Scalar); ++i) data1_bits[k * sizeof(Scalar) + i] = 0x00;
    }
  }
#line 1069 "upstream/test/packetmath.cpp"
  // Test NaN propagation.
  if (!NumTraits<Scalar>::IsInteger) {
    // Test reductions with no NaNs.
    ref[0] = data1[0];
    for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmin<PropagateNumbers>(ref[0], data1[i]);
    VERIFY(internal::isApprox(ref[0], internal::predux_min<PropagateNumbers>(internal::pload<Packet>(data1))) && "internal::predux_min<PropagateNumbers>");
    ref[0] = data1[0];
    for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmin<PropagateNaN>(ref[0], data1[i]);
    VERIFY(internal::isApprox(ref[0], internal::predux_min<PropagateNaN>(internal::pload<Packet>(data1))) && "internal::predux_min<PropagateNaN>");
    ref[0] = data1[0];
    for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmax<PropagateNumbers>(ref[0], data1[i]);
    VERIFY(internal::isApprox(ref[0], internal::predux_max<PropagateNumbers>(internal::pload<Packet>(data1))) && "internal::predux_max<PropagateNumbers>");
    ref[0] = data1[0];
    for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmax<PropagateNaN>(ref[0], data1[i]);
    VERIFY(internal::isApprox(ref[0], internal::predux_max<PropagateNaN>(internal::pload<Packet>(data1))) && "internal::predux_max<PropagateNumbers>");
    // A single NaN.
    const size_t index = std::numeric_limits<size_t>::quiet_NaN() % PacketSize;
    data1[index] = NumTraits<Scalar>::quiet_NaN();
    VERIFY(PacketSize==1 || !(numext::isnan)(internal::predux_min<PropagateNumbers>(internal::pload<Packet>(data1))));
    VERIFY((numext::isnan)(internal::predux_min<PropagateNaN>(internal::pload<Packet>(data1))));
    VERIFY(PacketSize==1 || !(numext::isnan)(internal::predux_max<PropagateNumbers>(internal::pload<Packet>(data1))));
    VERIFY((numext::isnan)(internal::predux_max<PropagateNaN>(internal::pload<Packet>(data1))));
    // All NaNs.
    for (int i = 0; i < 4 * PacketSize; ++i) data1[i] = NumTraits<Scalar>::quiet_NaN();
    VERIFY((numext::isnan)(internal::predux_min<PropagateNumbers>(internal::pload<Packet>(data1))));
    VERIFY((numext::isnan)(internal::predux_min<PropagateNaN>(internal::pload<Packet>(data1))));
    VERIFY((numext::isnan)(internal::predux_max<PropagateNumbers>(internal::pload<Packet>(data1))));
    VERIFY((numext::isnan)(internal::predux_max<PropagateNaN>(internal::pload<Packet>(data1))));
  }
}

#line 1212 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet>
void packetmath_scatter_gather() {
  typedef typename NumTraits<Scalar>::Real RealScalar;
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  EIGEN_ALIGN_MAX Scalar data1[PacketSize];
  RealScalar refvalue = RealScalar(0);
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = internal::random<Scalar>() / RealScalar(PacketSize);
  }

  int stride = internal::random<int>(1, 20);

  // Buffer of zeros.
  EIGEN_ALIGN_MAX Scalar buffer[PacketSize * 20] = {};

  Packet packet = internal::pload<Packet>(data1);
  internal::pscatter<Scalar, Packet>(buffer, packet, stride);

  for (int i = 0; i < PacketSize * 20; ++i) {
    if ((i % stride) == 0 && i < stride * PacketSize) {
      VERIFY(test::isApproxAbs(buffer[i], data1[i / stride], refvalue) && "pscatter");
    } else {
      VERIFY(test::isApproxAbs(buffer[i], Scalar(0), refvalue) && "pscatter");
    }
  }

  for (int i = 0; i < PacketSize * 7; ++i) {
    buffer[i] = internal::random<Scalar>() / RealScalar(PacketSize);
  }
  packet = internal::pgather<Scalar, Packet>(buffer, 7);
  internal::pstore(data1, packet);
  for (int i = 0; i < PacketSize; ++i) {
    VERIFY(test::isApproxAbs(data1[i], buffer[i * 7], refvalue) && "pgather");
  }
}

template<class Scalar>
static void real_packet_cases() {
  using Packet = typename internal::packet_traits<Scalar>::type;
  packetmath<Scalar, Packet>();
  packetmath_scatter_gather<Scalar, Packet>();
  packetmath_notcomplex<Scalar, Packet>();
  packetmath_boolean_mask_ops_real<Scalar,Packet>();
  packetmath_boolean_mask_ops_notcomplex<Scalar,Packet>();
  packetmath_real<Scalar,Packet>();
}

// [VERIFICATION] Select original integer loads, stores, add/sub and strided access.
// The original PacketSize divisor bounds integer addition and subtraction.
template<class Scalar, int Lanes>
static void integer_packet_cases() {
  using Packet = typename internal::packet_traits<Scalar>::type;
  static_assert(internal::unpacket_traits<Packet>::size == Lanes, "Unexpected NEON lane count");
#line 393 "upstream/test/packetmath.cpp"
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  typedef typename NumTraits<Scalar>::Real RealScalar;
#line 401 "upstream/test/packetmath.cpp"
  const int max_size = PacketSize > 4 ? PacketSize : 4;
  const int size = PacketSize * max_size;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
#line 406 "upstream/test/packetmath.cpp"
  EIGEN_ALIGN_MAX Scalar ref[size];
#line 412 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>() / RealScalar(PacketSize);
    data2[i] = internal::random<Scalar>() / RealScalar(PacketSize);
#line 416 "upstream/test/packetmath.cpp"
  }

  internal::pstore(data2, internal::pload<Packet>(data1));
  VERIFY(test::areApprox(data1, data2, PacketSize) && "aligned load/store");

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstore(data2, internal::ploadu<Packet>(data1 + offset));
    VERIFY(test::areApprox(data1 + offset, data2, PacketSize) && "internal::ploadu");
  }

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstoreu(data2 + offset, internal::pload<Packet>(data1));
    VERIFY(test::areApprox(data1, data2 + offset, PacketSize) && "internal::pstoreu");
  }
#line 462 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasAdd, REF_ADD, internal::padd);
  CHECK_CWISE2_IF(PacketTraits::HasSub, REF_SUB, internal::psub);
  packetmath_scatter_gather<Scalar,Packet>();
}

// [VERIFICATION] Preserve the original pcast, reference array and HasCast guard.
// Give each supported NEON conversion its own result at upstream line 170.
#line 64 "upstream/test/packetmath.cpp"
// Uses pcast to cast from one array to another.
template <typename SrcPacket, typename TgtPacket, int SrcCoeffRatio, int TgtCoeffRatio>
struct pcast_array;

template <typename SrcPacket, typename TgtPacket, int TgtCoeffRatio>
struct pcast_array<SrcPacket, TgtPacket, 1, TgtCoeffRatio> {
  typedef typename internal::unpacket_traits<SrcPacket>::type SrcScalar;
  typedef typename internal::unpacket_traits<TgtPacket>::type TgtScalar;
  static void cast(const SrcScalar* src, size_t size, TgtScalar* dst) {
    static const int SrcPacketSize = internal::unpacket_traits<SrcPacket>::size;
    static const int TgtPacketSize = internal::unpacket_traits<TgtPacket>::size;
    size_t i;
    for (i = 0; i < size && i + SrcPacketSize <= size; i += TgtPacketSize) {
      internal::pstoreu(dst + i, internal::pcast<SrcPacket, TgtPacket>(internal::ploadu<SrcPacket>(src + i)));
    }
    // Leftovers that cannot be loaded into a packet.
    for (; i < size; ++i) {
      dst[i] = static_cast<TgtScalar>(src[i]);
    }
  }
};

template <typename SrcPacket, typename TgtPacket>
struct pcast_array<SrcPacket, TgtPacket, 2, 1> {
  static void cast(const typename internal::unpacket_traits<SrcPacket>::type* src, size_t size,
                   typename internal::unpacket_traits<TgtPacket>::type* dst) {
    static const int SrcPacketSize = internal::unpacket_traits<SrcPacket>::size;
    static const int TgtPacketSize = internal::unpacket_traits<TgtPacket>::size;
    for (size_t i = 0; i < size; i += TgtPacketSize) {
      SrcPacket a = internal::ploadu<SrcPacket>(src + i);
      SrcPacket b = internal::ploadu<SrcPacket>(src + i + SrcPacketSize);
      internal::pstoreu(dst + i, internal::pcast<SrcPacket, TgtPacket>(a, b));
    }
  }
};

template <typename SrcPacket, typename TgtPacket>
struct pcast_array<SrcPacket, TgtPacket, 4, 1> {
  static void cast(const typename internal::unpacket_traits<SrcPacket>::type* src, size_t size,
                   typename internal::unpacket_traits<TgtPacket>::type* dst) {
    static const int SrcPacketSize = internal::unpacket_traits<SrcPacket>::size;
    static const int TgtPacketSize = internal::unpacket_traits<TgtPacket>::size;
    for (size_t i = 0; i < size; i += TgtPacketSize) {
      SrcPacket a = internal::ploadu<SrcPacket>(src + i);
      SrcPacket b = internal::ploadu<SrcPacket>(src + i + SrcPacketSize);
      SrcPacket c = internal::ploadu<SrcPacket>(src + i + 2 * SrcPacketSize);
      SrcPacket d = internal::ploadu<SrcPacket>(src + i + 3 * SrcPacketSize);
      internal::pstoreu(dst + i, internal::pcast<SrcPacket, TgtPacket>(a, b, c, d));
    }
  }
};

template <typename SrcPacket, typename TgtPacket>
struct pcast_array<SrcPacket, TgtPacket, 8, 1> {
  static void cast(const typename internal::unpacket_traits<SrcPacket>::type* src, size_t size,
                   typename internal::unpacket_traits<TgtPacket>::type* dst) {
    static const int SrcPacketSize = internal::unpacket_traits<SrcPacket>::size;
    static const int TgtPacketSize = internal::unpacket_traits<TgtPacket>::size;
    for (size_t i = 0; i < size; i += TgtPacketSize) {
      SrcPacket a = internal::ploadu<SrcPacket>(src + i);
      SrcPacket b = internal::ploadu<SrcPacket>(src + i + SrcPacketSize);
      SrcPacket c = internal::ploadu<SrcPacket>(src + i + 2 * SrcPacketSize);
      SrcPacket d = internal::ploadu<SrcPacket>(src + i + 3 * SrcPacketSize);
      SrcPacket e = internal::ploadu<SrcPacket>(src + i + 4 * SrcPacketSize);
      SrcPacket f = internal::ploadu<SrcPacket>(src + i + 5 * SrcPacketSize);
      SrcPacket g = internal::ploadu<SrcPacket>(src + i + 6 * SrcPacketSize);
      SrcPacket h = internal::ploadu<SrcPacket>(src + i + 7 * SrcPacketSize);
      internal::pstoreu(dst + i, internal::pcast<SrcPacket, TgtPacket>(a, b, c, d, e, f, g, h));
    }
  }
};

template <typename SrcPacket, typename TgtPacket, int SrcCoeffRatio, int TgtCoeffRatio, bool CanCast = false>
struct test_cast_helper;

template <typename SrcPacket, typename TgtPacket, int SrcCoeffRatio, int TgtCoeffRatio>
struct test_cast_helper<SrcPacket, TgtPacket, SrcCoeffRatio, TgtCoeffRatio, false> {
  static void run() {}
};

template <typename SrcPacket, typename TgtPacket, int SrcCoeffRatio, int TgtCoeffRatio>
struct test_cast_helper<SrcPacket, TgtPacket, SrcCoeffRatio, TgtCoeffRatio, true> {
  static void run() {
    typedef typename internal::unpacket_traits<SrcPacket>::type SrcScalar;
    typedef typename internal::unpacket_traits<TgtPacket>::type TgtScalar;
    static const int SrcPacketSize = internal::unpacket_traits<SrcPacket>::size;
    static const int TgtPacketSize = internal::unpacket_traits<TgtPacket>::size;
    static const int BlockSize = SrcPacketSize * SrcCoeffRatio;
    eigen_assert(BlockSize == TgtPacketSize * TgtCoeffRatio && "Packet sizes and cast ratios are mismatched.");

    static const int DataSize = 10 * BlockSize;
    EIGEN_ALIGN_MAX SrcScalar data1[DataSize];
    EIGEN_ALIGN_MAX TgtScalar data2[DataSize];
    EIGEN_ALIGN_MAX TgtScalar ref[DataSize];

    // Construct a packet of scalars that will not overflow when casting
    for (int i = 0; i < DataSize; ++i) {
      data1[i] = internal::random_without_cast_overflow<SrcScalar, TgtScalar>::value();
    }

    for (int i = 0; i < DataSize; ++i) {
      ref[i] = static_cast<const TgtScalar>(data1[i]);
    }

    pcast_array<SrcPacket, TgtPacket, SrcCoeffRatio, TgtCoeffRatio>::cast(data1, DataSize, data2);

    VERIFY(test::areApprox(ref, data2, DataSize) && "internal::pcast<>");
  }
};

template <typename SrcPacket, typename TgtPacket>
struct test_cast {
  static void run() {
    typedef typename internal::unpacket_traits<SrcPacket>::type SrcScalar;
    typedef typename internal::unpacket_traits<TgtPacket>::type TgtScalar;
    typedef typename internal::type_casting_traits<SrcScalar, TgtScalar> TypeCastingTraits;
    static const int SrcCoeffRatio = TypeCastingTraits::SrcCoeffRatio;
    static const int TgtCoeffRatio = TypeCastingTraits::TgtCoeffRatio;
    static const int SrcPacketSize = internal::unpacket_traits<SrcPacket>::size;
    static const int TgtPacketSize = internal::unpacket_traits<TgtPacket>::size;
    static const bool HasCast =
        internal::unpacket_traits<SrcPacket>::vectorizable && internal::unpacket_traits<TgtPacket>::vectorizable &&
        TypeCastingTraits::VectorizedCast && (SrcPacketSize * SrcCoeffRatio == TgtPacketSize * TgtCoeffRatio);
    test_cast_helper<SrcPacket, TgtPacket, SrcCoeffRatio, TgtCoeffRatio, HasCast>::run();
  }
};

#line 1 "test_packetmath_modi.cpp (NEON conversions)"
// [VERIFICATION] Keep each packet pair traceable even when its scalar types are identical to another pair.
#define VERIFY_NEON_CAST(Src, Dst) \
    eigen_test::run("cast_" #Src "_to_" #Dst, [] { test_cast<internal::Src, internal::Dst>::run(); })

static void neon_cast_cases() {
    // Packet16c
    VERIFY_NEON_CAST(Packet16c, Packet16uc);
    VERIFY_NEON_CAST(Packet16c, Packet2d);
    VERIFY_NEON_CAST(Packet16c, Packet2l);
    VERIFY_NEON_CAST(Packet16c, Packet2ul);
    VERIFY_NEON_CAST(Packet16c, Packet4f);
    VERIFY_NEON_CAST(Packet16c, Packet4i);
    VERIFY_NEON_CAST(Packet16c, Packet4ui);
    VERIFY_NEON_CAST(Packet16c, Packet8s);
    VERIFY_NEON_CAST(Packet16c, Packet8us);
    // Packet16uc
    VERIFY_NEON_CAST(Packet16uc, Packet16c);
    VERIFY_NEON_CAST(Packet16uc, Packet2d);
    VERIFY_NEON_CAST(Packet16uc, Packet2l);
    VERIFY_NEON_CAST(Packet16uc, Packet2ul);
    VERIFY_NEON_CAST(Packet16uc, Packet4f);
    VERIFY_NEON_CAST(Packet16uc, Packet4i);
    VERIFY_NEON_CAST(Packet16uc, Packet4ui);
    VERIFY_NEON_CAST(Packet16uc, Packet8s);
    VERIFY_NEON_CAST(Packet16uc, Packet8us);
    // Packet2d
    VERIFY_NEON_CAST(Packet2d, Packet16c);
    VERIFY_NEON_CAST(Packet2d, Packet16uc);
    VERIFY_NEON_CAST(Packet2d, Packet2l);
    VERIFY_NEON_CAST(Packet2d, Packet2ul);
    VERIFY_NEON_CAST(Packet2d, Packet4f);
    VERIFY_NEON_CAST(Packet2d, Packet4i);
    VERIFY_NEON_CAST(Packet2d, Packet4ui);
    VERIFY_NEON_CAST(Packet2d, Packet8s);
    VERIFY_NEON_CAST(Packet2d, Packet8us);
    // Packet2f
    VERIFY_NEON_CAST(Packet2f, Packet2i);
    VERIFY_NEON_CAST(Packet2f, Packet2ui);
    VERIFY_NEON_CAST(Packet2f, Packet4s);
    VERIFY_NEON_CAST(Packet2f, Packet4us);
    VERIFY_NEON_CAST(Packet2f, Packet8c);
    VERIFY_NEON_CAST(Packet2f, Packet8uc);
    // Packet2i
    VERIFY_NEON_CAST(Packet2i, Packet2f);
    VERIFY_NEON_CAST(Packet2i, Packet2ui);
    VERIFY_NEON_CAST(Packet2i, Packet4s);
    VERIFY_NEON_CAST(Packet2i, Packet4us);
    VERIFY_NEON_CAST(Packet2i, Packet8c);
    VERIFY_NEON_CAST(Packet2i, Packet8uc);
    // Packet2l
    VERIFY_NEON_CAST(Packet2l, Packet16c);
    VERIFY_NEON_CAST(Packet2l, Packet16uc);
    VERIFY_NEON_CAST(Packet2l, Packet2d);
    VERIFY_NEON_CAST(Packet2l, Packet2ul);
    VERIFY_NEON_CAST(Packet2l, Packet4f);
    VERIFY_NEON_CAST(Packet2l, Packet4i);
    VERIFY_NEON_CAST(Packet2l, Packet4ui);
    VERIFY_NEON_CAST(Packet2l, Packet8s);
    VERIFY_NEON_CAST(Packet2l, Packet8us);
    // Packet2ui
    VERIFY_NEON_CAST(Packet2ui, Packet2f);
    VERIFY_NEON_CAST(Packet2ui, Packet2i);
    VERIFY_NEON_CAST(Packet2ui, Packet4s);
    VERIFY_NEON_CAST(Packet2ui, Packet4us);
    VERIFY_NEON_CAST(Packet2ui, Packet8c);
    VERIFY_NEON_CAST(Packet2ui, Packet8uc);
    // Packet2ul
    VERIFY_NEON_CAST(Packet2ul, Packet16c);
    VERIFY_NEON_CAST(Packet2ul, Packet16uc);
    VERIFY_NEON_CAST(Packet2ul, Packet2d);
    VERIFY_NEON_CAST(Packet2ul, Packet2l);
    VERIFY_NEON_CAST(Packet2ul, Packet4f);
    VERIFY_NEON_CAST(Packet2ul, Packet4i);
    VERIFY_NEON_CAST(Packet2ul, Packet4ui);
    VERIFY_NEON_CAST(Packet2ul, Packet8s);
    VERIFY_NEON_CAST(Packet2ul, Packet8us);
    // Packet4c
    VERIFY_NEON_CAST(Packet4c, Packet4uc);
    // Packet4f
    VERIFY_NEON_CAST(Packet4f, Packet16c);
    VERIFY_NEON_CAST(Packet4f, Packet16uc);
    VERIFY_NEON_CAST(Packet4f, Packet2d);
    VERIFY_NEON_CAST(Packet4f, Packet2l);
    VERIFY_NEON_CAST(Packet4f, Packet2ul);
    VERIFY_NEON_CAST(Packet4f, Packet4i);
    VERIFY_NEON_CAST(Packet4f, Packet4ui);
    VERIFY_NEON_CAST(Packet4f, Packet8s);
    VERIFY_NEON_CAST(Packet4f, Packet8us);
    // Packet4i
    VERIFY_NEON_CAST(Packet4i, Packet16c);
    VERIFY_NEON_CAST(Packet4i, Packet16uc);
    VERIFY_NEON_CAST(Packet4i, Packet2d);
    VERIFY_NEON_CAST(Packet4i, Packet2l);
    VERIFY_NEON_CAST(Packet4i, Packet2ul);
    VERIFY_NEON_CAST(Packet4i, Packet4f);
    VERIFY_NEON_CAST(Packet4i, Packet4ui);
    VERIFY_NEON_CAST(Packet4i, Packet8s);
    VERIFY_NEON_CAST(Packet4i, Packet8us);
    // Packet4s
    VERIFY_NEON_CAST(Packet4s, Packet2f);
    VERIFY_NEON_CAST(Packet4s, Packet2i);
    VERIFY_NEON_CAST(Packet4s, Packet2ui);
    VERIFY_NEON_CAST(Packet4s, Packet4us);
    VERIFY_NEON_CAST(Packet4s, Packet8c);
    VERIFY_NEON_CAST(Packet4s, Packet8uc);
    // Packet4uc
    VERIFY_NEON_CAST(Packet4uc, Packet4c);
    // Packet4ui
    VERIFY_NEON_CAST(Packet4ui, Packet16c);
    VERIFY_NEON_CAST(Packet4ui, Packet16uc);
    VERIFY_NEON_CAST(Packet4ui, Packet2d);
    VERIFY_NEON_CAST(Packet4ui, Packet2l);
    VERIFY_NEON_CAST(Packet4ui, Packet2ul);
    VERIFY_NEON_CAST(Packet4ui, Packet4f);
    VERIFY_NEON_CAST(Packet4ui, Packet4i);
    VERIFY_NEON_CAST(Packet4ui, Packet8s);
    VERIFY_NEON_CAST(Packet4ui, Packet8us);
    // Packet4us
    VERIFY_NEON_CAST(Packet4us, Packet2f);
    VERIFY_NEON_CAST(Packet4us, Packet2i);
    VERIFY_NEON_CAST(Packet4us, Packet2ui);
    VERIFY_NEON_CAST(Packet4us, Packet4s);
    VERIFY_NEON_CAST(Packet4us, Packet8c);
    VERIFY_NEON_CAST(Packet4us, Packet8uc);
    // Packet8c
    VERIFY_NEON_CAST(Packet8c, Packet2f);
    VERIFY_NEON_CAST(Packet8c, Packet2i);
    VERIFY_NEON_CAST(Packet8c, Packet2ui);
    VERIFY_NEON_CAST(Packet8c, Packet4s);
    VERIFY_NEON_CAST(Packet8c, Packet4us);
    VERIFY_NEON_CAST(Packet8c, Packet8uc);
    // Packet8s
    VERIFY_NEON_CAST(Packet8s, Packet16c);
    VERIFY_NEON_CAST(Packet8s, Packet16uc);
    VERIFY_NEON_CAST(Packet8s, Packet2d);
    VERIFY_NEON_CAST(Packet8s, Packet2l);
    VERIFY_NEON_CAST(Packet8s, Packet2ul);
    VERIFY_NEON_CAST(Packet8s, Packet4f);
    VERIFY_NEON_CAST(Packet8s, Packet4i);
    VERIFY_NEON_CAST(Packet8s, Packet4ui);
    VERIFY_NEON_CAST(Packet8s, Packet8us);
    // Packet8uc
    VERIFY_NEON_CAST(Packet8uc, Packet2f);
    VERIFY_NEON_CAST(Packet8uc, Packet2i);
    VERIFY_NEON_CAST(Packet8uc, Packet2ui);
    VERIFY_NEON_CAST(Packet8uc, Packet4s);
    VERIFY_NEON_CAST(Packet8uc, Packet4us);
    VERIFY_NEON_CAST(Packet8uc, Packet8c);
    // Packet8us
    VERIFY_NEON_CAST(Packet8us, Packet16c);
    VERIFY_NEON_CAST(Packet8us, Packet16uc);
    VERIFY_NEON_CAST(Packet8us, Packet2d);
    VERIFY_NEON_CAST(Packet8us, Packet2l);
    VERIFY_NEON_CAST(Packet8us, Packet2ul);
    VERIFY_NEON_CAST(Packet8us, Packet4f);
    VERIFY_NEON_CAST(Packet8us, Packet4i);
    VERIFY_NEON_CAST(Packet8us, Packet4ui);
    VERIFY_NEON_CAST(Packet8us, Packet8s);
}
#undef VERIFY_NEON_CAST

// [VERIFICATION] Run after the other suites. Additional draws can affect the next repeat.
// Keep the original mask, scalar reference, and half-reduction checks.
// Bound signed inputs so subtraction and half sums stay representable.
template<class Packet, bool Reduce, bool Difference>
static void packet_selection_and_difference() {
  using Scalar = typename internal::unpacket_traits<Packet>::type;
  using PacketTraits = internal::packet_traits<Scalar>;
  constexpr int PacketSize = internal::unpacket_traits<Packet>::size;
  EIGEN_ALIGN_MAX Scalar data1[4 * PacketSize];
  EIGEN_ALIGN_MAX Scalar data2[4 * PacketSize];
  EIGEN_ALIGN_MAX Scalar ref[4 * PacketSize];
  for (int i = 0; i < 4 * PacketSize; ++i)
    data1[i] = internal::random<Scalar>() / Scalar(4);
  if constexpr (Reduce) {
    static_assert(PacketSize > 4);
#line 521 "upstream/test/packetmath.cpp"
  if (!internal::is_same<Packet, typename internal::unpacket_traits<Packet>::half>::value) {
    int HalfPacketSize = PacketSize > 4 ? PacketSize / 2 : PacketSize;
    for (int i = 0; i < HalfPacketSize; ++i) ref[i] = Scalar(0);
    for (int i = 0; i < PacketSize; ++i) ref[i % HalfPacketSize] += data1[i];
    internal::pstore(data2, internal::predux_half_dowto4(internal::pload<Packet>(data1)));
    VERIFY(test::areApprox(ref, data2, HalfPacketSize) && "internal::predux_half_dowto4");
  }
  }
  if constexpr (Difference) {
    static_assert(PacketTraits::HasAbsDiff);
#line 1033 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasAbsDiff, REF_ABS_DIFF, internal::pabsdiff);
  }
  if constexpr (std::is_same_v<Packet, internal::Packet2f>) {
#line 467 "upstream/test/packetmath.cpp"
  if (PacketTraits::HasNegate) CHECK_CWISE1(internal::negate, internal::pnegate);
  }
#line 586 "upstream/test/packetmath.cpp"
  {
    for (int i = 0; i < PacketSize; ++i) {
      // "if" mask
      unsigned char v = internal::random<bool>() ? 0xff : 0;
      char* bytes = (char*)(data1 + i);
      for (int k = 0; k < int(sizeof(Scalar)); ++k) {
        bytes[k] = v;
      }
      // "then" packet
      data1[i + PacketSize] = internal::random<Scalar>();
      // "else" packet
      data1[i + 2 * PacketSize] = internal::random<Scalar>();
    }
    CHECK_CWISE3_IF(true, internal::pselect, internal::pselect);
  }
}

// [VERIFICATION] Packet4c and Packet4uc have load/store and absdiff but
// no dedicated mask select. Keep the original notcomplex comparison only.
template<class Packet>
static void narrow_difference() {
  using Scalar = typename internal::unpacket_traits<Packet>::type;
  using PacketTraits = internal::packet_traits<Scalar>;
  constexpr int PacketSize = internal::unpacket_traits<Packet>::size;
  EIGEN_ALIGN_MAX Scalar data1[4 * PacketSize];
  EIGEN_ALIGN_MAX Scalar data2[4 * PacketSize];
  EIGEN_ALIGN_MAX Scalar ref[4 * PacketSize];
  for (int i = 0; i < 4 * PacketSize; ++i)
    data1[i] = internal::random<Scalar>() / Scalar(4);
#line 1033 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasAbsDiff, REF_ABS_DIFF, internal::pabsdiff);
}

#line 49 "upstream/test/packetmath.cpp"
template <typename T>
inline T REF_FREXP(const T& x, T& exp) {
  int iexp;
  EIGEN_USING_STD(frexp)
  const T out = static_cast<T>(frexp(x, &iexp));
  exp = static_cast<T>(iexp);
  return out;
}

template <typename T>
inline T REF_LDEXP(const T& x, const T& exp) {
  EIGEN_USING_STD(ldexp)
  return static_cast<T>(ldexp(x, static_cast<int>(exp)));
}

// [VERIFICATION] The original real-packet checks selected for ARM64.
template<class Scalar, class Packet>
static void packet_real_functions() {
#line 630 "upstream/test/packetmath.cpp"
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;

  const int size = PacketSize * 4;
  EIGEN_ALIGN_MAX Scalar data1[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar data2[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar ref[PacketSize * 4];

  for (int i = 0; i < size; ++i) {
    data1[i] = Scalar(internal::random<double>(0, 1) * std::pow(10., internal::random<double>(-6, 6)));
    data2[i] = Scalar(internal::random<double>(0, 1) * std::pow(10., internal::random<double>(-6, 6)));
  }

  if (internal::random<float>(0, 1) < 0.1f) data1[internal::random<int>(0, PacketSize)] = Scalar(0);

  CHECK_CWISE1_IF(PacketTraits::HasLog, std::log, internal::plog);
#line 649 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
    data2[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
  }
  CHECK_CWISE1_IF(PacketTraits::HasSin, std::sin, internal::psin);
  CHECK_CWISE1_IF(PacketTraits::HasCos, std::cos, internal::pcos);
#line 713 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = Scalar(internal::random<double>(-87, 88));
    data2[i] = Scalar(internal::random<double>(-87, 88));
  }
  CHECK_CWISE1_IF(PacketTraits::HasExp, std::exp, internal::pexp);

  CHECK_CWISE1_BYREF1_IF(PacketTraits::HasExp, REF_FREXP, internal::pfrexp);
  if (PacketTraits::HasExp) {
    // Check denormals:
    for (int j=0; j<3; ++j) {
      data1[0] = Scalar(std::ldexp(1, NumTraits<Scalar>::min_exponent()-j));
      CHECK_CWISE1_BYREF1_IF(PacketTraits::HasExp, REF_FREXP, internal::pfrexp);
      data1[0] = -data1[0];
      CHECK_CWISE1_BYREF1_IF(PacketTraits::HasExp, REF_FREXP, internal::pfrexp);
    }

    // zero
    data1[0] = Scalar(0);
    CHECK_CWISE1_BYREF1_IF(PacketTraits::HasExp, REF_FREXP, internal::pfrexp);

    // inf and NaN only compare output fraction, not exponent.
    test::packet_helper<PacketTraits::HasExp,Packet> h;
    Packet pout;
    Scalar sout;
    Scalar special[] = { NumTraits<Scalar>::infinity(),
                        -NumTraits<Scalar>::infinity(),
                         NumTraits<Scalar>::quiet_NaN()};
    for (int i=0; i<3; ++i) {
      data1[0] = special[i];
      ref[0] = Scalar(REF_FREXP(data1[0], ref[PacketSize]));
      h.store(data2, internal::pfrexp(h.load(data1), h.forward_reference(pout, sout)));
      VERIFY(test::areApprox(ref, data2, 1) && "internal::pfrexp");
    }
  }

  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(internal::random<double>(-1, 1));
    data2[i] = Scalar(internal::random<double>(-1, 1));
  }
  for (int i = 0; i < PacketSize; ++i) {
    data1[i+PacketSize] = Scalar(internal::random<int>(-4, 4));
    data2[i+PacketSize] = Scalar(internal::random<double>(-4, 4));
  }
  CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
  if (PacketTraits::HasExp) {
    data1[0] = Scalar(-1);
    // underflow to zero
    data1[PacketSize] = Scalar(NumTraits<Scalar>::min_exponent()-55);
    CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
    // overflow to inf
    data1[PacketSize] = Scalar(NumTraits<Scalar>::max_exponent()+10);
    CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
    // NaN stays NaN
    data1[0] = NumTraits<Scalar>::quiet_NaN();
    CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
    VERIFY((numext::isnan)(data2[0]));
    // inf stays inf
    data1[0] = NumTraits<Scalar>::infinity();
    data1[PacketSize] = Scalar(NumTraits<Scalar>::min_exponent()-10);
    CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
    // zero stays zero
    data1[0] = Scalar(0);
    data1[PacketSize] = Scalar(NumTraits<Scalar>::max_exponent()+10);
    CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
    // Small number big exponent.
    data1[0] = Scalar(std::ldexp(Scalar(1.0), NumTraits<Scalar>::min_exponent()-1));
    data1[PacketSize] = Scalar(-NumTraits<Scalar>::min_exponent()
                               +NumTraits<Scalar>::max_exponent());
    CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
    // Big number small exponent.
    data1[0] = Scalar(std::ldexp(Scalar(1.0), NumTraits<Scalar>::max_exponent()-1));
    data1[PacketSize] = Scalar(+NumTraits<Scalar>::min_exponent()
                               -NumTraits<Scalar>::max_exponent());
    CHECK_CWISE2_IF(PacketTraits::HasExp, REF_LDEXP, internal::pldexp);
  }

  for (int i = 0; i < size; ++i) {
    data1[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-6, 6)));
    data2[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-6, 6)));
  }
  data1[0] = Scalar(1e-20);
  CHECK_CWISE1_IF(PacketTraits::HasTanh, std::tanh, internal::ptanh);
}


// [VERIFICATION] Additional packet widths from test/packetmath.cpp.
// Keep the original default-width input and scatter tests. Only the smaller
// packets need a second run of those checks.
template<class Packet>
static void integer_width_cases() {
  using Scalar = typename internal::unpacket_traits<Packet>::type;
  static_assert(std::is_integral_v<Scalar>);
  constexpr bool smaller = !std::is_same_v<Packet, typename internal::packet_traits<Scalar>::type>;
#line 393 "upstream/test/packetmath.cpp"
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  typedef typename NumTraits<Scalar>::Real RealScalar;
#line 401 "upstream/test/packetmath.cpp"
  const int max_size = PacketSize > 4 ? PacketSize : 4;
  const int size = PacketSize * max_size;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
  EIGEN_ALIGN_MAX Scalar data3[size];
  EIGEN_ALIGN_MAX Scalar ref[size];
  RealScalar refvalue = RealScalar(0);
#line 412 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>() / RealScalar(PacketSize);
    data2[i] = internal::random<Scalar>() / RealScalar(PacketSize);
  }
  if constexpr (smaller) {
#line 418 "upstream/test/packetmath.cpp"
  internal::pstore(data2, internal::pload<Packet>(data1));
  VERIFY(test::areApprox(data1, data2, PacketSize) && "aligned load/store");

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstore(data2, internal::ploadu<Packet>(data1 + offset));
    VERIFY(test::areApprox(data1 + offset, data2, PacketSize) && "internal::ploadu");
  }

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstoreu(data2 + offset, internal::pload<Packet>(data1));
    VERIFY(test::areApprox(data1, data2 + offset, PacketSize) && "internal::pstoreu");
  }
#line 462 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasAdd, REF_ADD, internal::padd);
  CHECK_CWISE2_IF(PacketTraits::HasSub, REF_SUB, internal::psub);
    packetmath_scatter_gather<Scalar, Packet>();
  }
  if constexpr (std::is_signed_v<Scalar>) {
#line 467 "upstream/test/packetmath.cpp"
  if (PacketTraits::HasNegate) CHECK_CWISE1(internal::negate, internal::pnegate);
#line 1032 "upstream/test/packetmath.cpp"
  CHECK_CWISE1(numext::abs, internal::pabs);
  }
#line 470 "upstream/test/packetmath.cpp"
  for (int offset = 0; offset < 3; ++offset) {
    for (int i = 0; i < PacketSize; ++i) ref[i] = data1[offset];
    internal::pstore(data2, internal::pset1<Packet>(data1[offset]));
    VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::pset1");
  }
#line 496 "upstream/test/packetmath.cpp"
  VERIFY(internal::isApprox(data1[0], internal::pfirst(internal::pload<Packet>(data1))) && "internal::pfirst");

  if (PacketSize > 1) {
    // apply different offsets to check that ploaddup is robust to unaligned inputs
    for (int offset = 0; offset < 4; ++offset) {
      for (int i = 0; i < PacketSize / 2; ++i) ref[2 * i + 0] = ref[2 * i + 1] = data1[offset + i];
      internal::pstore(data2, internal::ploaddup<Packet>(data1 + offset));
      VERIFY(test::areApprox(ref, data2, PacketSize) && "ploaddup");
    }
  }
  // [VERIFICATION] Use only widths with an implemented four-way load.
  if constexpr (PacketSize >= 4 && !(sizeof(Scalar) == 2 && PacketSize == 4)) {
#line 507 "upstream/test/packetmath.cpp"
  if (PacketSize > 2) {
    // apply different offsets to check that ploadquad is robust to unaligned inputs
    for (int offset = 0; offset < 4; ++offset) {
      for (int i = 0; i < PacketSize / 4; ++i)
        ref[4 * i + 0] = ref[4 * i + 1] = ref[4 * i + 2] = ref[4 * i + 3] = data1[offset + i];
      internal::pstore(data2, internal::ploadquad<Packet>(data1 + offset));
      VERIFY(test::areApprox(ref, data2, PacketSize) && "ploadquad");
    }
  }
  }
#line 517 "upstream/test/packetmath.cpp"
  ref[0] = Scalar(0);
  for (int i = 0; i < PacketSize; ++i) ref[0] += data1[i];
  VERIFY(test::isApproxAbs(ref[0], internal::predux(internal::pload<Packet>(data1)), refvalue) && "internal::predux");
#line 533 "upstream/test/packetmath.cpp"
  for (int i = 0; i < PacketSize; ++i) ref[i] = data1[PacketSize - i - 1];
  internal::pstore(data2, internal::preverse(internal::pload<Packet>(data1)));
  VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::preverse");

  internal::PacketBlock<Packet> kernel;
  for (int i = 0; i < PacketSize; ++i) {
    kernel.packet[i] = internal::pload<Packet>(data1 + i * PacketSize);
  }
  ptranspose(kernel);
  for (int i = 0; i < PacketSize; ++i) {
    internal::pstore(data2, kernel.packet[i]);
    for (int j = 0; j < PacketSize; ++j) {
      VERIFY(test::isApproxAbs(data2[j], data1[i + j * PacketSize], refvalue) && "ptranspose");
    }
  }

  if constexpr (PacketSize > 4) {
#line 551 "upstream/test/packetmath.cpp"
    internal::PacketBlock<Packet, PacketSize%4==0?4:PacketSize> kernel2;
    for (int i = 0; i < 4; ++i) {
      kernel2.packet[i] = internal::pload<Packet>(data1 + i * PacketSize);
    }
    ptranspose(kernel2);
    int data_counter = 0;
    for (int i = 0; i < PacketSize; ++i) {
      for (int j = 0; j < 4; ++j) {
        data2[data_counter++] = data1[j*PacketSize + i];
      }
    }
    for (int i = 0; i < 4; ++i) {
      internal::pstore(data3, kernel2.packet[i]);
      for (int j = 0; j < PacketSize; ++j) {
        VERIFY(test::isApproxAbs(data3[j], data2[i*PacketSize + j], refvalue) && "ptranspose");
      }
    }
  }
#line 1027 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasMin, (std::min), internal::pmin);
  CHECK_CWISE2_IF(PacketTraits::HasMax, (std::max), internal::pmax);
#line 1035 "upstream/test/packetmath.cpp"
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmin(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_min(internal::pload<Packet>(data1))) && "internal::predux_min");
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmax(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_max(internal::pload<Packet>(data1))) && "internal::predux_max");

  for (int i = 0; i < PacketSize; ++i) ref[i] = data1[0] + Scalar(i);
  internal::pstore(data2, internal::plset<Packet>(data1[0]));
  VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::plset");

  // [VERIFICATION] Bound both the scalar reference and the NEON product.
  // The original unrestricted signed inputs may overflow before comparison.
  for (int i = 0; i < 2 * PacketSize; ++i)
    data1[i] = Scalar(internal::random<int>(std::is_signed_v<Scalar> ? -9 : 0, 9));
#line 464 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasMul, REF_MUL, internal::pmul);
  // Keep all partial products representable even for sixteen 8-bit lanes.
  for (int i = 0; i < PacketSize; ++i)
    data1[i] = Scalar(std::is_signed_v<Scalar> && internal::random<bool>() ? -1 : 1);
  data1[internal::random<int>(0, PacketSize - 1)] = Scalar(internal::random<int>(2, 9));
#line 529 "upstream/test/packetmath.cpp"
  ref[0] = Scalar(1);
  for (int i = 0; i < PacketSize; ++i) ref[0] = REF_MUL(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_mul(internal::pload<Packet>(data1))) && "internal::predux_mul");

  // [VERIFICATION] Integers have no NaN or negative-zero variants.
#line 255 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>();
  }
  CHECK_CWISE1(internal::ptrue, internal::ptrue);
  CHECK_CWISE2_IF(true, internal::pandnot, internal::pandnot);
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(i);
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }

  CHECK_CWISE2_IF(true, internal::pcmp_eq, internal::pcmp_eq);
#line 320 "upstream/test/packetmath.cpp"
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = internal::random<Scalar>();
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }

  CHECK_CWISE2_IF(true, internal::pcmp_le, internal::pcmp_le);
  CHECK_CWISE2_IF(true, internal::pcmp_lt, internal::pcmp_lt);
#line 602 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>();
  }
  CHECK_CWISE1(internal::pzero, internal::pzero);
  CHECK_CWISE2_IF(true, internal::por, internal::por);
  CHECK_CWISE2_IF(true, internal::pxor, internal::pxor);
  CHECK_CWISE2_IF(true, internal::pand, internal::pand);
  if constexpr (std::is_unsigned_v<Scalar> && sizeof(Scalar) <= 4) {
#line 614 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = numext::abs(internal::random<Scalar>());
  }
  CHECK_CWISE1_IF(PacketTraits::HasSqrt, numext::sqrt, internal::psqrt);
  }
}

// [VERIFICATION] Reuse the original mask and arithmetic tests with the
// two-lane float type. Avoid repeating the full rounding-boundary sweep.
template<typename Scalar, typename Packet>
static void small_real_cases() {
  packetmath<Scalar, Packet>();
  packetmath_boolean_mask_ops_real<Scalar, Packet>();
  packetmath_boolean_mask_ops_notcomplex<Scalar, Packet>();
#line 630 "upstream/test/packetmath.cpp"
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;

  const int size = PacketSize * 4;
  EIGEN_ALIGN_MAX Scalar data1[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar data2[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar ref[PacketSize * 4];
#line 649 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
    data2[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
  }
#line 658 "upstream/test/packetmath.cpp"
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasCeil, numext::ceil, internal::pceil);
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasFloor, numext::floor, internal::pfloor);
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasRint, numext::rint, internal::print);
#line 1027 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasMin, (std::min), internal::pmin);
  CHECK_CWISE2_IF(PacketTraits::HasMax, (std::max), internal::pmax);
#line 1035 "upstream/test/packetmath.cpp"
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmin(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_min(internal::pload<Packet>(data1))) && "internal::predux_min");
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmax(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_max(internal::pload<Packet>(data1))) && "internal::predux_max");

  for (int i = 0; i < PacketSize; ++i) ref[i] = data1[0] + Scalar(i);
  internal::pstore(data2, internal::plset<Packet>(data1[0]));
  VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::plset");
}

// [VERIFICATION] Complex and bfloat16 packet checks with the original
// scalar references. A one-lane packet skips the duplicate-load test.
template<typename Scalar, typename Packet>
static void extra_packet_cases() {
#line 393 "upstream/test/packetmath.cpp"
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;
  typedef typename NumTraits<Scalar>::Real RealScalar;
#line 401 "upstream/test/packetmath.cpp"
  const int max_size = PacketSize > 4 ? PacketSize : 4;
  const int size = PacketSize * max_size;
  EIGEN_ALIGN_MAX Scalar data1[size];
  EIGEN_ALIGN_MAX Scalar data2[size];
  EIGEN_ALIGN_MAX Scalar data3[size];
  EIGEN_ALIGN_MAX Scalar ref[size];
  RealScalar refvalue = RealScalar(0);
#line 412 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>() / RealScalar(PacketSize);
    data2[i] = internal::random<Scalar>() / RealScalar(PacketSize);
    refvalue = (std::max)(refvalue, numext::abs(data1[i]));
  }

  internal::pstore(data2, internal::pload<Packet>(data1));
  VERIFY(test::areApprox(data1, data2, PacketSize) && "aligned load/store");

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstore(data2, internal::ploadu<Packet>(data1 + offset));
    VERIFY(test::areApprox(data1 + offset, data2, PacketSize) && "internal::ploadu");
  }

  for (int offset = 0; offset < PacketSize; ++offset) {
    internal::pstoreu(data2 + offset, internal::pload<Packet>(data1));
    VERIFY(test::areApprox(data1, data2 + offset, PacketSize) && "internal::pstoreu");
  }
#line 462 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasAdd, REF_ADD, internal::padd);
  CHECK_CWISE2_IF(PacketTraits::HasSub, REF_SUB, internal::psub);
  CHECK_CWISE2_IF(PacketTraits::HasMul, REF_MUL, internal::pmul);
  CHECK_CWISE2_IF(PacketTraits::HasDiv, REF_DIV, internal::pdiv);

  if (PacketTraits::HasNegate) CHECK_CWISE1(internal::negate, internal::pnegate);
  CHECK_CWISE1(numext::conj, internal::pconj);
#line 470 "upstream/test/packetmath.cpp"
  for (int offset = 0; offset < 3; ++offset) {
    for (int i = 0; i < PacketSize; ++i) ref[i] = data1[offset];
    internal::pstore(data2, internal::pset1<Packet>(data1[offset]));
    VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::pset1");
  }
#line 496 "upstream/test/packetmath.cpp"
  VERIFY(internal::isApprox(data1[0], internal::pfirst(internal::pload<Packet>(data1))) && "internal::pfirst");
  if constexpr (PacketSize > 1) {
#line 499 "upstream/test/packetmath.cpp"
    // apply different offsets to check that ploaddup is robust to unaligned inputs
    for (int offset = 0; offset < 4; ++offset) {
      for (int i = 0; i < PacketSize / 2; ++i) ref[2 * i + 0] = ref[2 * i + 1] = data1[offset + i];
      internal::pstore(data2, internal::ploaddup<Packet>(data1 + offset));
      VERIFY(test::areApprox(ref, data2, PacketSize) && "ploaddup");
    }
  }
#line 529 "upstream/test/packetmath.cpp"
  ref[0] = Scalar(1);
  for (int i = 0; i < PacketSize; ++i) ref[0] = REF_MUL(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_mul(internal::pload<Packet>(data1))) && "internal::predux_mul");

  for (int i = 0; i < PacketSize; ++i) ref[i] = data1[PacketSize - i - 1];
  internal::pstore(data2, internal::preverse(internal::pload<Packet>(data1)));
  VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::preverse");
  if constexpr (std::is_same_v<Scalar, bfloat16>) {
#line 517 "upstream/test/packetmath.cpp"
  ref[0] = Scalar(0);
  for (int i = 0; i < PacketSize; ++i) ref[0] += data1[i];
  VERIFY(test::isApproxAbs(ref[0], internal::predux(internal::pload<Packet>(data1)), refvalue) && "internal::predux");
#line 537 "upstream/test/packetmath.cpp"
  internal::PacketBlock<Packet> kernel;
  for (int i = 0; i < PacketSize; ++i) {
    kernel.packet[i] = internal::pload<Packet>(data1 + i * PacketSize);
  }
  ptranspose(kernel);
  for (int i = 0; i < PacketSize; ++i) {
    internal::pstore(data2, kernel.packet[i]);
    for (int j = 0; j < PacketSize; ++j) {
      VERIFY(test::isApproxAbs(data2[j], data1[i + j * PacketSize], refvalue) && "ptranspose");
    }
  }
#line 1027 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasMin, (std::min), internal::pmin);
  CHECK_CWISE2_IF(PacketTraits::HasMax, (std::max), internal::pmax);
#line 1032 "upstream/test/packetmath.cpp"
  CHECK_CWISE1(numext::abs, internal::pabs);
#line 1035 "upstream/test/packetmath.cpp"
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmin(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_min(internal::pload<Packet>(data1))) && "internal::predux_min");
  ref[0] = data1[0];
  for (int i = 0; i < PacketSize; ++i) ref[0] = internal::pmax(ref[0], data1[i]);
  VERIFY(internal::isApprox(ref[0], internal::predux_max(internal::pload<Packet>(data1))) && "internal::predux_max");

  for (int i = 0; i < PacketSize; ++i) ref[i] = data1[0] + Scalar(i);
  internal::pstore(data2, internal::plset<Packet>(data1[0]));
  VERIFY(test::areApprox(ref, data2, PacketSize) && "internal::plset");
#line 649 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
    data2[i] = Scalar(internal::random<double>(-1, 1) * std::pow(10., internal::random<double>(-3, 3)));
  }
#line 658 "upstream/test/packetmath.cpp"
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasCeil, numext::ceil, internal::pceil);
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasFloor, numext::floor, internal::pfloor);
  CHECK_CWISE1_EXACT_IF(PacketTraits::HasRint, numext::rint, internal::print);
    packetmath_boolean_mask_ops_real<Scalar, Packet>();
    packetmath_boolean_mask_ops_notcomplex<Scalar, Packet>();
  }
#line 602 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>();
  }
  CHECK_CWISE1(internal::pzero, internal::pzero);
  // [VERIFICATION] Reuse the bytewise oracle already used for real packets.
#line 606 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(true, test::reference_or, internal::por);
  CHECK_CWISE2_IF(true, test::reference_xor, internal::pxor);
  CHECK_CWISE2_IF(true, test::reference_and, internal::pand);
#line 255 "upstream/test/packetmath.cpp"
  for (int i = 0; i < size; ++i) {
    data1[i] = internal::random<Scalar>();
  }
  CHECK_CWISE1(internal::ptrue, internal::ptrue);
  CHECK_CWISE2_IF(true, internal::pandnot, internal::pandnot);
  for (int i = 0; i < PacketSize; ++i) {
    data1[i] = Scalar(i);
    data1[i + PacketSize] = internal::random<bool>() ? data1[i] : Scalar(0);
  }

  CHECK_CWISE2_IF(true, internal::pcmp_eq, internal::pcmp_eq);
  packetmath_scatter_gather<Scalar, Packet>();
}

// [VERIFICATION] Use the scalar references from packetmath.cpp for PropagateNumbers.
#line 999 "upstream/test/packetmath.cpp"
template <typename Scalar>
Scalar propagate_number_max(const Scalar& a, const Scalar& b) {
  if ((numext::isnan)(a)) return b;
  if ((numext::isnan)(b)) return a;
  return (numext::maxi)(a,b);
}

template <typename Scalar>
Scalar propagate_number_min(const Scalar& a, const Scalar& b) {
  if ((numext::isnan)(a)) return b;
  if ((numext::isnan)(b)) return a;
  return (numext::mini)(a,b);
}

template <typename Scalar, typename Packet>
void packetmath_numeric_minmax() {
  typedef internal::packet_traits<Scalar> PacketTraits;
  const int PacketSize = internal::unpacket_traits<Packet>::size;

  EIGEN_ALIGN_MAX Scalar data1[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar data2[PacketSize * 4];
  EIGEN_ALIGN_MAX Scalar ref[PacketSize * 4];

  Array<Scalar, Dynamic, 1>::Map(data1, PacketSize * 4).setRandom();

  if constexpr (std::is_same_v<Scalar, bfloat16>) {
#line 1033 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasAbsDiff, REF_ABS_DIFF, internal::pabsdiff);
  }

  // [VERIFICATION] Keep the random pair, then place one NaN on each
  // operand in different lanes. Each lane still has one numeric value.
  static_assert(PacketSize >= 2, "two distinct lanes required");
  for (int pass = 0; pass < 2; ++pass) {
    if (pass == 1) {
      data1[0] = NumTraits<Scalar>::quiet_NaN();
      data1[PacketSize + 1] = NumTraits<Scalar>::quiet_NaN();
    }
#line 1030 "upstream/test/packetmath.cpp"
  CHECK_CWISE2_IF(PacketTraits::HasMin, propagate_number_min, internal::pmin<PropagateNumbers>);
  CHECK_CWISE2_IF(PacketTraits::HasMax, propagate_number_max, internal::pmax<PropagateNumbers>);
  }

  if constexpr (std::is_same_v<Scalar, bfloat16>) {
#line 586 "upstream/test/packetmath.cpp"
  {
    for (int i = 0; i < PacketSize; ++i) {
      // "if" mask
      unsigned char v = internal::random<bool>() ? 0xff : 0;
      char* bytes = (char*)(data1 + i);
      for (int k = 0; k < int(sizeof(Scalar)); ++k) {
        bytes[k] = v;
      }
      // "then" packet
      data1[i + PacketSize] = internal::random<Scalar>();
      // "else" packet
      data1[i + 2 * PacketSize] = internal::random<Scalar>();
    }
    CHECK_CWISE3_IF(true, internal::pselect, internal::pselect);
  }
  }
}

// [VERIFICATION] Use the original array_integer shift comparisons
// (array_cwise.cpp 653-661) at the NEON packet boundary. The left
// operand is bounded. The right operand includes unsigned high bits.
// Compare every lane with scalar shifts, including unsigned logical >>.
template<class Packet, bool Logical = false>
static void integer_shifts() {
    using S = typename internal::unpacket_traits<Packet>::type;
    using U = std::make_unsigned_t<S>;
    constexpr int lanes = internal::unpacket_traits<Packet>::size;
    EIGEN_ALIGN_MAX S data[lanes], result[lanes];
    for (int i = 0; i < lanes; ++i)
        data[i] = S((i + eigen_test::repeat) % 31);
    if constexpr (!Logical) {
        Packet x = internal::pload<Packet>(data);
        internal::pstore(result, internal::plogical_shift_left<2>(x));
        for (int i = 0; i < lanes; ++i) {
#line 654 "upstream/test/array_cwise.cpp"
            VERIFY_IS_EQUAL(+result[i], +(S(data[i] << 2)));
        }
    }
    for (int i = 0; i < lanes; ++i) {
        if constexpr (std::is_unsigned_v<S>)
            data[i] = S((std::numeric_limits<S>::max)() - i - eigen_test::repeat);
        else
            data[i] = S(-4 * (i + int(eigen_test::repeat)));
    }
    Packet x = internal::pload<Packet>(data);
    if constexpr (Logical) {
        internal::pstore(result, internal::plogical_shift_right<2>(x));
        for (int i = 0; i < lanes; ++i) {
#line 659 "upstream/test/array_cwise.cpp"
            VERIFY_IS_EQUAL(+U(result[i]), +(U(U(data[i]) >> 2)));
        }
    } else {
        internal::pstore(result, internal::parithmetic_shift_right<2>(x));
        for (int i = 0; i < lanes; ++i) {
#line 659 "upstream/test/array_cwise.cpp"
            VERIFY_IS_EQUAL(+result[i], +(S(data[i] >> 2)));
        }
    }
}

// [VERIFICATION] Apply the packetmath comparisons to one-lane
// product templates. Fixed finite inputs avoid crossing log/sqrt domains.
// Scalar references do not invoke the packet under test.
template<class T>
static void scalar_packets() {
    const T x = T(eigen_test::repeat) / T(16);
    const T y = T(0.75);
    const T a[] = {x, y, -x, -y};
    T out[4] = {};
    internal::Selector<1> mask;
    mask.select[0] = eigen_test::repeat % 2;
    int exponent = 0;
    const T fraction = std::frexp(x, &exponent);
    T exp_out = 0;
    const T fraction_out = internal::pfrexp(x, exp_out);
    internal::pscatter<T, T>(out, x, 3);
#line 463 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::psub(x,y), x-y);
#line 467 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::pnegate(x), -x);
#line 503 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::ploaddup<T>(a), x);
#line 513 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::ploadquad<T>(a), x);
#line 531 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::predux_mul(x), x);
#line 582 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::pblend(mask,x,y), mask.select[0] ? x : y);
#line 1033 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::pabsdiff(x,y), std::abs(x-y));
#line 1037 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::predux_min(x), x);
#line 1040 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::predux_max(x), x);
#line 1244 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL((internal::pgather<T,T>(a, 3)), x);
#line 756 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::pldexp(x, T(-3)), std::ldexp(x, -3));
#line 1232 "upstream/test/packetmath.cpp"
    VERIFY(out[0] == x && out[1] == 0 && out[2] == 0 && out[3] == 0);
#line 719 "upstream/test/packetmath.cpp"
    VERIFY(fraction_out == fraction && exp_out == T(exponent));
#line 617 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::psqrt(x), std::sqrt(x));
#line 618 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::prsqrt(x), T(1) / std::sqrt(x));
#line 645 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::plog(x), std::log(x));
#line 653 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::psin(x), std::sin(x));
#line 654 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pcos(x), std::cos(x));
#line 655 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::ptan(x), std::tan(x));
#line 657 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pround(x), std::round(x));
#line 658 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pceil(x), std::ceil(x));
#line 659 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pfloor(x), std::floor(x));
#line 660 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::print(x), std::rint(x));
#line 710 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pasin(x), std::asin(x));
#line 711 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pacos(x), std::acos(x));
#line 717 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pexp(x), std::exp(x));
#line 794 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::ptanh(x), std::tanh(x));
#line 853 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::plog1p(x), std::log1p(x));
#line 856 "upstream/test/packetmath.cpp"
    VERIFY_IS_APPROX(internal::pexpm1(x), std::expm1(x));
}

// [VERIFICATION] Use both masks with opposing boolean arguments.
static void boolean_packets() {
    const bool x = (eigen_test::repeat % 2) != 0;
#line 467 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::pnegate(x), !x);
#line 599 "upstream/test/packetmath.cpp"
    VERIFY_IS_EQUAL(internal::pselect(x, false, true), !x);
}

// [VERIFICATION] Retain upstream complex conjugation combinations.
// Use finite deterministic values, without consuming existing random inputs.
#line 1113 "upstream/test/packetmath.cpp"
template <typename Scalar, typename Packet, bool ConjLhs, bool ConjRhs>
void test_conj_helper(Scalar* data1, Scalar* data2, Scalar* ref, Scalar* pval) {
  const int PacketSize = internal::unpacket_traits<Packet>::size;

  internal::conj_if<ConjLhs> cj0;
  internal::conj_if<ConjRhs> cj1;
  internal::conj_helper<Scalar, Scalar, ConjLhs, ConjRhs> cj;
  internal::conj_helper<Packet, Packet, ConjLhs, ConjRhs> pcj;

  for (int i = 0; i < PacketSize; ++i) {
    ref[i] = cj0(data1[i]) * cj1(data2[i]);
    VERIFY(internal::isApprox(ref[i], cj.pmul(data1[i], data2[i])) && "conj_helper pmul");
  }
  internal::pstore(pval, pcj.pmul(internal::pload<Packet>(data1), internal::pload<Packet>(data2)));
  VERIFY(test::areApprox(ref, pval, PacketSize) && "conj_helper pmul");

  for (int i = 0; i < PacketSize; ++i) {
    Scalar tmp = ref[i];
    ref[i] += cj0(data1[i]) * cj1(data2[i]);
    VERIFY(internal::isApprox(ref[i], cj.pmadd(data1[i], data2[i], tmp)) && "conj_helper pmadd");
  }
  internal::pstore(
      pval, pcj.pmadd(internal::pload<Packet>(data1), internal::pload<Packet>(data2), internal::pload<Packet>(pval)));
  VERIFY(test::areApprox(ref, pval, PacketSize) && "conj_helper pmadd");
}

template<class Scalar, class Packet>
static void complex_packet_values() {
    constexpr int PacketSize = internal::unpacket_traits<Packet>::size;
    EIGEN_ALIGN_MAX Scalar data1[PacketSize], data2[PacketSize], ref[PacketSize], pval[PacketSize];
    for (int i = 0; i < PacketSize; ++i) {
        data1[i] = Scalar(int(eigen_test::repeat) - 5, i == 0 ? -2 : 3);
        data2[i] = Scalar(i + 1, int(eigen_test::repeat) - 3);
    }
#line 1156 "upstream/test/packetmath.cpp"
  test_conj_helper<Scalar, Packet, false, false>(data1, data2, ref, pval);
  test_conj_helper<Scalar, Packet, false, true>(data1, data2, ref, pval);
  test_conj_helper<Scalar, Packet, true, false>(data1, data2, ref, pval);
  test_conj_helper<Scalar, Packet, true, true>(data1, data2, ref, pval);

  // Test pcplxflip.
  {
    for (int i = 0; i < PacketSize; ++i) ref[i] = Scalar(std::imag(data1[i]), std::real(data1[i]));
    internal::pstore(pval, internal::pcplxflip(internal::pload<Packet>(data1)));
    VERIFY(test::areApprox(ref, pval, PacketSize) && "pcplxflip");
  }

    // Explicit one-lane specialization of the duplicate-load check.
    for (int i = 0; i < PacketSize; ++i) ref[i] = data1[i / 2];
    internal::pstore(pval, internal::ploaddup<Packet>(data1));
#line 503 "upstream/test/packetmath.cpp"
    VERIFY(test::areApprox(ref, pval, PacketSize));
    for (int i = 0; i < PacketSize; ++i) ref[i] = std::sqrt(data1[i]);
    internal::pstore(pval, internal::psqrt(internal::pload<Packet>(data1)));
#line 1172 "upstream/test/packetmath.cpp"
    VERIFY(test::areApprox(ref, pval, PacketSize));
}

// [VERIFICATION] Check the pairwise maximum in the original
// NaN-propagating reduction before reducing across lanes.
static void packet_bfloat_nan_max() {
    using P = internal::Packet4bf;
    const auto nan = NumTraits<bfloat16>::quiet_NaN();
    EIGEN_ALIGN_MAX bfloat16 a[4] = {nan, bfloat16(1), bfloat16(2), bfloat16(-4)};
    EIGEN_ALIGN_MAX bfloat16 b[4] = {bfloat16(3), nan, bfloat16(1), bfloat16(-3)};
    EIGEN_ALIGN_MAX bfloat16 out[4];
    internal::pstore(out, internal::pmax<PropagateNaN>(internal::pload<P>(a), internal::pload<P>(b)));
#line 1090 "upstream/test/packetmath.cpp"
    VERIFY((numext::isnan)(out[0]) && (numext::isnan)(out[1]) && float(out[2]) == 2.f && float(out[3]) == -3.f);
}

#line 1 "test_packetmath_modi.cpp (driver)"
// [VERIFICATION] Record the selected upstream checks using the shared runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("neon_float", [] { real_packet_cases<float>(); });
        eigen_test::run("neon_double", [] { real_packet_cases<double>(); });
        eigen_test::run("neon_int8_t", [] { integer_packet_cases<std::int8_t, 16>(); });
        eigen_test::run("neon_uint8_t", [] { integer_packet_cases<std::uint8_t, 16>(); });
        eigen_test::run("neon_int16_t", [] { integer_packet_cases<std::int16_t, 8>(); });
        eigen_test::run("neon_uint16_t", [] { integer_packet_cases<std::uint16_t, 8>(); });
        eigen_test::run("neon_int32_t", [] { integer_packet_cases<std::int32_t, 4>(); });
        eigen_test::run("neon_uint32_t", [] { integer_packet_cases<std::uint32_t, 4>(); });
        eigen_test::run("neon_int64_t", [] { integer_packet_cases<std::int64_t, 2>(); });
        eigen_test::run("neon_uint64_t", [] { integer_packet_cases<std::uint64_t, 2>(); });
        neon_cast_cases();
        eigen_test::run("select_Packet2f", [] { packet_selection_and_difference<internal::Packet2f, false, true>(); });
        eigen_test::run("select_Packet4f", [] { packet_selection_and_difference<internal::Packet4f, false, true>(); });
        eigen_test::run("select_Packet8c", [] { packet_selection_and_difference<internal::Packet8c, true, true>(); });
        eigen_test::run("select_Packet16c", [] { packet_selection_and_difference<internal::Packet16c, true, true>(); });
        eigen_test::run("select_Packet8uc", [] { packet_selection_and_difference<internal::Packet8uc, true, true>(); });
        eigen_test::run("select_Packet16uc", [] { packet_selection_and_difference<internal::Packet16uc, true, true>(); });
        eigen_test::run("select_Packet4s", [] { packet_selection_and_difference<internal::Packet4s, false, true>(); });
        eigen_test::run("select_Packet8s", [] { packet_selection_and_difference<internal::Packet8s, true, true>(); });
        eigen_test::run("select_Packet4us", [] { packet_selection_and_difference<internal::Packet4us, false, true>(); });
        eigen_test::run("select_Packet8us", [] { packet_selection_and_difference<internal::Packet8us, true, true>(); });
        eigen_test::run("select_Packet2i", [] { packet_selection_and_difference<internal::Packet2i, false, true>(); });
        eigen_test::run("select_Packet4i", [] { packet_selection_and_difference<internal::Packet4i, false, true>(); });
        eigen_test::run("select_Packet2ui", [] { packet_selection_and_difference<internal::Packet2ui, false, true>(); });
        eigen_test::run("select_Packet4ui", [] { packet_selection_and_difference<internal::Packet4ui, false, true>(); });
        eigen_test::run("select_Packet2l", [] { packet_selection_and_difference<internal::Packet2l, false, false>(); });
        eigen_test::run("select_Packet2ul", [] { packet_selection_and_difference<internal::Packet2ul, false, false>(); });
        eigen_test::run("difference_Packet4c", [] { narrow_difference<internal::Packet4c>(); });
        eigen_test::run("difference_Packet4uc", [] { narrow_difference<internal::Packet4uc>(); });
        eigen_test::run("math_Packet2f", [] { packet_real_functions<float, internal::Packet2f>(); });
        eigen_test::run("math_Packet4f", [] { packet_real_functions<float, internal::Packet4f>(); });
        eigen_test::run("math_Packet2d", [] { packet_real_functions<double, internal::Packet2d>(); });
        eigen_test::run("integer_Packet4c", [] { integer_width_cases<internal::Packet4c>(); });
        eigen_test::run("integer_Packet8c", [] { integer_width_cases<internal::Packet8c>(); });
        eigen_test::run("integer_Packet16c", [] { integer_width_cases<internal::Packet16c>(); });
        eigen_test::run("integer_Packet4uc", [] { integer_width_cases<internal::Packet4uc>(); });
        eigen_test::run("integer_Packet8uc", [] { integer_width_cases<internal::Packet8uc>(); });
        eigen_test::run("integer_Packet16uc", [] { integer_width_cases<internal::Packet16uc>(); });
        eigen_test::run("integer_Packet4s", [] { integer_width_cases<internal::Packet4s>(); });
        eigen_test::run("integer_Packet8s", [] { integer_width_cases<internal::Packet8s>(); });
        eigen_test::run("integer_Packet4us", [] { integer_width_cases<internal::Packet4us>(); });
        eigen_test::run("integer_Packet8us", [] { integer_width_cases<internal::Packet8us>(); });
        eigen_test::run("integer_Packet2i", [] { integer_width_cases<internal::Packet2i>(); });
        eigen_test::run("integer_Packet4i", [] { integer_width_cases<internal::Packet4i>(); });
        eigen_test::run("integer_Packet2ui", [] { integer_width_cases<internal::Packet2ui>(); });
        eigen_test::run("integer_Packet4ui", [] { integer_width_cases<internal::Packet4ui>(); });
        eigen_test::run("integer_Packet2l", [] { integer_width_cases<internal::Packet2l>(); });
        eigen_test::run("integer_Packet2ul", [] { integer_width_cases<internal::Packet2ul>(); });
        eigen_test::run("narrow_Packet2f", [] { small_real_cases<float, internal::Packet2f>(); });
        eigen_test::run("values_Packet1cf", [] { extra_packet_cases<std::complex<float>, internal::Packet1cf>(); });
        eigen_test::run("values_Packet2cf", [] { extra_packet_cases<std::complex<float>, internal::Packet2cf>(); });
        eigen_test::run("values_Packet1cd", [] { extra_packet_cases<std::complex<double>, internal::Packet1cd>(); });
        eigen_test::run("values_Packet4bf", [] { extra_packet_cases<bfloat16, internal::Packet4bf>(); });
        eigen_test::run("numbers_Packet2f", [] { packetmath_numeric_minmax<float, internal::Packet2f>(); });
        eigen_test::run("numbers_Packet4f", [] { packetmath_numeric_minmax<float, internal::Packet4f>(); });
        eigen_test::run("numbers_Packet4bf", [] { packetmath_numeric_minmax<bfloat16, internal::Packet4bf>(); });
        eigen_test::run("math_Packet4bf", [] { packet_real_functions<bfloat16, internal::Packet4bf>(); });
        eigen_test::run("shifts_Packet4c", [] { integer_shifts<internal::Packet4c>(); });
        eigen_test::run("shifts_Packet8c", [] { integer_shifts<internal::Packet8c>(); });
        eigen_test::run("shifts_Packet16c", [] { integer_shifts<internal::Packet16c>(); });
        eigen_test::run("shifts_Packet4uc", [] { integer_shifts<internal::Packet4uc>(); });
        eigen_test::run("shifts_Packet8uc", [] { integer_shifts<internal::Packet8uc>(); });
        eigen_test::run("shifts_Packet16uc", [] { integer_shifts<internal::Packet16uc>(); });
        eigen_test::run("shifts_Packet4s", [] { integer_shifts<internal::Packet4s>(); });
        eigen_test::run("shifts_Packet8s", [] { integer_shifts<internal::Packet8s>(); });
        eigen_test::run("shifts_Packet4us", [] { integer_shifts<internal::Packet4us>(); });
        eigen_test::run("shifts_Packet8us", [] { integer_shifts<internal::Packet8us>(); });
        eigen_test::run("shifts_Packet2i", [] { integer_shifts<internal::Packet2i>(); });
        eigen_test::run("shifts_Packet4i", [] { integer_shifts<internal::Packet4i>(); });
        eigen_test::run("shifts_Packet2ui", [] { integer_shifts<internal::Packet2ui>(); });
        eigen_test::run("shifts_Packet4ui", [] { integer_shifts<internal::Packet4ui>(); });
        eigen_test::run("shifts_Packet2l", [] { integer_shifts<internal::Packet2l>(); });
        eigen_test::run("shifts_Packet2ul", [] { integer_shifts<internal::Packet2ul>(); });
        eigen_test::run("scalar_packet_float", [] { scalar_packets<float>(); });
        eigen_test::run("scalar_packet_double", [] { scalar_packets<double>(); });
        eigen_test::run("scalar_packet_bool", [] { boolean_packets(); });
        eigen_test::run("complex_Packet1cf", [] { complex_packet_values<std::complex<float>, internal::Packet1cf>(); });
        eigen_test::run("complex_Packet2cf", [] { complex_packet_values<std::complex<float>, internal::Packet2cf>(); });
        eigen_test::run("complex_Packet1cd", [] { complex_packet_values<std::complex<double>, internal::Packet1cd>(); });
        eigen_test::run("logical_Packet4c", [] { integer_shifts<internal::Packet4c, true>(); });
        eigen_test::run("logical_Packet8c", [] { integer_shifts<internal::Packet8c, true>(); });
        eigen_test::run("logical_Packet16c", [] { integer_shifts<internal::Packet16c, true>(); });
        eigen_test::run("logical_Packet4uc", [] { integer_shifts<internal::Packet4uc, true>(); });
        eigen_test::run("logical_Packet8uc", [] { integer_shifts<internal::Packet8uc, true>(); });
        eigen_test::run("logical_Packet16uc", [] { integer_shifts<internal::Packet16uc, true>(); });
        eigen_test::run("logical_Packet4s", [] { integer_shifts<internal::Packet4s, true>(); });
        eigen_test::run("logical_Packet8s", [] { integer_shifts<internal::Packet8s, true>(); });
        eigen_test::run("logical_Packet4us", [] { integer_shifts<internal::Packet4us, true>(); });
        eigen_test::run("logical_Packet8us", [] { integer_shifts<internal::Packet8us, true>(); });
        eigen_test::run("logical_Packet2i", [] { integer_shifts<internal::Packet2i, true>(); });
        eigen_test::run("logical_Packet4i", [] { integer_shifts<internal::Packet4i, true>(); });
        eigen_test::run("logical_Packet2ui", [] { integer_shifts<internal::Packet2ui, true>(); });
        eigen_test::run("logical_Packet4ui", [] { integer_shifts<internal::Packet4ui, true>(); });
        eigen_test::run("logical_Packet2l", [] { integer_shifts<internal::Packet2l, true>(); });
        eigen_test::run("logical_Packet2ul", [] { integer_shifts<internal::Packet2ul, true>(); });
        eigen_test::run("nan_max_Packet4bf", [] { packet_bfloat_nan_max(); });
    });
}
#endif  // EIGEN_FUNCTIONAL_PACKETMATH_NEON
