#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
mkdir -p "$work/baseline/Stress Testing/audit"
git archive 481b989 'templates/01- Notes/main.cpp' 'templates/03- Combinatorics' \
    | tar xf - -C "$work/baseline"
source='Stress Testing/audit/03-regressions.cpp'
cp "$source" "$work/baseline/$source"
export ASAN_OPTIONS=detect_leaks=0
check_mode() {
    local mode=$1
    shift
    local -a flags=()
    if [[ $mode == plain ]]; then flags+=(-DPLAIN_INT); fi
    local -a cc=(clang++ -std=gnu++17 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all)
    "${cc[@]}" "${flags[@]}" "$source" -o "$work/fixed"
    "${cc[@]}" "${flags[@]}" "$work/baseline/$source" -o "$work/old"
    for name; do
        if "$work/old" "$name" > "$work/old.log" 2>&1; then
            echo "Expected a baseline failure in $mode for $name" >&2
            return 1
        fi
        cat "$work/old.log"
        "$work/fixed" "$name"
        echo "PASS baseline-fails fixed-passes $mode $name"
    done
}

check_mode plain trial residue
check_mode wide exact valuation unbounded width shift empty bayes bayes_day bayes_prior

awk '/^void solve/ {exit} {print}' "$work/baseline/templates/01- Notes/main.cpp" > "$work/preamble.hpp"
for file in 'combinatorics laws.cpp' 'count groups.cpp' 'motzkin_numbers.cpp' 'Probability/EV.cpp'; do
    if g++ -std=gnu++17 -fsyntax-only -include "$work/preamble.hpp" \
        "$work/baseline/templates/03- Combinatorics/$file" > "$work/old.log" 2>&1; then
        echo "Expected a baseline compile failure for $file" >&2
        exit 1
    fi
    head -n 2 "$work/old.log"
    g++ -std=gnu++17 -fsyntax-only -include "$work/preamble.hpp" "templates/03- Combinatorics/$file"
    echo "PASS baseline-fails fixed-passes compile $file"
done
