#!/usr/bin/env bash
# Run a named selection in order and package only this batch's evidence.
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd -P)"
cd "$root"
batch_number=0
target_count=0
if (( $# == 0 )); then
    set -- half_float bfloat16_float adjoint product_symm product_extra cholesky qr_colpivoting array_cwise packetmath
elif [[ $# == 1 && $1 == --batch17 ]]; then
    batch_number=17
    set -- resize smallvectors miscmatrices diagonal diagonalmatrices block nullary \
        array_for_matrix array_cwise triangular permutationmatrices householder qr_colpivoting cholesky
elif [[ $# == 1 && $1 == --batch18 ]]; then
    batch_number=18
    target_count=114
    set -- lu_preallocated half_float bfloat16_float ref selfadjoint array_reverse \
        conservative_resize block evaluators blasutil nullary basicstuff jacobisvd array_cwise packetmath_neon
elif [[ $# == 1 && $1 == --batch19 ]]; then
    batch_number=19
    target_count=33
    set -- lu_preallocated packetmath_neon special_numbers array_cwise jacobisvd
elif [[ $# == 1 && $1 == --batch20 ]]; then
    batch_number=20
    target_count=88
    set -- bfloat16_float half_float array_cwise rand \
        dynalloc dense_storage blasutil packetmath_neon \
        stable_norm adjoint diagonal resize commainitializer constructor \
        rvalue_types basicstuff mapstride selfadjoint product_small permutationmatrices
fi
for tool in jq tar gzip tee; do
    command -v "$tool" >/dev/null || { echo "Missing command: $tool" >&2; exit 2; }
done
declare -A selected=()
for name in "$@"; do
    [[ "$name" =~ ^[a-zA-Z0-9_]+$ ]] &&
        jq -e --arg name "$name" '.[$name] | type == "object" and .blocked_reason == null' \
            functional_tests/cases.json >/dev/null ||
        { echo "Unknown or blocked test: $name" >&2; exit 2; }
    [[ -z ${selected[$name]+x} ]] || { echo "Duplicate test: $name" >&2; exit 2; }
    selected[$name]=1
done

mkdir -p report/batches
batch=$(mktemp -d "report/batches/batch_$(date +%Y%m%d)_XXXXXXXX")
out="$HOME/Eigen_coverage_${batch##*/}.tar.gz"
list="$batch/files.list"
: > "$list"
git rev-parse HEAD > "$batch/revision.txt" || echo unknown > "$batch/revision.txt"
printf 'test\trun\tbuild\tfunctional\tcoverage\treport\tobservations\tpassed\n' > "$batch/results.tsv"
printf 'Batch directory: %s/%s\n' "$root" "$batch"
status=0
index=0
for name in "$@"; do
    printf '\n=== [%d/%d] %s ===\n' "$((++index))" "$#" "$name"
    log="$batch/$name.log"
    bash functional_tests/run_tests.sh "$name" | tee "$log" || status=1
    # No lookup by modification time. An older passing run must never be used.
    path=$(sed -n 's/^Result directory: //p' "$log")
    run=${path##*/}
    if [[ $run =~ ^run_[[:alnum:]]+$ && "$path" == "$root/report/$name/$run" && -d "$path" ]]; then
        dir="report/$name/$run"
        find "$dir" -maxdepth 1 -type f \( -name summary.json -o -name cases.json \
            -o -name '*.log' -o -name '*.gcov.json.gz' -o -name observations.csv \) -print0 >> "$list"
        if [[ -s "$dir/summary.json" ]] && jq -er --arg name "$name" --arg run "$run" '
            select(.test == $name) |
            [$name,$run,.build,.functional,.coverage,.report,.observations,.passed] | @tsv
        ' "$dir/summary.json" >> "$batch/results.tsv"; then
            if ! jq -e '.build == "PASS" and .functional == "PASS" and .report == "GENERATED"
                and (.coverage == "CONFIRMED" or .coverage == "NOT_APPLICABLE")' "$dir/summary.json" >/dev/null; then
                status=1
            fi
            continue
        fi
    fi
    printf '%s\t-\tNO_SUMMARY\t-\t-\t-\t-\t-\n' "$name" >> "$batch/results.tsv"
    status=1
done
if (( target_count > 0 )); then
    # Join only the new IDs to the runs just completed. A missing result
    # must stay visible even when compilation stopped before summary.json.
    trace="$batch/targets.tsv"
    printf 'test\trun\tfunction_id\ttarget\tstatus\tline\tline_hits\n' > "$trace"
    while IFS=$'\t' read -r name run rest; do
        [[ $name == test ]] && continue
        summary="report/$name/$run/summary.json"
        if [[ $run == - || ! -s "$summary" ]]; then summary=/dev/null; fi
        jq -r --arg name "$name" --arg run "$run" --argjson batch "$batch_number" --slurpfile result "$summary" '
            .[$name].targets | to_entries[] | select(.value.function_id != null)
            | select((.value.batch // 18) == $batch)
            | ($result[0].targets[.key] // {}) as $hit
            | [$name, $run, .value.function_id, .key, ($hit.status // "NO_RESULT"),
               ($hit.line // .value.line), ($hit.line_hits // "-")] | @tsv
        ' functional_tests/cases.json >> "$trace"
    done < "$batch/results.tsv"
    printf '%s\0' "$trace" >> "$list"
    awk -F '\t' -v batch="$batch_number" -v expected_ids="$target_count" 'NR>1 {
        if (ids[$3]++) {duplicate++; next}
        total++
        if ($5=="EXECUTED") hits++; else print $3, $1, $4, $5, "line", $6
    } END {
        printf "Batch %d new target locations: %d/%d EXECUTED, %d duplicate IDs\n",batch,hits,total,duplicate
        if (total!=expected_ids || duplicate || hits!=total) exit 1
    }' "$trace" || status=1
fi
printf '%s\0' "$batch/revision.txt" "$batch/results.tsv" "$batch"/*.log >> "$list"
tar -czf "$out" --null -T "$list"
gzip -t "$out"
cat "$batch/results.tsv"
if (( batch_number )); then
    # Print only diagnostics from this invocation for users without file transfer.
    expected=$(jq -er '[$ARGS.positional[] as $name | .[$name] |
        .repeats as $repeats | .suites[] | (if .once then 1 else $repeats end) *
        ([.checks[] | if type=="object" then (.occurrences // 1) else 1 end] | add)] | add' \
        --args "$@" < functional_tests/cases.json)
    awk -F '\t' -v batch_number="$batch_number" -v expected="$expected" 'NR>1 {total+=$7; passed+=$8; if ($3=="PASS" && $4=="PASS") ok++}
        END {printf "Batch %d: %d/%d functional PASS, %d/%d passed, %d comparisons recorded\n",
             batch_number,ok,NR-1,passed,expected,total}' "$batch/results.tsv"
    while IFS=$'\t' read -r name run build functional coverage report rest; do
        [[ $name == test ]] && continue
        if [[ $run == - ]]; then echo "$name: missing summary"; continue; fi
        dir="report/$name/$run"
        if [[ $build != PASS ]]; then
            echo "$name: build errors"
            grep -m 3 -E 'error:|undefined reference|Killed' "$dir/build.log" | cut -c1-450 || true
            continue
        fi
        if [[ $functional != PASS ]]; then
            jq -r --arg name "$name" '"\($name): exit=\(.exit_code), recorded=\(.observations), passed=\(.passed)"' "$dir/summary.json"
            if [[ -s "$dir/run.log" ]]; then
                head -n 3 "$dir/run.log" | cut -c1-450
            fi
            if [[ -s "$dir/observations.csv" ]] && grep -q ',FAIL' "$dir/observations.csv"; then
                echo "$name: first failed comparisons"
                grep -m 3 ',FAIL' "$dir/observations.csv" | cut -c1-300 || true
            fi
        fi
        if [[ $coverage != CONFIRMED ]]; then
            jq -r --arg name "$name" '(.targets // {}) | to_entries[] | select(.value.status!="EXECUTED")
                | [$name,.key,.value.file,.value.line,.value.status] | @tsv' "$dir/summary.json"
        fi
        if [[ $report != GENERATED && -s "$dir/report.log" ]]; then tail -n 3 "$dir/report.log"; fi
    done < "$batch/results.tsv"
fi
printf '\nEvidence: %s\n' "$out"
if command -v wslpath >/dev/null; then wslpath -w "$out" || true; fi
if (( status )); then echo 'Review the non-passing rows and the attached logs.' >&2; fi
exit "$status"
