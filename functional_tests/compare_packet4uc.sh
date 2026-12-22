#!/usr/bin/env bash
# Focused reproduction of logical_Packet4uc in batch 16. No checkout or network.
set -eo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)
test_rev=b331f03638a918da5f87805a7fd997362f868215
cd "$root"
before=87c1acf3de33508ec7c9e5a061d93d1c6fbc573c
after=d0af77d2dde283811ff7f89fcfbd7587db61cc92
for rev in "$before" "$after"; do
    git cat-file -e "$rev:Eigen/Core" || {
        echo "Missing Eigen/Core in $rev. Check the local Git history." >&2
        exit 1
    }
done
if [[ -z ${SDKTARGETSYSROOT:-} || -z ${CXX:-} ]]; then
    source /usr/local/tda4x_yocto_sdk_10.1.0/environment-setup-aarch64-oe-linux
fi
set -u
: "${SDKTARGETSYSROOT:?Yocto SDK required}" "${CXX:?Yocto compiler required}"
command -v qemu-aarch64 >/dev/null || { echo 'qemu-aarch64 missing' >&2; exit 1; }
mkdir -p "$root/report/diagnostics"
out=$(mktemp -d "$root/report/diagnostics/packet4uc_XXXXXXXX")
echo "Result directory: $out"
cd "$out"
if [[ -x "$CXX" && ! -d "$CXX" ]]; then
    cxx=("$CXX")
else
    xargs -r -n 1 printf '%s\0' <<< "$CXX" > compiler.args
    mapfile -d '' -t cxx < compiler.args
fi
(( ${#cxx[@]} )) || { echo "Empty compiler" >&2; exit 1; }
{
    echo "test=$test_rev"
    echo "original=$before"
    echo "modified=$after"
    echo "reference=report/packetmath/run_Z9B0Vi7n/observations.csv"
    "${cxx[@]}" --version
    qemu-aarch64 --version
} > versions.txt
# Use the batch's exact template, including its input generation and oracle.
# Only the reporting macro is replaced. No product code or fixtures are copied
# between versions. The simple harness avoids duplicate support definitions.
git -C "$root" show "$test_rev:functional_tests/test_packetmath_modi.cpp" > batch_test.cpp
sed -n '/^template<class Packet, bool Logical = false>$/,/^}$/p' batch_test.cpp > shifts.inc
[[ $(grep -c '^static void integer_shifts()' shifts.inc) == 1 ]] &&
    grep -Fq 'integer_shifts<internal::Packet4uc, true>()' batch_test.cpp ||
    { echo 'Missing batch shift test' >&2; exit 1; }
cat > check.cpp <<'CPP'
// Like support.hpp, override eigen_assert before loading either product.
// The reduced headers lack eigen_plain_assert in the debug configuration.
#include <cassert>
#ifdef NDEBUG
#error Packet4uc comparison requires active assertions
#endif
#define eigen_assert(condition) assert((condition))
#include <Eigen/Core>
#include <cstdio>
#include <type_traits>
#include <limits>
#if !defined(EIGEN_VECTORIZE_NEON) || !EIGEN_ARCH_ARM64
#error This comparison requires ARM64 NEON
#endif
using namespace Eigen;
namespace eigen_test { inline unsigned repeat = 0; }
#define VERIFY_IS_EQUAL(actual,expected) \
    std::printf("%u,%d,%u,%u,%u\n", eigen_test::repeat, i, unsigned(data[i]), \
                unsigned(expected), unsigned(actual))
#include "shifts.inc"
int main() {
    static_assert(internal::unpacket_traits<internal::Packet4uc>::size == 4);
    std::puts("repeat,lane,input,expected,actual");
    for (eigen_test::repeat = 1; eigen_test::repeat <= 10; ++eigen_test::repeat)
        integer_shifts<internal::Packet4uc, true>();
    return std::fflush(stdout) != 0;
}
CPP
for side in original modified; do
    rev=$before
    if [[ "$side" == modified ]]; then rev=$after; fi
    echo "Checking $side ($rev)"
    mkdir "$side"
    git -C "$root" archive --format=tar "$rev" Eigen | tar -xf - -C "$side"
    (
        cd "$side" || exit 1
        "${cxx[@]}" -std=c++17 -O0 -g0 -UNDEBUG --coverage -fprofile-abs-path -fno-inline \
            -I "$PWD" -c ../check.cpp -o check.o || exit 1
        "${cxx[@]}" --coverage check.o -o check
    ) > "$side.build.log" 2>&1 || {
        echo "Build failed: $out/$side.build.log" >&2
        grep -m 3 -E 'error:|undefined reference|not found' "$side.build.log" >&2 ||
            tail -n 15 "$side.build.log" >&2
        exit 1
    }
    qemu-aarch64 -L "$SDKTARGETSYSROOT" "$out/$side/check" > "$side.csv" 2> "$side.run.log" ||
        { tail -n 15 "$side.run.log" >&2; exit 1; }
done
reference="$root/report/packetmath/run_Z9B0Vi7n/observations.csv"
: > reference.csv
if [[ -s "$reference" ]]; then
    awk -F, '$1=="logical_Packet4uc" && $3==659 {print $2 "," $5 "," $4}' "$reference" > reference.csv
fi
awk -F, '
function abort_run() { bad=1; exit 1 }
BEGIN { print "repeat,lane,input,expected,original,modified,same,original_ok,modified_ok" > "comparison.csv" }
FILENAME=="reference.csv" { nr++; ref[nr]=$0; next }
FNR==1 { if ($0!="repeat,lane,input,expected,actual") abort_run(); next }
{
    k=FNR-1; rep=int((k-1)/4)+1; i=(k-1)%4; val=255-rep-i
    if (NF!=5 || $1!=rep || $2!=i || $3!=val || $4!=int(val/4) || $5!~/^[0-9]+$/ || $5>255) abort_run()
    if (FILENAME=="original.csv") { a[k]=$5; na++; next }
    if (!(k in a)) abort_run()
    nb++; diff+=(a[k]!=$5); fa+=(a[k]!=$4); fb+=($5!=$4)
    if (nr==40 && ref[k]!=($1 "," $4 "," $5)) dr++
    printf "%d,%d,%d,%d,%d,%d,%d,%d,%d\n",rep,i,val,$4,a[k],$5,(a[k]==$5),(a[k]==$4),($5==$4) >> "comparison.csv"
}
END {
    if (bad || na!=40 || nb!=40) { print "INVALID: missing or inconsistent rows"; exit 1 }
    printf "ORIGINAL_vs_MODIFIED differences=%d/40\n", diff
    printf "ORIGINAL failures=%d/40\nMODIFIED failures=%d/40\n", fa,fb
    if (nr==40) printf "MODIFIED_vs_BATCH16 differences=%d/40\n", dr
    else print "MODIFIED_vs_BATCH16 NOT_CHECKED (incomplete or missing reference)"
    if (fa || fb || diff || dr || nr!=40) exit 2
}' reference.csv original.csv modified.csv > summary.txt && status=0 || status=$?
cat summary.txt
echo "Details: $out/comparison.csv"
# 0 = fully verified, 1 = tool/input error, 2 = mismatch or absent batch reference.
exit "$status"
