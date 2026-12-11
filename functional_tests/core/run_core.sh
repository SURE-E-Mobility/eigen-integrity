#!/usr/bin/env bash
set -e

module_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$module_dir/../run_module.sh" "$module_dir"
