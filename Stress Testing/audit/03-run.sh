#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
source='Stress Testing/audit/03-combinatorics.cpp'
for mode in wide plain; do
    flags=()
    if [[ $mode == plain ]]; then flags+=(-DPLAIN_INT); fi
    g++ -std=gnu++17 -Wno-return-type -O2 "${flags[@]}" "$source" -o "$work/gnu"
    echo "GNU $mode"
    "$work/gnu" "${1:-3000}" "${2:-1}"
    clang++ -std=gnu++17 -Wno-return-type -O1 -g -fsanitize=address,undefined \
        -fno-sanitize-recover=all -fno-omit-frame-pointer "${flags[@]}" "$source" -o "$work/san"
    echo "Clang ASan/UBSan $mode"
    ASAN_OPTIONS=detect_leaks=0 "$work/san" "${1:-3000}" "${2:-1}"
done

g++ -std=gnu++17 -O2 'templates/03- Combinatorics/motzkin_numbers.cpp' -o "$work/motzkin"
printf '7\n0 1 2 3 4 5 6\n' | "$work/motzkin" > "$work/got.txt"
printf '1\n1\n2\n4\n9\n21\n51\n' | diff -u - "$work/got.txt"
"$work/motzkin" < /dev/null > "$work/got.txt"
test ! -s "$work/got.txt"
echo 'PASS standalone Motzkin CLI'
