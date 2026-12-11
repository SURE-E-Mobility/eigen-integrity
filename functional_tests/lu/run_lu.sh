#!/usr/bin/env bash
set -euo pipefail

module_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
root="$(cd "$module_dir/../.." && pwd -P)"
header="$root/Eigen/src/LU/Determinant.h"
if [[ -z ${SDKTARGETSYSROOT:-} && -z ${CXX:-} && $(uname -m) == x86_64 ]]; then
    setup=/usr/local/tda4x_yocto_sdk_10.1.0/environment-setup-aarch64-oe-linux
    if [[ ! -r "$setup" ]]; then
        echo "ARM64 SDK not found: $setup. Source the installed Yocto SDK and run again." >&2
        exit 1
    fi
    # Yocto setup scripts may reference unset environment variables.
    set +u
    source "$setup"
    set -u
fi
command -v jq >/dev/null || { echo 'jq is required (Ubuntu: sudo apt install jq).' >&2; exit 1; }
mkdir -p "$root/report/lu"
out="$(mktemp -d "$root/report/lu/run_XXXXXXXX")"
printf 'Result directory: %s\n' "$out"
cd "$out"

build=ERROR
functional=NOT_RUN
coverage=NOT_MEASURED
report_status=NOT_GENERATED
environment='native GCC'
observations=0
passed=0
exit_code=null
targets='{}'
sdk=${SDKTARGETSYSROOT:-}
emulator=()
if [[ -n "$sdk" ]]; then
    environment='Yocto ARM64/QEMU'
    emulator=(qemu-aarch64 -L "$sdk")
fi

write_summary() {
    jq -n --arg build "$build" --arg functional "$functional" --arg coverage "$coverage" \
        --arg environment "$environment" --arg report "$report_status" --argjson observations "$observations" \
        --argjson passed "$passed" --argjson exit_code "$exit_code" --argjson targets "$targets" \
        '{product:"d0af77d2dde283811ff7f89fcfbd7587db61cc92", seed:12345, $environment,
          $build, $functional, $coverage, $report, $observations, $passed, $exit_code, $targets}' > summary.json
    cat summary.json
}
trap write_summary EXIT

# Yocto CXX may contain a compiler, a sysroot and quoted options.
split_command() {
    if [[ -x "$1" && ! -d "$1" ]]; then printf '%s\0' "$1"
    else xargs -r -n 1 printf '%s\0' <<< "$1"
    fi
}
split_command "${CXX:-g++}" > compiler.args
mapfile -d '' -t cxx < compiler.args
(( ${#cxx[@]} )) || { echo 'Empty CXX' >&2; exit 1; }
if ! {
    "${cxx[@]}" --version &&
    "${cxx[@]}" -std=c++17 -O0 -g -UNDEBUG --coverage -fprofile-abs-path -fno-inline \
        -I "$root" -c "$module_dir/test_determinant_modi.cpp" -o lu.o &&
    "${cxx[@]}" --coverage lu.o -o test_lu
} > build.log 2>&1; then
    printf 'Build failed. See %s/build.log\n' "$out" >&2
    grep -m 1 -E 'error:|undefined reference|not found' build.log >&2 || true
    exit 1
fi
build=PASS
functional=FAIL
exit_code=0
started="$(date -u +%Y-%m-%dT%H:%M:%SZ)"
"${emulator[@]}" ./test_lu > observations.csv 2> run.log || exit_code=$?

# Each matrix / repeat / source-line combination must occur exactly once.
counts="$(awk -F, '
    NR == 1 {next}
    { n++; if ($6 == "PASS") passed++
      if (NF != 6 || $1 !~ /^(float_1x1|double_2x2)$/ || $2 !~ /^([1-9]|10)$/ ||
          $3 !~ /^(26|27)$/ || seen[$1,$2,$3]++) invalid=1 }
    END {print n+0, passed+0, invalid+0}
' observations.csv)"
read -r observations passed invalid <<< "$counts"
if (( exit_code == 0 && observations == 40 && passed == 40 && invalid == 0 )); then functional=PASS; fi

report_status=ERROR
if "${REPORT_PYTHON:-/usr/bin/python3}" "$root/functional_tests/report/generate_lu_report.py" \
        "$out" "$exit_code" "$started" > report.log 2>&1; then
    report_status=GENERATED
else
    echo "Report generation failed: $out/report.log" >&2
fi

coverage=NO_DATA
[[ -s lu.gcda ]] || { echo 'No runtime profile (lu.gcda)' >&2; exit 1; }
if [[ -n "${GCOV:-}" ]]; then
    split_command "$GCOV" > gcov.args
    mapfile -d '' -t gcov < gcov.args
elif [[ -n "$sdk" && -n "${TARGET_PREFIX:-}" ]] && command -v "${TARGET_PREFIX}gcov" >/dev/null; then
    gcov=("${TARGET_PREFIX}gcov")
else
    gcov=("$("${cxx[@]}" -print-prog-name=gcov)")
fi
{
    "${gcov[@]}" --version
    "${gcov[@]}" --json-format lu.gcda
} > coverage.log 2>&1

shopt -s nullglob
archives=(*.gcov.json.gz)
(( ${#archives[@]} == 1 )) || { echo 'Expected one gcov JSON archive' >&2; exit 1; }
# Anchor the measurement to executable statements in the frozen product header.
[[ $(sed -n '112p' "$header") == *'return internal::determinant_impl'* &&
   $(sed -n '43p' "$header") == *'return m.coeff(0,0)'* &&
   $(sed -n '52p' "$header") == *'return (m.coeff(0,0)'* ]] || { echo 'Product source differs' >&2; exit 1; }
measured="$(gzip -dc -- "${archives[0]}" | jq -ce --arg header "$header" '
    [.files[] | select(.file == $header)]
    | if length != 1 then error("Product header missing or ambiguous") else .[0].lines end
    | def evidence($line):
        [.[] | select(.line_number == $line) | .count] as $counts
        | ($counts | add // 0) as $hits
        | {line:$line, line_hits:$hits, status:(if ($counts|length)==0 then "NO_DATA"
                                                elif $hits>0 then "EXECUTED" else "NO_HIT" end)};
      {"MatrixBase::determinant":evidence(112), "determinant_impl<1>::run":evidence(43),
       "determinant_impl<2>::run":evidence(52)}
')"
targets=$measured
coverage=INCOMPLETE
if jq -e 'all(.[]; .status == "EXECUTED")' >/dev/null <<< "$targets"; then coverage=CONFIRMED; fi
[[ $functional == PASS && $coverage == CONFIRMED && $report_status == GENERATED ]]
