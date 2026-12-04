#!/usr/bin/env bash
set -euo pipefail

root=$(git rev-parse --show-toplevel)
cd "$root"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
preamble=${ACPC_PREAMBLE:-templates/01- Notes/main.cpp}
src='Stress Testing/audit/02-bitwise.cpp'
mkdir -p "$work"/{plain,wide}
sed '/^void solve[[:space:]]*(/,$d' "$preamble" > "$work/wide/02-preamble.hpp"
sed '/^#define int long long/d' "$work/wide/02-preamble.hpp" > "$work/plain/02-preamble.hpp"

for mode in plain wide; do
    for snippet in 'templates/02- Bitwise/'*.cpp; do
        g++ -std=gnu++17 -fsyntax-only -include "$work/$mode/02-preamble.hpp" "$snippet"
    done
    g++ -std=gnu++17 -O2 -Wno-return-type -I"$work/$mode" "$src" -o "$work/$mode/test"
    "$work/$mode/test"
    clang++ -std=gnu++17 -O1 -g -Wno-return-type -fsanitize=address,undefined \
        -fno-sanitize-recover=all -I"$work/$mode" "$src" -o "$work/$mode/sanitized"
    ASAN_OPTIONS=detect_leaks=0 "$work/$mode/sanitized"
done
printf '%s\n' 'PASS 16 standalone GNU C++17 syntax checks'
