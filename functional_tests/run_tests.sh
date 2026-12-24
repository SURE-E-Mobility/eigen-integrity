#!/usr/bin/env bash
set -euo pipefail

test_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
root="$(cd -- "$test_dir/.." && pwd -P)"
manifest="$test_dir/cases.json"

command -v jq >/dev/null || { echo 'jq is required (Ubuntu: sudo apt install jq).' >&2; exit 1; }
test_name="${1:-all}"
if (( $# > 1 )) || [[ "$test_name" == all ]]; then
    if (( $# > 1 )); then
        # Validate the entire selection before starting a long batch.
        names=("$@")
        for name in "${names[@]}"; do
            if [[ -z "$name" || "$name" == all ]] ||
               ! jq -e --arg name "$name" '.[$name] | type == "object"' "$manifest" >/dev/null; then
                printf 'Invalid batch item: %s\nUsage: %s [all|test_name ...]\n' "$name" "$0" >&2
                exit 2
            fi
        done
    else
        # Keep unsupported configurations visible and individually reproducible.
        jq -r 'to_entries[] | select(.value.blocked_reason) |
            "BLOCKED (excluded from all) \(.key): \(.value.blocked_reason)"' "$manifest" >&2
        listed="$(jq -er 'to_entries[] | select(.value.blocked_reason == null) | .key' "$manifest")"
        mapfile -t names <<< "$listed"
    fi
    status=0
    index=0
    for name in "${names[@]}"; do
        printf '\n=== [%d/%d] %s ===\n' "$((++index))" "${#names[@]}" "$name"
        bash "$test_dir/run_tests.sh" "$name" || status=1
    done
    exit "$status"
fi
if ! selected="$(jq -ce --arg name "$test_name" '.[$name] | select(type == "object")' "$manifest")"; then
    printf 'Unknown test: %s\nAvailable tests:\n' "$test_name" >&2
    jq -r 'keys_unsorted[]' "$manifest" >&2
    exit 2
fi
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
# Only product sources may be credited. Test fixtures and upstream copies
# can contain the same filenames as the product.
if ! jq -e 'all(.targets[]; .file | startswith("Eigen/src/") and
    (split("/") | all(. != ".." and . != "." and . != "")))' <<< "$selected" >/dev/null; then
    printf 'Invalid coverage target for %s. Expected a product path under Eigen/src/.\n' "$test_name" >&2
    exit 2
fi
mkdir -p "$root/report/$test_name"
out="$(mktemp -d "$root/report/$test_name/run_XXXXXXXX")"
printf 'Result directory: %s\n' "$out"
cd "$out"

config="$out/cases.json"
printf '%s\n' "$selected" > "$config"
test_source="$(jq -er '.source | strings | select(length > 0)' "$config")"
source_files=("$test_source" support/support.cpp)
unit_log="$(jq -er .log "$config")"
repeats="$(jq -er '.repeats | select(type == "number" and . > 0 and . == floor)' "$config")"
expected_observations="$(jq -er '
    .repeats as $repeat_count
        | [.suites[] | (if .once then 1 else $repeat_count end) *
           ([.checks[] | if type == "object" then (.occurrences // 1) else 1 end] | add)]
        | add | select(. > 0)' "$config")"
build=ERROR
functional=NOT_RUN
coverage=NOT_MEASURED
report_status=NOT_GENERATED
environment='native GCC'
observations=0
passed=0
exit_code=null
targets='{}'
progress_pid=
build_dir="$out"
sdk=${SDKTARGETSYSROOT:-}
emulator=()
if [[ -n "$sdk" ]]; then
    environment='Yocto ARM64/QEMU'
    emulator=(qemu-aarch64 -L "$sdk")
fi

start_progress() {
    local label="$1" total="${2:-0}"
    printf '%s\n' "$label" >&2
    if [[ ! -t 2 ]]; then return 0; fi
    (
        local start=$SECONDS frame=0 completed=0 lines=0
        local width=24 percent=0 filled=0
        local hashes='########################' dashes='------------------------'
        local spinner='|/-\'
        while :; do
            if (( total > 0 )); then
                if [[ -f observations.csv ]]; then
                    lines="$(wc -l < observations.csv)"
                    if (( lines > 0 )); then completed=$((lines - 1)); fi
                fi
                percent=$((100 * completed / total))
                if (( percent > 100 )); then percent=100; fi
                filled=$((width * percent / 100))
                printf '\r\033[K  [%s%s] %d/%d (%3d%%)  %ds' \
                    "${hashes:0:filled}" "${dashes:0:width-filled}" \
                    "$completed" "$total" "$percent" "$((SECONDS - start))" >&2
            else
                printf '\r\033[K  %s %ds elapsed' "${spinner:frame:1}" "$((SECONDS - start))" >&2
                frame=$(((frame + 1) % ${#spinner}))
            fi
            sleep 1
        done
    ) &
    progress_pid=$!
}

stop_progress() {
    if [[ -n "$progress_pid" ]]; then
        kill "$progress_pid" 2>/dev/null || true
        wait "$progress_pid" 2>/dev/null || true
        progress_pid=
        printf '\r\033[K' >&2
    fi
}

write_summary() {
    stop_progress
    if [[ "$build_dir" != "$out" ]]; then
        rm -f -- "$build_dir"/* || true
        rmdir -- "$build_dir" || true
    fi
    jq -n --arg build "$build" --arg functional "$functional" --arg coverage "$coverage" \
        --arg test "$test_name" --arg test_config "${config##*/}" \
        --arg environment "$environment" --arg report "$report_status" --argjson observations "$observations" \
        --argjson passed "$passed" --argjson exit_code "$exit_code" --argjson targets "$targets" \
        '{product:"d0af77d2dde283811ff7f89fcfbd7587db61cc92", seed:12345, $environment,
          $test, $test_config, $build, $functional, $coverage, $report, $observations, $passed, $exit_code, $targets}' > summary.json
    cat summary.json
}
trap write_summary EXIT
trap 'exit_code=130; exit 130' INT
trap 'exit_code=143; exit 143' TERM

# Yocto CXX may contain a compiler, a sysroot and quoted options.
split_command() {
    if [[ -x "$1" && ! -d "$1" ]]; then printf '%s\0' "$1"
    else xargs -r -n 1 printf '%s\0' <<< "$1"
    fi
}
split_command "${CXX:-g++}" > compiler.args
mapfile -d '' -t cxx < compiler.args
(( ${#cxx[@]} )) || { echo 'Empty CXX' >&2; exit 1; }
build_failed() {
    stop_progress
    printf 'Build failed. See %s/build.log\n' "$out" >&2
    grep -m 1 -E 'error:|undefined reference|not found' build.log >&2 || true
    exit 1
}

printf '[1/4] Building test executable\n' >&2
# Keep instrumented object files off the Windows-mounted filesystem.
build_dir="$(mktemp -d /tmp/eigen-functional.XXXXXXXX)"
"${cxx[@]}" --version > build.log 2>&1 || build_failed
objects=()
test_include_flags=(-I "$root")
# Apply each upstream build condition to both the test and support.cpp.
case "$test_name" in
    # Separate reports for supplemental groups in the same upstream file.
    lu_preallocated) test_include_flags+=(-DEIGEN_FUNCTIONAL_LU_PREALLOCATED) ;;
    packetmath_neon) test_include_flags+=(-DEIGEN_FUNCTIONAL_PACKETMATH_NEON) ;;
    dontalign) test_include_flags+=(-DEIGEN_DONT_ALIGN) ;;
    vectorization_logic) test_include_flags+=(-DEIGEN_UNALIGNED_VECTORIZE=1) ;;
    exceptions) test_include_flags+=(-DEIGEN_STACK_ALLOCATION_LIMIT=100000000) ;;
esac
for i in "${!source_files[@]}"; do
    source_file=${source_files[i]}
    object="test_$i.o"
    start_progress "  Compiling $((i + 1))/${#source_files[@]}: $source_file"
    printf '\nCompiling %s\n' "$source_file" >> build.log
    (
        cd -- "$build_dir" &&
        "${cxx[@]}" -std=c++17 -O0 -g0 -UNDEBUG --coverage -fprofile-abs-path -fno-inline \
            -DEIGEN_FUNCTIONAL_TEST_REPEATS="$repeats" "${test_include_flags[@]}" \
            -c "$test_dir/$source_file" -o "$object"
    ) >> build.log 2>&1 || build_failed
    objects+=("$object")
    stop_progress
done
start_progress '  Linking test executable'
(cd -- "$build_dir" && "${cxx[@]}" --coverage "${objects[@]}" -o test_module) >> build.log 2>&1 || build_failed
stop_progress
printf '  Build complete\n' >&2
build=PASS
functional=FAIL
exit_code=0
started="$(date -u +%Y-%m-%dT%H:%M:%SZ)"
start_progress '[2/4] Running tests' "$expected_observations"
(cd -- "$build_dir" && exec "${emulator[@]}" ./test_module) > observations.csv 2> run.log || exit_code=$?
stop_progress

counts="$(awk -F, 'NR > 1 { n++; if ($6 == "PASS") passed++ }
    END {print n+0, passed+0}' observations.csv)"
read -r observations passed <<< "$counts"
printf '  %d/%d comparisons recorded, %d passed (exit %d)\n' \
    "$observations" "$expected_observations" "$passed" "$exit_code" >&2

report_status=ERROR
start_progress '[3/4] Generating report'
if "${REPORT_PYTHON:-/usr/bin/python3}" "$root/functional_tests/report/generate_module_report.py" \
        "$out" "$exit_code" "$started" "$config" > report.log 2>&1; then
    report_status=GENERATED
else
    stop_progress
    echo "Report generation failed: $out/report.log" >&2
fi
stop_progress

# The generator publishes this JSON after validating all expected observations.
if [[ -s "$unit_log" && $exit_code == 0 ]]; then functional=PASS; fi

coverage=NO_DATA
start_progress '[4/4] Collecting function coverage'
shopt -s nullglob
profiles=("$build_dir"/*.gcda)
(( ${#profiles[@]} > 0 )) || { echo 'No runtime profile (.gcda)' >&2; exit 1; }
if [[ -n "${GCOV:-}" ]]; then
    split_command "$GCOV" > gcov.args
    mapfile -d '' -t gcov < gcov.args
elif [[ -n "$sdk" && -n "${TARGET_PREFIX:-}" ]] && command -v "${TARGET_PREFIX}gcov" >/dev/null; then
    gcov=("${TARGET_PREFIX}gcov")
else
    gcov=("$("${cxx[@]}" -print-prog-name=gcov)")
fi
(
    cd -- "$build_dir"
    "${gcov[@]}" --version
    for profile in "${profiles[@]}"; do
        "${gcov[@]}" --json-format "${profile##*/}"
    done
) > coverage.log 2>&1
archives=("$build_dir"/*.gcov.json.gz)
(( ${#archives[@]} == ${#profiles[@]} )) || { echo 'Missing gcov JSON archive' >&2; exit 1; }
if [[ "$build_dir" != "$out" ]]; then
    mv -- "${archives[@]}" "$out/"
    archives=("$out"/*.gcov.json.gz)
fi
# Traits have no executable function body. Preserve the raw profiles for the
# cumulative inventory, but do not label incidental allocations as trait hits.
if jq -e '.coverage_kind == "traits_only" and .targets == {}' "$config" >/dev/null; then
    coverage=NOT_APPLICABLE
    stop_progress
    [[ $functional == PASS && $report_status == GENERATED ]]
    exit 0
fi
# Check source anchors before attributing recorded lines to functions.
anchors="$(jq -er '.targets[] | .file as $file | (., .continuation // empty)
    | [$file, .line, .statement] | @tsv' "$config")"
while IFS=$'\t' read -r header line statement; do
    [[ $(sed -n "${line}p" "$root/$header") == *"$statement"* ]] || {
        echo "Product source differs: $header:$line" >&2
        exit 1
    }
done <<< "$anchors"

measured="$(for archive in "${archives[@]}"; do
    gzip -dc -- "$archive" | jq -ce --arg root "$root" --slurpfile config "$config" '
    .files as $files
    | $config[0].targets | with_entries(
        .value as $t
        | [$files[] | select(.file == ($root + "/" + $t.file))] as $matches
        | if ($matches|length) > 1 then error("Ambiguous product header: " + $t.file) else . end
        # Several overloads share a macro line. Restrict line counts to the
        # matching gcov symbols when the manifest specifies a signature.
        | (if $t.function_contains then
              [($matches[0].functions // [])[]
               | select(.start_line <= $t.line and .end_line >= $t.line)
               | select((.demangled_name // "") | contains($t.function_contains))
               | .name] else null end) as $symbols
        | .value = [($t.line, $t.continuation.line // empty) as $line
            | [($matches[0].lines // [])[] | select(.line_number == $line)
               | .function_name as $symbol
               | select($symbols == null or ($symbols | index($symbol)) != null)
               | .count] as $counts
            | {file:$t.file, line:$line, hits:($counts | add)}])
    ' || exit 1
done | jq -sce '
    # Combine translation units per line first. Never add two lines of one statement.
    . as $archives | .[0] | with_entries(
        .key as $key
        | [.value[] as $site
           | [$archives[][$key][] | select(.line == $site.line) | .hits] | add as $hits
           | {file:$site.file, line:$site.line, line_hits:($hits // 0),
              status:(if $hits == null then "NO_DATA"
                      elif $hits > 0 then "EXECUTED" else "NO_HIT" end)}] as $sites
        | .value = (first($sites[] | select(.status == "EXECUTED")) //
                    first($sites[] | select(.status == "NO_HIT")) // $sites[0]))
')"

targets=$measured
if jq -e 'length > 0 and all(.[]; .status == "EXECUTED")' >/dev/null <<< "$targets"; then
    coverage=CONFIRMED
elif jq -e 'any(.[]; .status != "NO_DATA")' >/dev/null <<< "$targets"; then
    coverage=INCOMPLETE
fi
stop_progress
[[ $functional == PASS && $report_status == GENERATED ]]
