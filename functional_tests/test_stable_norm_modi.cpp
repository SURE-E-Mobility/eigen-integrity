// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2009-2014 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#include "support/support.hpp"
using namespace Eigen;

#line 1 "test_stable_norm_modi.cpp (stable_normalization)"
// [VERIFICATION] Keep the upstream normalization checks at lines 184-191. Limit inputs to finite nonzero vectors.
static void stable_normalization() {
    using MatrixType = Vector4d;
    using RealScalar = double;
    MatrixType vrand = MatrixType::Random();
    vrand(0) = double(eigen_test::repeat)/10.;
    const MatrixType vbig = vrand * 1.e200;
    const MatrixType vsmall = vrand * 1.e-200;
#line 184 "upstream/test/stable_norm.cpp"
    VERIFY_IS_APPROX(vrand.stableNormalized(), vrand.normalized());
    MatrixType vcopy(vrand);
    vcopy.stableNormalize();
#line 187 "upstream/test/stable_norm.cpp"
    VERIFY_IS_APPROX(vcopy, vrand.normalized());
#line 188 "upstream/test/stable_norm.cpp"
    VERIFY_IS_APPROX((vrand.stableNormalized()).norm(), RealScalar(1));
#line 189 "upstream/test/stable_norm.cpp"
    VERIFY_IS_APPROX(vcopy.norm(), RealScalar(1));
#line 190 "upstream/test/stable_norm.cpp"
    VERIFY_IS_APPROX((vbig.stableNormalized()).norm(), RealScalar(1));
#line 191 "upstream/test/stable_norm.cpp"
    VERIFY_IS_APPROX((vsmall.stableNormalized()).norm(), RealScalar(1));
}

#line 1 "test_stable_norm_modi.cpp (driver)"
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("stable_normalization", [] { stable_normalization(); });
    });
}
