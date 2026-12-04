#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
preamble='templates/01- Notes/main.cpp'
folder='templates/12- general ideas'

for mode in plain wide; do
    mkdir "$work/$mode"
    sed '/^void solve[[:space:]]*(/,$d' "$preamble" > "$work/$mode/acpc-preamble.hpp"
    if [[ $mode == plain ]]; then
        sed -i '/^#define int long long$/d' "$work/$mode/acpc-preamble.hpp"
    fi
    for file in "$folder"/*.cpp; do
        g++ -std=gnu++17 -include "$work/$mode/acpc-preamble.hpp" -fsyntax-only "$file"
    done
    g++ -std=gnu++17 -O2 -I "$work/$mode" 'Stress Testing/audit/12-general.cpp' -o "$work/test"
    "$work/test"
    clang++ -std=gnu++17 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
        -I "$work/$mode" 'Stress Testing/audit/12-general.cpp' -o "$work/san"
    ASAN_OPTIONS=detect_leaks=0 "$work/san"
done
