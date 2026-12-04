#!/usr/bin/env bash
set -euo pipefail
repo=$(cd "$(dirname "$0")/../.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
cd "$repo"

src="Stress Testing/audit/11-trees.cpp"
inc="templates/11- Trees"
seed_count=${1:-4000}
first_seed=${2:-1}
for compiler in plain wide sanitized-plain sanitized-wide; do
    flags=(-std=gnu++17 -I"$inc")
    cxx=g++
    case "$compiler" in
        plain) flags+=(-O2) ;;
        wide) flags+=(-O2 -DTREE_WIDE) ;;
        sanitized-plain|sanitized-wide)
            cxx=clang++
            flags+=(-O1 -g -fsanitize=address,undefined
                    -fno-sanitize-recover=all -fno-omit-frame-pointer)
            if [[ "$compiler" == sanitized-wide ]]; then flags+=(-DTREE_WIDE); fi ;;
    esac
    "$cxx" "${flags[@]}" "$src" -o "$tmp/trees"
    echo "Trees $compiler"
    ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0} "$tmp/trees" "$seed_count" "$first_seed"
done
