#!/usr/bin/env bash
set -euo pipefail

module_dir="$(cd -- "$1" && pwd -P)"
module="$(basename -- "$module_dir")"
config="$module_dir/cases.json"
root="$(cd "$module_dir/../.." && pwd -P)"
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
source_file="$(jq -er .source "$config")"
unit_log="$(jq -er .log "$config")"
expected_observations="$(jq -er '
    .repeats * ([.suites[].checks[]
        | if type == "object" then (.occurrences // 1) else 1 end] | add)
    | select(. > 0)' "$config")"
mkdir -p "$root/report/$module"
out="$(mktemp -d "$root/report/$module/run_XXXXXXXX")"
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
progress_pid=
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
    jq -n --arg build "$build" --arg functional "$functional" --arg coverage "$coverage" \
        --arg environment "$environment" --arg report "$report_status" --argjson observations "$observations" \
        --argjson passed "$passed" --argjson exit_code "$exit_code" --argjson targets "$targets" \
        '{product:"d0af77d2dde283811ff7f89fcfbd7587db61cc92", seed:12345, $environment,
          $build, $functional, $coverage, $report, $observations, $passed, $exit_code, $targets}' > summary.json
    cat summary.json
}
trap write_summary EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

# Yocto CXX may contain a compiler, a sysroot and quoted options.
split_command() {
    if [[ -x "$1" && ! -d "$1" ]]; then printf '%s\0' "$1"
    else xargs -r -n 1 printf '%s\0' <<< "$1"
    fi
}
split_command "${CXX:-g++}" > compiler.args
mapfile -d '' -t cxx < compiler.args
(( ${#cxx[@]} )) || { echo 'Empty CXX' >&2; exit 1; }
start_progress '[1/4] Building test executable'
if ! {
    "${cxx[@]}" --version &&
    "${cxx[@]}" -std=c++17 -O0 -g -UNDEBUG --coverage -fprofile-abs-path -fno-inline \
        -I "$root" -c "$module_dir/$source_file" -o test.o &&
    "${cxx[@]}" --coverage test.o -o test_module
} > build.log 2>&1; then
    stop_progress
    printf 'Build failed. See %s/build.log\n' "$out" >&2
    grep -m 1 -E 'error:|undefined reference|not found' build.log >&2 || true
    exit 1
fi
stop_progress
printf '  Build complete\n' >&2
build=PASS
functional=FAIL
exit_code=0
started="$(date -u +%Y-%m-%dT%H:%M:%SZ)"
start_progress '[2/4] Running tests' "$expected_observations"
"${emulator[@]}" ./test_module > observations.csv 2> run.log || exit_code=$?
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
[[ -s test.gcda ]] || { echo 'No runtime profile (test.gcda)' >&2; exit 1; }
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
    "${gcov[@]}" --json-format test.gcda
} > coverage.log 2>&1

shopt -s nullglob
archives=(*.gcov.json.gz)
(( ${#archives[@]} == 1 )) || { echo 'Expected one gcov JSON archive' >&2; exit 1; }
# Check source anchors before attributing recorded lines to functions.
anchors="$(jq -er '.targets[] | [.file, .line, .statement] | @tsv' "$config")"
while IFS=$'\t' read -r header line statement; do
    [[ $(sed -n "${line}p" "$root/$header") == *"$statement"* ]] || {
        echo "Product source differs: $header:$line" >&2
        exit 1
    }
done <<< "$anchors"

measured="$(gzip -dc -- "${archives[0]}" | jq -ce --arg root "$root" --slurpfile config "$config" '
    .files as $files
    | $config[0].targets | with_entries(
        .value as $t
        | [$files[] | select(.file == ($root + "/" + $t.file))] as $matches
        | if ($matches|length) > 1 then error("Ambiguous product header: " + $t.file) else . end
        | [($matches[0].lines // [])[] | select(.line_number == $t.line) | .count] as $counts
        | ($counts | add // 0) as $hits
        | .value = {file:$t.file, line:$t.line, line_hits:$hits,
                    status:(if ($counts|length)==0 then "NO_DATA"
                            elif $hits>0 then "EXECUTED" else "NO_HIT" end)})
')"

targets=$measured
coverage=INCOMPLETE
if jq -e 'all(.[]; .status == "EXECUTED")' >/dev/null <<< "$targets"; then coverage=CONFIRMED; fi
stop_progress
[[ $functional == PASS && $coverage == CONFIRMED && $report_status == GENERATED ]]
