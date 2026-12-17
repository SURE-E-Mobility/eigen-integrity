#!/usr/bin/env bash
set -euo pipefail

test_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
report_dir="$test_dir/../report"
requested="${1:-all}"
if (( $# > 1 )); then
    printf 'Usage: %s [all|test_name]\n' "$0" >&2
    exit 2
fi
command -v jq >/dev/null || { echo 'jq is required (Ubuntu: sudo apt install jq).' >&2; exit 1; }

# Match the comparison count displayed by run_tests.sh.
comparison_count='.repeats as $repeat_count
    | [.suites[] | (if .once then 1 else $repeat_count end) *
       ([.checks[] | if type == "object" then (.occurrences // 1) else 1 end] | add)]
    | add | select(. > 0)'
plan="$(jq -er --arg name "$requested" "
    to_entries[] | select(\$name == \"all\" or .key == \$name)
    | [.key, (.value | $comparison_count)] | @tsv
" "$test_dir/cases.json")" || {
    printf 'No test configuration found for %s.\n' "$requested" >&2
    exit 2
}

# The runner changes into its run directory before it builds or starts QEMU.
runner_pids=()
if command -v pgrep >/dev/null; then
    mapfile -t runner_pids < <(pgrep -f '(^|[ /])run_tests\.sh([[:space:]]|$)' || true)
fi

show_row() {
    local name="$1" total="$2" candidate latest='' pid phase='NO_LOG'
    local build='-' functional='-' coverage='-' report='-' compare="-/$total"
    local snapshot='' summary='' recorded='-' passed='-' failed='-' exit_code='-'
    local csv_count csv_passed

    for candidate in "$report_dir/$name"/run_*; do
        [[ -d "$candidate" ]] || continue
        if [[ -z "$latest" || "$candidate" -nt "$latest" ]]; then latest="$candidate"; fi
    done

    if [[ -n "$latest" ]]; then
        total="$(jq -er "$comparison_count" "$latest/cases.json" 2>/dev/null)" || total='-'
        phase='NO_SUMMARY'
        if summary="$(jq -er 'select(.build and .functional and .coverage and .report)
            | [.build, .functional, .coverage, .report, (.exit_code // "-"),
               (.observations // "-"), (.passed // "-")] | @tsv' "$latest/summary.json" 2>/dev/null)"; then
            IFS=$'\t' read -r build functional coverage report exit_code recorded passed <<< "$summary"
            phase='FINISHED'
            if [[ "$exit_code" == 130 || "$exit_code" == 143 ]]; then phase='INTERRUPTED'; fi
        else
            for pid in "${runner_pids[@]}"; do
                if [[ "/proc/$pid/cwd" -ef "$latest" ]]; then
                    if [[ -e "$latest/observations.csv" ]]; then
                        build='PASS'
                        if [[ -e "$latest/coverage.log" ]]; then phase='COVERAGE'
                        elif [[ -e "$latest/report.log" ]]; then phase='REPORT'
                        else phase='RUNNING'
                        fi
                    else
                        phase='BUILDING'
                    fi
                    break
                fi
            done
        fi

        if [[ -s "$latest/observations.csv" ]]; then
            snapshot="$(awk -F, 'NR > 1 && $NF ~ /^(PASS|FAIL)\r?$/ {
                n++; if ($NF ~ /^PASS/) p++
            } END { print n+0, p+0 }' "$latest/observations.csv")"
            read -r csv_count csv_passed <<< "$snapshot"
            # On an interrupt, summary.json can be written before the runner counts its CSV rows.
            if [[ "$recorded" == '-' ]] || (( csv_count > recorded )); then
                recorded="$csv_count"
                passed="$csv_passed"
            fi
        fi
        if [[ "$recorded" != '-' && "$passed" != '-' ]]; then failed=$((recorded - passed)); fi
        compare="$recorded/$total"
        if [[ "$recorded" != '-' && "$total" != '-' ]]; then
            compare+=" ($((100 * recorded / total))%)"
        fi
    fi

    printf '%-22s %-12s %-18s %6s %6s %-5s %-10s %-13s %-13s %s\n' \
        "$name" "$phase" "$compare" "$passed" "$failed" "$build" "$functional" "$coverage" "$report" "${latest##*/}"
}

printf '%-22s %-12s %-18s %6s %6s %-5s %-10s %-13s %-13s %s\n' \
    TEST STATE COMPARISONS PASS FAIL BUILD FUNCTIONAL COVERAGE XLSX RUN
while IFS=$'\t' read -r name count; do
    show_row "$name" "$count"
done <<< "$plan"
