// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

// [VERIFICATION] Keep the selected upstream checks and their original line numbers.
#include "support/support.hpp"

using namespace Eigen;

#line 12 "upstream/test/dynalloc.cpp"
#if EIGEN_MAX_ALIGN_BYTES>0
#define ALIGNMENT EIGEN_MAX_ALIGN_BYTES
#else
#define ALIGNMENT 1
#endif
#line 21 "upstream/test/dynalloc.cpp"
void check_handmade_aligned_malloc()
{
  for(int i = 1; i < 1000; i++)
  {
    char *p = (char*)internal::handmade_aligned_malloc(i);
    VERIFY(internal::UIntPtr(p)%ALIGNMENT==0);
    // if the buffer is wrongly allocated this will give a bad write --> check with valgrind
    for(int j = 0; j < i; j++) p[j]=0;
    internal::handmade_aligned_free(p);
  }
}

#line 1 "test_dynalloc_modi.cpp (resize_handmade_buffer)"
// [VERIFICATION] Grow and shrink the original handmade allocation and check the retained prefix.
static void resize_handmade_buffer() {
    auto* p = static_cast<unsigned char*>(internal::handmade_aligned_malloc(16));
    if (!p) throw std::bad_alloc();
    for (int i=0; i<16; ++i) p[i] = static_cast<unsigned char>(i+1);
    bool ok = true;
    for (std::size_t size : {std::size_t(48),std::size_t(8)}) {
        auto* next = static_cast<unsigned char*>(internal::handmade_aligned_realloc(p,size));
        if (!next) { internal::handmade_aligned_free(p); throw std::bad_alloc(); }
        p = next;
        ok &= internal::UIntPtr(p)%ALIGNMENT == 0;
        for (int i=0; i<(size==48 ? 16 : 8); ++i) ok &= p[i]==i+1;
    }
    internal::handmade_aligned_free(p);
#line 26 "upstream/test/dynalloc.cpp"
    VERIFY(ok);
}

#line 1 "test_dynalloc_modi.cpp (conditional_storage)"
// [VERIFICATION] Extend the upstream new/delete pair to both alignment policies.
static void conditional_storage() {
    float* p = internal::conditional_aligned_new<float,false>(5);
    for (int i=0; i<5; ++i) p[i] = float(i+1);
    p = internal::conditional_aligned_realloc_new<float,false>(p,9,5);
    bool grew = true;
    for (int i=0; i<5; ++i) grew &= p[i]==float(i+1);
    p = internal::conditional_aligned_realloc_new<float,false>(p,3,9);
    const bool shrank = p[0]==1.f && p[1]==2.f && p[2]==3.f;
    internal::conditional_aligned_delete<float,false>(p,3);
#line 49 "upstream/test/dynalloc.cpp"
    VERIFY(grew);
#line 53 "upstream/test/dynalloc.cpp"
    VERIFY(shrank);
    float* aligned = internal::conditional_aligned_new<float,true>(8);
    const bool address_ok = internal::UIntPtr(aligned)%ALIGNMENT == 0;
    internal::conditional_aligned_delete<float,true>(aligned,8);
#line 50 "upstream/test/dynalloc.cpp"
    VERIFY(address_ok);
}

#line 1 "test_dynalloc_modi.cpp (scoped_array_lifetime)"
// [VERIFICATION] Check ownership exchange by index and count live elements after scope exit.
static void scoped_array_lifetime() {
    struct Element {
        int value = 0;
        static int& live() { static int count = 0; return count; }
        Element() { ++live(); }
        ~Element() { --live(); }
    };
    {
        internal::scoped_array<Element> a(2), b(4);
        a[1].value = 17;
        b[3].value = -4;
        internal::swap(a,b);
        const auto& left = a;
        const auto& right = b;
#line 49 "upstream/test/dynalloc.cpp"
        VERIFY(left[3].value == -4 && right[1].value == 17);
#line 50 "upstream/test/dynalloc.cpp"
        VERIFY(Element::live() == 6);
    }
#line 53 "upstream/test/dynalloc.cpp"
    VERIFY(Element::live() == 0);
}

#line 1 "test_dynalloc_modi.cpp (driver)"
// [VERIFICATION] Record each selected upstream call separately.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("handmade_aligned_malloc", [] { check_handmade_aligned_malloc(); });
        eigen_test::run("resize_handmade_buffer", [] { resize_handmade_buffer(); });
        eigen_test::run("conditional_storage", [] { conditional_storage(); });
        eigen_test::run("scoped_array_lifetime", [] { scoped_array_lifetime(); });
    });
}
