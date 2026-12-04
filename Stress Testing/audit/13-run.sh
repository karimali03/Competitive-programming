#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname -- "$0")/../.."

work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
template='templates/01- Notes/main.cpp'
source='Stress Testing/audit/13-games.cpp'

if [[ ${1:-} == --baseline ]]; then
    git show '481b989:templates/13 - Game Theory/Strategy-Stealing Argument.cpp' > "$work/old.cpp"
    if g++ -std=gnu++17 -fsyntax-only "$work/old.cpp" 2> "$work/diagnostics"; then
        echo 'Unexpected baseline compilation success' >&2
        exit 1
    fi
    cat "$work/diagnostics"
    echo 'PASS original strategy-stealing prose compilation failure reproduced'
    shift
fi

for mode in plain wide sanitized; do
    sed '/^void solve[[:space:]]*(/,$d' "$template" > "$work/preamble.hpp"
    if [[ $mode == plain ]]; then
        sed -i '/^#define int long long$/d' "$work/preamble.hpp"
    fi
    flags=(-O2)
    compiler=g++
    if [[ $mode == sanitized ]]; then
        compiler=clang++
        flags=(-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    else
        for snippet in 'templates/13 - Game Theory/'*.cpp; do
            g++ -std=gnu++17 -fsyntax-only -include "$work/preamble.hpp" "$snippet"
        done
        echo "PASS Game Theory $mode individual syntax checks"
    fi
    "$compiler" -std=gnu++17 "${flags[@]}" -Wno-return-type -I "$work" "$source" -o "$work/games"
    echo "Game Theory $mode"
    ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0} "$work/games" "${1:-1}" "${2:-4000}"
done
