#!/usr/bin/env python3
"""Compile the working snippets or reproduce their original failures."""
import argparse
import os
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]
NOTES = "templates/01- Notes/main.cpp"
TOPIC = "templates/09- Searching and Sorting"
BASE = "481b989"
SAN = [
    "-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
    "-fno-omit-frame-pointer",
]
ENV = dict(os.environ, ASAN_OPTIONS="detect_leaks=0")


def preamble(source, widened):
    body = re.split(r"(?m)^void solve\s*\(", source, maxsplit=1)
    if len(body) != 2:
        raise ValueError("no contest solve() marker")
    if widened:
        return body[0]
    return re.sub(r"(?m)^#define\s+int\s+long long[^\n]*$", "", body[0])


def baseline_file(path):
    return subprocess.check_output(["git", "show", f"{BASE}:{path}"], cwd=ROOT, text=True)


def verify(work, args):
    source = ROOT / "Stress Testing/audit/09-search.cpp"
    header = work / "09-preamble.hpp"
    binary = work / "search"
    cli = (ROOT / NOTES).read_text()
    for label, compiler, flags, widened in (
        ("GNU native", "g++", ["-O2"], False),
        ("GNU widened", "g++", ["-O2"], True),
        ("Clang ASan/UBSan widened", "clang++", SAN, True),
    ):
        header.write_text(preamble(cli, widened))
        print(label, flush=True)
        subprocess.run(
            [compiler, "-std=gnu++17", *flags, "-I", str(work), str(source), "-o", str(binary)],
            check=True,
        )
        subprocess.run([str(binary), str(args.seeds), str(args.first)], env=ENV, check=True)


def reproduce(work):
    source = work / "old.cpp"
    binary = work / "old"
    cli = baseline_file(NOTES)
    cases = (
        ("count sort", "compile", "", ""),
        ("custom_sort", "compile", "", ""),
        ("parallel binary search", "compile", "", ""),
        ("count inversions", "sanitizer", """
    vi a(100000);
    for (int i = 0; i < 100000; ++i) a[i] = 100000-i;
    cout << countInversions(a,0,99999) << '\\n';
""", ""),
        ("two_pointers", "sanitizer", """
    vi a(100000,1);
    cout << atMostK(a,1) << '\\n';
""", ""),
        ("two_pointers", "sanitizer", """
    int hi = numeric_limits<int>::max();
    vi a{0,hi-2,hi-2};
    cout << circular_two_pointer(a,2,hi) << '\\n';
""", ""),
        ("two_pointers", "answer", """
    vi a{1,2};
    cout << atMostK(a,-1) << '\\n';
""", "3"),
        ("two_pointers", "answer", """
    vi a{0,1};
    cout << circular_two_pointer(a,1,2) << '\\n';
""", "1"),
        ("ternary_search", "sanitizer-wide", """
    cout << ternary_search(LLONG_MIN,LLONG_MAX) << '\\n';
""", ""),
        ("ternary_search", "timeout", """
    double l = 1e30, r = nextafter(l,DBL_MAX);
    cout << ternary_search(l,r) << '\\n';
""", ""),
    )

    for index, (name, kind, main, expected) in enumerate(cases, 1):
        source.write_text(
            preamble(cli, kind.endswith("-wide"))
            + baseline_file(f"{TOPIC}/{name}.cpp")
            + "\nsigned main() {\n" + main + "\n}\n"
        )
        if kind == "compile":
            result = subprocess.run(["g++", "-std=gnu++17", "-fsyntax-only", str(source)],
                                    capture_output=True, text=True)
            assert result.returncode and "error:" in result.stderr, name
        else:
            subprocess.run(["clang++", "-std=gnu++17", *SAN, str(source), "-o", str(binary)],
                           check=True)
            if kind == "timeout":
                try:
                    subprocess.run([str(binary)], timeout=1, env=ENV, check=True)
                    raise AssertionError("old floating-point search terminated")
                except subprocess.TimeoutExpired:
                    pass
            else:
                result = subprocess.run([str(binary)], capture_output=True, text=True, env=ENV)
                if kind.startswith("sanitizer"):
                    assert result.returncode and "signed integer overflow" in result.stderr, result.stderr
                else:
                    assert result.returncode == 0 and result.stdout.strip() == expected, result
        print(f"PASS baseline counterexample {index}: {name} ({kind})", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", action="store_true")
    parser.add_argument("--seeds", type=int, default=4000)
    parser.add_argument("--first", type=int, default=1)
    args = parser.parse_args()
    with TemporaryDirectory(prefix="acpc-search-") as tmp:
        work = Path(tmp)
        if args.baseline:
            reproduce(work)
        else:
            verify(work, args)


if __name__ == "__main__":
    main()
