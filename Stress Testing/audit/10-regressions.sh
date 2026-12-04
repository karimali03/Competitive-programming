#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
cd "$root"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT

prefix='templates/10- String Processing'
if [[ ${1:-} == baseline ]]; then
    baseline=1
    git archive 481b989 "$prefix" 'templates/01- Notes/main.cpp' | tar -xf - -C "$work"
    tree=$work
else
    baseline=0
    tree=$root
fi
sed '/^void solve[[:space:]]*(/,$d' "$tree/templates/01- Notes/main.cpp" > "$work/wide.hpp"
sed '/^#define int long long/d' "$work/wide.hpp" > "$work/plain.hpp"
cp "$work/plain.hpp" "$work/preamble.hpp"
# Reuse the precompiled plain header across the focused test builds.
clang++ -std=gnu++17 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all \
    -x c++-header "$work/preamble.hpp" -o "$work/plain.pch"
export ASAN_OPTIONS=detect_leaks=0
source='Stress Testing/audit/10-regressions.cpp'
for case_id in {1..13}; do
    clang++ -std=gnu++17 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all \
        -include-pch "$work/plain.pch" -I "$work" -I "$tree/$prefix" \
        -DCASE="$case_id" "$source" -o "$work/case"
    status=0
    timeout 0.3s "$work/case" || status=$?
    if (( baseline )); then
        expected=1
    else
        expected=0
    fi
    if (( status != expected )); then
        echo "Regression $case_id exited $status, expected $expected" >&2
        exit 1
    fi
    echo "Regression $case_id expected exit $status"
done

for file in 'Hashing/gp hash.cpp' 'Hashing/xor hashing.cpp' 'perodic string.cpp'; do
    if [[ $file == 'Hashing/xor hashing.cpp' ]]; then mode=plain; else mode=wide; fi
    status=0
    g++ -std=gnu++17 -include "$work/$mode.hpp" -fsyntax-only -Wfatal-errors \
        "$tree/$prefix/$file" > "$work/diagnostic" 2>&1 || status=$?
    if (( baseline && status == 0 )) || (( !baseline && status != 0 )); then
        cat "$work/diagnostic" >&2
        echo "Unexpected compile status for $file ($mode): $status" >&2
        exit 1
    fi
    if (( baseline )); then cat "$work/diagnostic"; fi
    echo "$file ($mode) expected compile status $status"
done
