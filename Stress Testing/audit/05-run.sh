#!/usr/bin/env bash
set -eu
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
cd -- "$root"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
source='Stress Testing/audit/05-dp.cpp'
for mode in native macro sanitize; do
    sed '/^void solve[[:space:]]*(/,$d' 'templates/01- Notes/main.cpp' > "$work/preamble.hpp"
    if [[ $mode == native ]]; then
        sed -i '/^[[:space:]]*#define[[:space:]]\+int[[:space:]]/d' "$work/preamble.hpp"
    fi
    if [[ $mode == sanitize ]]; then
        clang++ -std=gnu++17 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
            -fno-omit-frame-pointer -Wno-return-type -I "$work" "$source" -o "$work/dp"
    else
        g++ -std=gnu++17 -O2 -Wno-return-type -I "$work" "$source" -o "$work/dp"
    fi
    echo "$mode"
    ASAN_OPTIONS=detect_leaks=0 "$work/dp" "${1:-3000}" "${2:-1}"
done
