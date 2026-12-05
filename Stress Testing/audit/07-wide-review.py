#!/usr/bin/env python3
"""Compare two wide arithmetic snippets against Python integer arithmetic."""

from math import gcd
import os
from pathlib import Path
from random import Random
import re
import subprocess
from tempfile import TemporaryDirectory


root = Path(__file__).resolve().parents[2]
contest = (root / "templates/01- Notes/main.cpp").read_text()
preamble = re.split(r"(?m)^void solve\s*\(", contest, maxsplit=1)[0]
driver = preamble + r'''
#include "templates/07- Number Theory/modular arthimetic/CRT int128.cpp"
#include "templates/07- Number Theory/modular arthimetic/floor sum.cpp"
signed main() {
    int tests;
    cin >> tests;
    while (tests--) {
        char kind;
        cin >> kind;
        if (kind == 'C') {
            int n;
            cin >> n;
            vector<long long> residues(n), moduli(n);
            for (int i = 0; i < n; ++i) cin >> residues[i] >> moduli[i];
            auto [x, period] = crt128(residues, moduli);
            cout << x << ' ' << period << '\n';
        } else {
            long long n, m, a, b;
            cin >> n >> m >> a >> b;
            cout << floor_sum(n, m, a, b) << '\n';
        }
    }
}
'''


def crt_reference(equations):
    x, period = 0, 1
    for residue, modulus in equations:
        common = gcd(period, modulus)
        if (residue - x) % common:
            return -1, -1
        step = modulus // common
        inverse = pow(period // common, -1, step)
        offset = ((residue - x) // common * inverse) % step
        x += period * offset
        period *= step
        if period >= 1 << 127:
            return -1, 0
    return x, period


def main():
    rng = Random(314159265358979)
    hi = (1 << 63) - 1
    moduli = (1, 2, 3, 6, 1 << 40, 1 << 62, hi - 2, hi - 1, hi)
    cases, expected = [], []
    for _ in range(5000):
        equations = [
            (rng.randint(-hi - 1, hi), rng.choice(moduli) if i % 2 else rng.randint(1, hi))
            for i in range(rng.randint(0, 6))
        ]
        cases.append(f"C {len(equations)} " + " ".join(f"{a} {m}" for a, m in equations))
        x, period = crt_reference(equations)
        expected.append(f"{x} {period}")
    for i in range(5000):
        n = rng.randrange(1, 500)
        m = rng.choice(moduli) if i % 2 else rng.randint(1, hi)
        a, b = rng.randint(0, hi), rng.randint(0, hi)
        cases.append(f"F {n} {m} {a} {b}")
        expected.append(str(sum((a * j + b) // m for j in range(n))))

    variants = (
        ["g++", "-O2"],
        ["clang++", "-O1", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
    )
    data = f"{len(cases)}\n" + "\n".join(cases) + "\n"
    with TemporaryDirectory(prefix="acpc-wide-") as temp:
        work = Path(temp)
        source = work / "test.cpp"
        source.write_text(driver)
        for options in variants:
            binary = work / options[0]
            subprocess.run(
                options + ["-std=gnu++17", "-I", str(root), str(source), "-o", str(binary)],
                check=True,
            )
            result = subprocess.run(
                [str(binary)], input=data, text=True, check=True, stdout=subprocess.PIPE,
                env=dict(os.environ, ASAN_OPTIONS="detect_leaks=0"),
            ).stdout.splitlines()
            assert len(result) == len(expected), (options, len(result), len(expected))
            for index, (got, want) in enumerate(zip(result, expected)):
                assert got == want, (options, index, cases[index], got, want)
            print(f"{options[0]} passed 5000 wide CRT and 5000 floor_sum cases")


if __name__ == "__main__":
    main()
