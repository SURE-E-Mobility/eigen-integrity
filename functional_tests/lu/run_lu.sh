#!/usr/bin/env bash
set -e

module_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
exec python3 "$module_dir/run_lu.py"
