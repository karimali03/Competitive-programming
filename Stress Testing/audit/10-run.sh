#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
cd "$root"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
preamble='templates/01- Notes/main.cpp'
sed '/^void solve[[:space:]]*(/,$d' "$preamble" > "$work/wide.hpp"
sed '/^#define int long long/d' "$work/wide.hpp" > "$work/plain.hpp"
source='Stress Testing/audit/10-strings.cpp'

for mode in plain wide sanitized; do
    options=(-std=gnu++17 -O2 -Wno-return-type)
    compiler=g++
    header=$mode
    if [[ $mode == sanitized ]]; then
        options=(-std=gnu++17 -O1 -g -Wno-return-type -Wno-unqualified-std-cast-call \
                 -fsanitize=address,undefined -fno-sanitize-recover=all)
        compiler=clang++
        header=wide
    fi
    cp "$work/$header.hpp" "$work/preamble.hpp"
    "$compiler" "${options[@]}" -I "$work" "$source" -o "$work/check"
    echo "$compiler $mode"
    ASAN_OPTIONS=detect_leaks=0 "$work/check" "${1:-4000}" "${2:-1}"
done

count=0
for header in plain wide; do
    g++ -std=gnu++17 -x c++-header "$work/$header.hpp"
    while IFS= read -r -d '' snippet; do
        g++ -std=gnu++17 -include "$work/$header.hpp" -fsyntax-only -Wfatal-errors "$snippet"
        count=$((count + 1))
    done < <(find 'templates/10- String Processing' -name '*.cpp' -print0)
done
echo "PASS $count standalone paste-context syntax checks"
