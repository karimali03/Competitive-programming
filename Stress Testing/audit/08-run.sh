#!/usr/bin/env bash
set -euo pipefail
ulimit -c 0

cd -- "$(dirname -- "$0")/../.."
build=$(mktemp -d)
trap 'rm -rf -- "$build"' EXIT
includes='templates/08- Range Queries'
stress='Stress Testing/audit/08-range.cpp'
regressions='Stress Testing/audit/08-regressions.cpp'
flags=(-std=gnu++17 -Wno-return-type -I "$includes")
sanitize=(-fsanitize=address,undefined -fno-sanitize-recover=all)

g++ "${flags[@]}" -O2 "$stress" -o "$build/contest"
"$build/contest"
g++ "${flags[@]}" -O2 -DPLAIN_INT "$stress" -o "$build/plain"
"$build/plain"
ASAN_OPTIONS="${ASAN_OPTIONS:-detect_leaks=0}"
export ASAN_OPTIONS
clang++ "${flags[@]}" "${sanitize[@]}" -O1 -g "$stress" -o "$build/sanitized"
"$build/sanitized"
clang++ "${flags[@]}" "${sanitize[@]}" -O1 -g "$regressions" -o "$build/regressions"

tests=(merge max-sub iter-sub sqrt-stale sqrt-negative min-search
       search-negative-one extrema-update iter-extrema-identity rect mo-repeat
       lazy-rebuild lazy-sub-rebuild lifting-dummy ordered-overlarge lazy-min-identity
       lazy-min-rebuild ap-overflow ap-offset-overflow ap-rebuild affine-rebuild dyadic-identity sparse-assign-zero)
for name in "${tests[@]}"; do "$build/regressions" "$name"; done
printf '%s retained counterexamples passed\n' "${#tests[@]}"
