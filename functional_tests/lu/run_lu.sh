#!/usr/bin/env bash
set -e

module_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
case "${1:-}" in
    "") exec bash "$module_dir/../run_module.sh" "$module_dir" ;;
    --original-determinant)
        exec bash "$module_dir/../run_module.sh" "$module_dir" "$module_dir/cases_determinant.json"
        ;;
    *)
        printf 'Usage: %s [--original-determinant]\n' "$0" >&2
        exit 2
        ;;
esac
