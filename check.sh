#!/usr/bin/env bash
# Compatibility wrapper around the Makefile runner.
#
#   ./check.sh 03            # make check EX=03
#   ./check.sh 03 --ref      # make check EX=03 MODE=ref
#   ./check.sh all           # make check-all
#   ./check.sh all --ref     # make check-all-ref
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
target=""
mode="user"

for arg in "$@"; do
    case "$arg" in
        --ref) mode="ref" ;;
        *)
            if [[ -n "$target" ]]; then
                echo "Unexpected argument: $arg" >&2
                exit 1
            fi
            target="$arg"
            ;;
    esac
done

target="${target:-all}"
exec make -C "$ROOT" --no-print-directory check EX="$target" MODE="$mode"
