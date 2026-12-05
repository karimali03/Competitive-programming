#!/usr/bin/env bash
set -euo pipefail
repo=$(cd -- "$(dirname -- "$0")/../.." && pwd)
cd -- "$repo"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT

seed_count=${1:-2000}
source='Stress Testing/audit/centroid.cpp'
preamble='templates/01- Notes/main.cpp'
for mode in plain wide sanitized-plain sanitized-wide; do
    sed '/^void solve[[:space:]]*(/,$d' "$preamble" > "$work/centroid-preamble.hpp"
    if [[ $mode == plain || $mode == sanitized-plain ]]; then
        sed -i '/^#define int long long/d' "$work/centroid-preamble.hpp"
    fi
    cxx=g++
    flags=(-O2)
    if [[ $mode == sanitized-* ]]; then
        cxx=clang++
        flags=(-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    fi
    "$cxx" -std=gnu++17 -Wno-return-type "${flags[@]}" -I"$work" "$source" -o "$work/centroid"
    echo "Centroid $mode"
    ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0} "$work/centroid" "$seed_count"
done
