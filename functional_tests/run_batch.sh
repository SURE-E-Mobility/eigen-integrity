#!/usr/bin/env bash
# Run a named selection in order and package only this batch's evidence.
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd -P)"
cd "$root"
if (( $# == 0 )); then
    set -- half_float bfloat16_float adjoint product_symm product_extra cholesky qr_colpivoting array_cwise packetmath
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
printf '%s\0' "$batch/revision.txt" "$batch/results.tsv" "$batch"/*.log >> "$list"
tar -czf "$out" --null -T "$list"
gzip -t "$out"
cat "$batch/results.tsv"
printf '\nEvidence: %s\n' "$out"
if command -v wslpath >/dev/null; then wslpath -w "$out" || true; fi
if (( status )); then echo 'Review the non-passing rows and the attached logs.' >&2; fi
exit "$status"
