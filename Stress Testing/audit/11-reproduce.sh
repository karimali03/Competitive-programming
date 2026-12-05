#!/usr/bin/env bash
set -euo pipefail
repo=$(cd "$(dirname "$0")/../.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
cd "$repo"
git archive 481b989 'templates/11- Trees' | tar -x -C "$tmp"
old="$tmp/templates/11- Trees"
new="templates/11- Trees"
src="Stress Testing/audit/11-regressions.cpp"

ulimit -s unlimited
g++ -std=gnu++17 -O2 -fwrapv -w -I"$old" "$src" -o "$tmp/old"
g++ -std=gnu++17 -O2 -I"$new" "$src" -o "$tmp/new"
clang++ -std=gnu++17 -O1 -g -fsanitize=undefined -fno-sanitize-recover=all \
    -Wno-return-type -I"$old" "$src" -o "$tmp/old-ubsan"
for test in lifting lca_sum hash sums color_zero reroot_output; do
    if "$tmp/old" "$test"; then
        echo "Expected baseline failure for $test" >&2
        exit 1
    else
        test "$?" -eq 1
    fi
    "$tmp/new" "$test"
done
for test in lca_sum hash sums; do
    if "$tmp/old-ubsan" "$test" > "$tmp/ubsan.log" 2>&1; then
        echo "Expected baseline overflow for $test" >&2
        exit 1
    fi
    grep -m1 'runtime error: signed integer overflow' "$tmp/ubsan.log"
done
if "$tmp/old-ubsan" sack_capacity > "$tmp/ubsan.log" 2>&1; then
    echo "Expected baseline bucket overrun" >&2
    exit 1
fi
grep -m1 'runtime error: index .* out of bounds' "$tmp/ubsan.log"
"$tmp/new" sack_capacity

# Enable the old sketch's documented node-selection line in its intended paste context.
sed 's@// dp\[1\] = value\[u\];@dp[1] = value[u];@' "$old/merge subtrees.cpp" > "$tmp/merge.cpp"
cat > "$tmp/knapsack.cpp" <<'CPP'
#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using vi=vector<int>;
int main(){
    int n=2,k=2;
    vector<vi> g={{1},{0}};
    vector<ll> value={-5,2};
#include "merge.cpp"
    auto ans=dfs(0,-1);
    cout << "expected both selected with weight -3, got " << ans[2] << '\n';
    return ans[2]!=-3;
}
CPP
g++ -std=gnu++17 -O2 "$tmp/knapsack.cpp" -o "$tmp/knapsack"
if "$tmp/knapsack"; then
    echo "Expected baseline failure for tree knapsack" >&2
    exit 1
else
    test "$?" -eq 1
fi
echo "PASS Trees: reproduced eight baseline defects, including four UBSan failures"
