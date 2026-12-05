#!/usr/bin/env bash
set -eu

if (( $# < 4 || $# > 6 )) || [[ ! ${5:-0} =~ ^(0|[1-9][0-9]*)$ || ! ${6:-1} =~ ^(0|[1-9][0-9]*)$ ]]; then
    echo 'Usage: stress.sh SOL BRUTE GEN CHECKER [COUNT=0] [FIRST_SEED=1]' >&2
    echo 'Source names omit .cpp. A count of 0 runs until a failure.' >&2
    exit 2
fi

count=${5:-0}
seed=${6:-1}
max_seed=9223372036854775807
if [[ $((count)) != "$count" || $((seed)) != "$seed" ]] ||
    (( count < 0 || seed < 0 || (count > 0 && count - 1 > max_seed - seed) )); then
    echo 'Count and seed range must fit signed 64-bit arithmetic.' >&2
    exit 2
fi

work=$(mktemp -d "${TMPDIR:-/tmp}/cp-stress.XXXXXX")
work=$(cd -- "$work" && pwd)
keep_failure=0
cleanup() {
    if (( keep_failure )); then
        echo "Reproduction files and binaries: $work" >&2
    else
        rm -rf -- "$work"
    fi
}
trap cleanup EXIT

"${CXX:-g++}" -std=gnu++17 -O2 "$1.cpp" -o "$work/sol"
"${CXX:-g++}" -std=gnu++17 -O2 "$2.cpp" -o "$work/brute"
"${CXX:-g++}" -std=gnu++17 -O2 "$3.cpp" -o "$work/gen"
"${CXX:-g++}" -std=gnu++17 -O2 "$4.cpp" -o "$work/chk"
cd -- "$work"

for ((i=0; count == 0 || i < count; ++i)); do
    keep_failure=1
    : > "$work/out.txt"
    : > "$work/ans.txt"
    if ! "$work/gen" "$seed" > "$work/in.txt"; then
        echo "Generator failed on seed $seed" >&2
        exit 2
    fi
    if ! "$work/sol" < "$work/in.txt" > "$work/out.txt"; then
        echo "Solution failed on seed $seed" >&2
        exit 2
    fi
    if ! "$work/brute" < "$work/in.txt" > "$work/ans.txt"; then
        echo "Brute force failed on seed $seed" >&2
        exit 2
    fi
    if ! "$work/chk" "$work/in.txt" "$work/out.txt" "$work/ans.txt"; then
        echo "Checker rejected seed $seed" >&2
        cat "$work/in.txt"
        exit 1
    fi

    keep_failure=0
    echo "AC $seed"
    if (( count && i == count - 1 )); then
        break
    fi
    if (( seed == max_seed )); then
        echo 'Exhausted the signed 64-bit seed range.' >&2
        exit 2
    fi
    ((++seed))
done
