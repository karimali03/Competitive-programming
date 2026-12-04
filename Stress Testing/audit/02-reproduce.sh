#!/usr/bin/env bash
set -euo pipefail

root=$(git rev-parse --show-toplevel)
cd "$root"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
baseline='481b989'
path='templates/02- Bitwise'
mkdir "$work/old"
git archive "$baseline" "$path" | tar -xf - -C "$work/old"

cat > "$work/masks.cpp" <<'CPP'
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#ifdef SUBMASK_FIRST
#include "templates/02- Bitwise/submask.cpp"
#include "templates/02- Bitwise/masks.cpp"
#else
#include "templates/02- Bitwise/masks.cpp"
#include "templates/02- Bitwise/submask.cpp"
#endif
signed main() { return !(countSubmasksAtMost(3, 2) == 3 && extractRange(4, 1, 2) == 2); }
CPP
if g++ -std=gnu++17 -I"$work/old" -fsyntax-only "$work/masks.cpp" 2>"$work/old-masks.log"; then
    echo 'Expected redefinition with baseline co-paste' >&2
    exit 1
fi
grep -q 'redefinition.*lowBitsMask' "$work/old-masks.log"
grep -q 'redefinition.*isSubmask' "$work/old-masks.log"
for defines in -DMASKS_FIRST -DSUBMASK_FIRST; do
    g++ -std=gnu++17 "$defines" -I"$root" "$work/masks.cpp" -o "$work/masks"
    "$work/masks"
done

cat > "$work/fraction.cpp" <<'CPP'
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "templates/02- Bitwise/bin.cpp"
signed main() {
    std::cout << fractionToBinary(numeric_limits<long double>::quiet_NaN(), 3) << '\n';
}
CPP
g++ -std=gnu++17 -I"$work/old" "$work/fraction.cpp" -o "$work/old-fraction"
test "$("$work/old-fraction")" = '.000...'
g++ -std=gnu++17 -I"$root" "$work/fraction.cpp" -o "$work/fraction"
test "$("$work/fraction")" = 'Error'

cat > "$work/size.cpp" <<'CPP'
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "templates/02- Bitwise/bitset.cpp"
signed main() {
    try {
        possibleSubsetSums({}, LLONG_MAX);
    } catch (const length_error&) {
        return 0;
    }
    return 2;
}
CPP
san=(-std=gnu++17 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all)
clang++ "${san[@]}" -I"$work/old" "$work/size.cpp" -o "$work/old-size"
if ASAN_OPTIONS=detect_leaks=0 "$work/old-size" 2>"$work/old-size.log"; then
    echo 'Expected signed maxSum + 1 overflow in baseline' >&2
    exit 1
fi
grep -Fq 'signed integer overflow: 9223372036854775807 + 1' "$work/old-size.log"
clang++ "${san[@]}" -I"$root" "$work/size.cpp" -o "$work/size"
ASAN_OPTIONS=detect_leaks=0 "$work/size"
echo 'PASS 3 Bitwise baseline failure and fix pairs'
