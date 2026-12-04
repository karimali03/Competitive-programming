#!/usr/bin/env python3
"""Reproduce the DP counterexamples against the fetched audit baseline."""

import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]
BASE = "481b989"


def original(path):
    return subprocess.check_output(
        ["git", "show", f"{BASE}:templates/{path}"], cwd=ROOT, text=True
    )


PREAMBLE = original("01- Notes/main.cpp").split("void solve()", 1)[0]


def main():
    with TemporaryDirectory(prefix="acpc-dp-baseline-") as temp:
        source = Path(temp) / "base.cpp"
        binary = Path(temp) / "base"
        native = PREAMBLE.replace("#define int long long\n", "")
        compile_failures = [
            ("permutation.cpp", "redefinition", PREAMBLE),
            ("sos b-base.cpp", "was not declared", PREAMBLE),
            ("max subarray.cpp", "operator>>", PREAMBLE),
            ("2d.cpp", "no matching function", native),
            ("knapsack trick.cpp", "no matching function", native),
        ]
        for name, diagnostic, preamble in compile_failures:
            source.write_text(preamble + original(f"05- DP/{name}"))
            result = subprocess.run(
                ["g++", "-std=gnu++17", "-fsyntax-only", source],
                capture_output=True, text=True, timeout=30,
            )
            assert result.returncode and diagnostic in result.stderr, result.stderr
            print(f"{name}: expected compile failure")

        snippets = {
            "xy": "2d.cpp", "incr": "LIS.cpp", "base10": "dp digits.cpp",
            "binary_dp": "dp bits.cpp", "dag": "dp_dag.cpp",
            "bag": "knapsack trick.cpp", "dnc": "D&C.cpp",
            "interval": "Knuth.cpp", "subarray": "max subarray.cpp",
        }
        bundled = PREAMBLE + """
// Original max-subarray example expects the contest's vector-input shorthand.
istream& operator>>(istream& in, vi& v) {
    for (int& x : v) in >> x;
    return in;
}
"""
        for scope, name in snippets.items():
            src = original(f"05- DP/{name}")
            if scope == "interval":
                # Use the supplied cost hook to check the old finite sentinel.
                src = src.replace("return 0; // Placeholder", "return LLONG_MAX;")
            bundled += f"namespace {scope} {{\n{src}\n}}\n"
        bundled += """
signed main(signed argc, char** argv) {
    string test = argv[1];
    if (test == "2d") {
        xy::init(); cout << xy::dp[60][60] << '\\n';
    } else if (test == "lis-empty" || test == "lis-max") {
        vi a;
        if (test == "lis-max") a.push_back(INT_MAX);
        cout << incr::calcLIS(a).size() << '\\n';
    } else if (test == "lis-min") {
        vi a={INT_MIN};
        cout << incr::lengthOfLIS(a) << ' ' << a.size() << '\\n';
    } else if (test == "lis-capacity") {
        vi a(2501,0);
        cout << incr::lengthOfLIS(a) << '\\n';
    } else if (test == "digits-zero") {
        cout << base10::dp_digit(0,0) << ' ' << base10::res << '\\n';
    } else if (test == "bits-truncate") {
        cout << binary_dp::calc(1LL<<32,1LL<<32,0,0,0,0) << '\\n';
    } else if (test == "dag-order") {
        vii g={{1},{}};
        for (int u : dag::DAG(2,g)) cout << u << ' ';
    } else if (test == "dag-empty") {
        vii g; cout << dag::DAG(0,g).size() << '\\n';
    } else if (test == "knapsack-count") {
        cout << bag::knapsack_trick(3,vi(6,1))[1] << '\\n';
    } else if (test == "knapsack-zero") {
        cout << bag::knapsack_trick(0,{0})[0] << '\\n';
    } else if (test == "knapsack-overweight") {
        cout << bag::knapsack_trick(0,{1})[0] << '\\n';
    } else if (test == "dnc-negative") {
        dnc::solve();
    } else if (test == "dnc-repeat") {
        dnc::solve(); dnc::solve();
    } else if (test == "knuth-empty") {
        interval::solve(0);
    } else if (test == "knuth-sentinel") {
        interval::solve(2);
    } else if (test == "subarray-repeat") {
        subarray::solve(1); subarray::solve(2);
    }
}
"""
        source.write_text(bundled)
        subprocess.run(
            ["clang++", "-std=gnu++17", "-O1", "-g", "-fsanitize=address,undefined",
             "-fno-sanitize-recover=all", "-D_GLIBCXX_ASSERTIONS", source, "-o", binary],
            check=True, timeout=60,
        )
        # An expected result of None requires an instrumented runtime failure.
        cases = [
            ("2d", "", "4611686018427387904"),
            ("lis-empty", "", None),
            ("lis-max", "", None),
            ("lis-min", "", "0 2"),
            ("lis-capacity", "", None),
            ("digits-zero", "", None),
            ("bits-truncate", "", "1"),
            ("dag-order", "", "1 0"),
            ("dag-empty", "", None),
            ("knapsack-count", "", "4"),
            ("knapsack-zero", "", "1"),
            ("knapsack-overweight", "", None),
            ("dnc-negative", "1 1\n-1\n", None),
            ("dnc-repeat", "5 1\n0 0 10 0 10\n2 1\n10 20\n", "5\n2"),
            ("knuth-empty", "", None),
            ("knuth-sentinel", "", "Minimum Cost: 1000000000000000000"),
            ("subarray-repeat", "2\n1 2\n1\n-5\n", "3\n3"),
        ]
        env = dict(os.environ, ASAN_OPTIONS="detect_leaks=0")
        for test, inp, expected in cases:
            result = subprocess.run(
                [binary, test], input=inp, env=env, capture_output=True, text=True, timeout=10
            )
            if expected is None:
                marker = ("runtime error", "AddressSanitizer", "Assertion")
                assert result.returncode and any(m in result.stderr for m in marker), (test, result)
                print(f"{test}: expected runtime failure")
            else:
                assert result.returncode == 0 and result.stdout.strip() == expected, (test, result)
                print(f"{test}: old output {expected!r}")


if __name__ == "__main__":
    main()
