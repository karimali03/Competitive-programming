#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
folder='templates/12- general ideas'

for name in diagonal 'min cost'; do
    git show "481b989:$folder/$name.cpp" > "$work/$name.cpp"
    if g++ -std=gnu++17 -fsyntax-only "$work/$name.cpp" 2> "$work/compiler.log"; then
        echo "Expected compile error for $name.cpp" >&2
        exit 1
    fi
    grep -m1 'error:' "$work/compiler.log"
done

{
    cat <<'CPP'
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char**) {
    vector<long long> a = argc == 1 ? vector<long long>{LLONG_MAX, LLONG_MAX}
                                    : vector<long long>{LLONG_MIN, LLONG_MAX};
    vector<long long> new_a(a.size());
    long long K = argc == 1 ? 1 : 0;
    int L = 0, R = 1;
CPP
    sed -n '/^    long long cost = 0;/,/^    }$/p' "$work/min cost.cpp"
    printf '    cout << cost << "\\n";\n}\n'
} > "$work/replay.cpp"
clang++ -std=gnu++17 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all \
    "$work/replay.cpp" -o "$work/replay"
for mode in step cost; do
    args=()
    if [[ $mode == cost ]]; then args+=("cost"); fi
    if ASAN_OPTIONS=detect_leaks=0 "$work/replay" "${args[@]}" > "$work/runtime.log" 2>&1; then
        echo "Expected signed overflow in original $mode arithmetic" >&2
        exit 1
    fi
    grep -m1 'runtime error: signed integer overflow' "$work/runtime.log"
done
echo 'PASS 2 baseline compile failures and 2 arithmetic overflows'
