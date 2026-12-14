#!/usr/bin/env bash
set -e

if (( $# != 0 )); then
    printf 'Usage: %s\n' "$0" >&2
    exit 2
fi
module_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$module_dir/../run_module.sh" "$module_dir"
