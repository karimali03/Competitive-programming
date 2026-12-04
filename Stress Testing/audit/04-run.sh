#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/../.."
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
source_file='Stress Testing/audit/04-structures.cpp'
count=${1:-3000}

g++ -std=gnu++17 -O2 "$source_file" -o "$tmp/plain"
"$tmp/plain" "$count"
g++ -std=gnu++17 -O2 -DWIDE_INT "$source_file" -o "$tmp/wide"
"$tmp/wide" "$count"
clang++ -std=gnu++17 -O1 -g -DWIDE_INT -fsanitize=address,undefined \
    -fno-sanitize-recover=all -fno-omit-frame-pointer "$source_file" -o "$tmp/sanitized"
ASAN_OPTIONS=detect_leaks=0 "$tmp/sanitized" "$count"
