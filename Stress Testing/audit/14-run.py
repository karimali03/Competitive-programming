#!/usr/bin/env python3
"""Compile the Miscellaneous snippets, check witnesses, and replay regressions."""

import argparse
import os
from pathlib import Path
import re
import select
import subprocess
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[2]
TOPIC = "templates/14- Miscellaneous"
NOTES = "templates/01- Notes/main.cpp"
BASE = "481b989"
GNU = ["g++", "-std=gnu++17", "-O2"]
SAN = ["clang++", "-std=gnu++17", "-O1", "-g", "-fsanitize=address,undefined",
       "-fno-sanitize-recover=all", "-fno-omit-frame-pointer"]
ENV = dict(os.environ, ASAN_OPTIONS="detect_leaks=0", LC_ALL="C")


def preamble(source, wide):
    prefix = re.split(r"(?m)^void solve\s*\(", source, maxsplit=1)[0]
    return prefix if wide else re.sub(r"(?m)^#define int long long[^\n]*$", "", prefix)


def old(path):
    return subprocess.check_output(["git", "show", f"{BASE}:{path}"], cwd=ROOT, text=True)


def compile_code(dir_path, code, options, check=True):
    source = dir_path / "driver.cpp"
    binary = dir_path / "test"
    source.write_text(code)
    result = subprocess.run(options + ["-I", str(ROOT), str(source), "-o", str(binary)],
                            check=check, capture_output=True, text=True)
    return result, binary


def judge(binary, replies, expected, exit_status):
    with subprocess.Popen([binary, "judge"], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                          text=True, env=ENV) as child:
        try:
            for i, line in enumerate(expected):
                if not select.select([child.stdout], [], [], 5)[0]:
                    raise RuntimeError(f"judge timed out waiting for {line!r}")
                assert child.stdout.readline() == line
                if i < len(replies):
                    child.stdin.write(replies[i])
                    child.stdin.flush()
                elif not child.stdin.closed:
                    child.stdin.close()
            if not child.stdin.closed:
                child.stdin.close()
            assert child.wait(timeout=5) == exit_status
            assert child.stdout.read() == ""
        finally:
            if child.poll() is None:
                child.kill()


def final_checks(work, n, seed):
    contest = (ROOT / NOTES).read_text()
    dependencies = '''
#include <bits/stdc++.h>
#define main ds_generator_entry
namespace ds_gen {
#include "Stress Testing/lib/data-structures/gen.cpp"
}
#undef main
#define main ds_brute_entry
namespace ds_oracle {
#include "Stress Testing/lib/data-structures/brute.cpp"
}
#undef main
#undef all
#define main game_brute_entry
namespace game_oracle {
#include "Stress Testing/lib/game-theory/brute.cpp"
}
#undef main
'''
    includes = '\n'.join(f'#include "{TOPIC}/{p.name}"' for p in sorted((ROOT / TOPIC).glob("*.cpp")))
    for wide in (False, True):
        # Each snippet can be pasted separately with the actual preamble.
        prefix = preamble(contest, wide)
        for include in includes.splitlines():
            checked, _ = compile_code(work, prefix + include + "\n", GNU + ["-fsyntax-only"], False)
            if checked.returncode:
                raise RuntimeError(checked.stderr)
    print(f"PASS {2 * len(includes.splitlines())} isolated GNU paste checks", flush=True)

    for options, wide in ((GNU, False), (GNU, True), (SAN, True)):
        code = dependencies + preamble(contest, wide) + '#include "Stress Testing/audit/14-misc.cpp"\n'
        compiled, binary = compile_code(work, code, options, False)
        if compiled.returncode:
            raise RuntimeError(compiled.stderr)
        print(f"{options[0]}, widened={wide}", flush=True)
        subprocess.run([binary, str(n), str(seed)], check=True, env=ENV, timeout=90)
        judge(binary, ["7\n", "9\n"], ["? alpha\n", "? beta\n", "! 7 9\n"], 0)
        judge(binary, ["-1\n", "9\n"], ["? alpha\n", "? beta\n", "! -1\n"], 0)
        judge(binary, ["bad\n"], ["? alpha\n"], 2)
        judge(binary, [], ["? alpha\n"], 2)
        judge(binary, ["7\n"], ["? alpha\n", "? beta\n"], 3)
        judge(binary, ["7\n", "bad\n"], ["? alpha\n", "? beta\n"], 3)
        print("PASS 6 simulated judge transcripts", flush=True)


def baselines(work):
    contest = old(NOTES)
    # Expected compile failures in files that previously needed paste surgery.
    for name, wide in (("functions.cpp", False), ("mex.cpp", True),
                       ("split.cpp", True), ("read line.cpp", False),
                       ("randomizer.cpp", False)):
        result, _ = compile_code(work, preamble(contest, wide) + old(f"{TOPIC}/{name}"),
                                 GNU + ["-fsyntax-only"], False)
        assert result.returncode != 0 and "error:" in result.stderr, (name, result.stderr)
        print(f"REPRO compile {name}", flush=True)

    prefix = preamble(contest, False)
    prefix += "\n#undef f\n#define f first\n#define s second\n"
    randomizer = old(f"{TOPIC}/randomizer.cpp").split("// find min", 1)[0]
    for name, source, main in (
        ("negative MEX", old(f"{TOPIC}/mex.cpp"), "vi v{-1}; cout << compute_mex(v);"),
        ("zero saturation multiplier", old(f"{TOPIC}/overflow.cpp"),
         "cout << calculateDirectCostMethod1(3,0);"),
        ("representable multiple sum", old(f"{TOPIC}/functions.cpp"),
         "cout << sum_all(LLONG_MAX,LLONG_MAX);"),
        ("full-width RNG span", randomizer, "cout << rand_range(LLONG_MIN,LLONG_MAX);"),
    ):
        _, binary = compile_code(work, prefix + source + f"\nsigned main(){{{main}}}\n", SAN)
        result = subprocess.run([binary], env=ENV, capture_output=True, text=True, timeout=10)
        assert result.returncode != 0 and ("runtime error" in result.stderr
                                          or "AddressSanitizer" in result.stderr), result.stderr
        print(f"REPRO sanitizer {name}", flush=True)

    examples = (
        ("wide RNG support", randomizer,
         "rng.seed(41); for(int i=0;i<100;++i) if(rand_range(0,1LL<<40)>UINT_MAX) return 9;",
         "", 0, ""),
        ("line dropped", "", "string line;\n" + old(f"{TOPIC}/read line.cpp")
         + "\nfor(int x:numbers) cout << x << '\\n';", "4 7\n9\n", 0, "9\n"),
        ("malformed judge response", old(f"{TOPIC}/interactive.cpp"),
         'int x = ask("alpha"); ans(x,9);', "bad\n", 0, "? alpha\n! 0 9\n"),
    )
    for name, source, main, data, status, expected in examples:
        _, binary = compile_code(work, prefix + source + f"\nsigned main(){{{main}}}\n", GNU)
        result = subprocess.run([binary], input=data, capture_output=True, text=True, timeout=10)
        assert (result.returncode, result.stdout) == (status, expected), (name, result)
        print(f"REPRO behavior {name}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", action="store_true", help="also reproduce baseline defects")
    parser.add_argument("--count", type=int, default=3000)
    parser.add_argument("--first-seed", type=int, default=1)
    args = parser.parse_args()
    with TemporaryDirectory(prefix="acpc-misc-") as temp:
        work = Path(temp)
        if args.baseline:
            baselines(work)
        final_checks(work, args.count, args.first_seed)


if __name__ == "__main__":
    main()
