#!/usr/bin/env python3
"""Report which individual snippets compile after the repository preamble."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
import os
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", nargs="*", help="folder numbers, e.g. 06 11")
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--diagnostics", action="store_true")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")

    root = Path(__file__).resolve().parents[2]
    contest = root / "templates/01- Notes/main.cpp"
    preamble = re.split(r"(?m)^void solve\s*\(", contest.read_text(), maxsplit=1)
    if len(preamble) != 2:
        parser.error(f"could not locate solve() in {contest.relative_to(root)}")

    snippets = sorted(root.glob("templates/*/**/*.cpp"))
    if args.folders:
        snippets = [path for path in snippets if path.relative_to(root).parts[1][:2] in args.folders]
    if not snippets:
        parser.error("no snippets matched")

    compiler = [os.environ.get("CXX", "g++"), "-std=gnu++17"]
    with TemporaryDirectory(prefix="acpc-compile-") as work:
        plain = Path(work) / "plain.hpp"
        wide = Path(work) / "wide.hpp"
        plain.write_text(re.sub(r"(?m)^\s*#define\s+int\s+long long[^\n]*$", "", preamble[0]))
        wide.write_text(preamble[0])
        for header in (plain, wide):
            subprocess.run(compiler + ["-x", "c++-header", str(header)], check=True)

        def compile_snippet(path):
            def check(header):
                # Check the real source without generating or linking a main.
                prefix = [] if path == contest else ["-include", str(header)]
                result = subprocess.run(
                    compiler + prefix + ["-fsyntax-only", "-Wfatal-errors", str(path)],
                    stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True,
                )
                if args.diagnostics and result.returncode:
                    print(result.stderr, file=sys.stderr, end="")
                return "pass" if result.returncode == 0 else "fail"

            return path.relative_to(root), check(plain), check(wide)

        writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
        writer.writerow(["source", "plain", "int long long"])
        with ThreadPoolExecutor(max_workers=args.jobs) as workers:
            writer.writerows(workers.map(compile_snippet, snippets))


if __name__ == "__main__":
    main()
