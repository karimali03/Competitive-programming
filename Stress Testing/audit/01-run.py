#!/usr/bin/env python3
"""Compile Notes examples and reproduce edge failures at the audit baseline."""

from pathlib import Path
import os
import subprocess
from tempfile import TemporaryDirectory


root = Path(__file__).resolve().parents[2]
notes = Path("templates/01- Notes")
sanitizers = ["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
env = dict(os.environ, ASAN_OPTIONS="detect_leaks=0")


def compile_source(source, target, compiler, flags):
    subprocess.run([compiler, "-std=gnu++17", *flags, str(source), "-o", str(target)], check=True)


def run(binary, *args, data=None, check=True):
    return subprocess.run([str(binary), *map(str, args)], input=data, text=True, check=check,
                          capture_output=True, timeout=15, env=env)


def verify_baseline(work):
    old = work / "old"
    old.mkdir()
    for name in ("main.cpp", "testing.cpp"):
        (old / name).write_bytes(subprocess.check_output(
            ["git", "show", f"481b989:{notes / name}"], cwd=root))

    main = old / "main"
    compile_source(old / "main.cpp", main, "clang++", sanitizers)
    negative = run(main, data="-9223372036854775808\n", check=False)
    assert negative.returncode != 0 and "signed integer overflow" in negative.stderr, negative

    limits = old / "limits.cpp"
    limits.write_text(r'''
#define main template_entry
#include "main.cpp"
#undef main
signed main(signed argc, char **argv) {
    volatile ull zero = 0;
    return argc > 1 ? clz(zero) : ctz(zero);
}
''')
    compile_source(limits, old / "limits", "clang++", sanitizers)
    for args in ((), ("leading",)):
        result = run(old / "limits", *args, check=False)
        assert result.returncode != 0 and "zero" in result.stderr, result

    gen = old / "gen.cpp"
    gen.write_text(r'''
#define main stress_entry
#include "testing.cpp"
#undef main
signed main(signed argc, char **) {
    if (argc > 1) rand_graph(2, 2);
    else cout << rand_range(LLONG_MIN, LLONG_MAX) << '\n';
}
''')
    compile_source(gen, old / "gen", "clang++", sanitizers)
    result = run(old / "gen", check=False)
    assert result.returncode != 0 and "signed integer overflow" in result.stderr, result
    try:
        subprocess.run([str(old / "gen"), "graph"], timeout=1, env=env, check=True)
    except subprocess.TimeoutExpired:
        pass
    else:
        raise AssertionError("baseline impossible graph did not time out")

    mutate = old / "mismatch.cpp"
    src = (old / "testing.cpp").read_text()
    mutate.write_text(src.replace("// Your optimized solution here\n    return 0;", "return 1;", 1))
    compile_source(mutate, old / "mismatch", "g++", ["-O2"])
    result = run(old / "mismatch")
    assert "Test 1 failed" in result.stdout, result
    print("PASS six baseline reproductions")


def verify_current(work, label, compiler, flags, native):
    run_flags = [*flags, "-DNATIVE_INT"] if native else flags
    binary = work / label.replace("/", "-")
    compile_source(Path(__file__).with_name("01-notes.cpp"), binary, compiler, run_flags)
    print(label, run(binary).stdout.strip())

    main_src = (root / notes / "main.cpp").read_text()
    if native:
        main_src = main_src.replace("#define int long long\n", "", 1)
    main_path = work / "contest.cpp"
    main_path.write_text(main_src)
    compile_source(main_path, binary, compiler, flags)
    assert run(binary, data="100000\n").stdout == ""
    body = 'int value; if (cin >> value) cout << value << ln;'
    main_path.write_text(main_src.replace("void solve() {", "void solve() { " + body, 1))
    compile_source(main_path, binary, compiler, flags)
    assert run(binary, data="3\n-4 0 10 99\n").stdout == "-4\n0\n10\n"
    for count in ("", "garbage\n", "0\n99\n", "-1\n99\n", "-9223372036854775808\n99\n",
                  "9223372036854775808\n99\n"):
        assert run(binary, data=count).stdout == ""

    testing = root / notes / "testing.cpp"
    compile_source(testing, binary, compiler, flags)
    result = run(binary, 42, 5000)
    assert result.stdout == "Passed 5000 tests with seed 42.\n", result
    for args in (("-1",), (1, 0), (1, "9x"), ("18446744073709551616",), (1, 2, 3)):
        rejected = run(binary, *args, check=False)
        assert rejected.returncode == 2 and "Usage:" in rejected.stderr, rejected

    demo = testing.read_text()
    mismatch = work / "mismatch.cpp"
    mismatch.write_text(demo.replace("return best;", "return -12345;", 1))
    compile_source(mismatch, binary, compiler, flags)
    rejected = run(binary, 93, 2, check=False)
    assert rejected.returncode == 1 and "Seed 93, test 1 failed." in rejected.stdout, rejected
    assert rejected.stdout == run(binary, 93, 2, check=False).stdout, rejected
    print(label, "PASS 5000 CLI trials and boundary, rejection, and replay fixtures")


if __name__ == "__main__":
    with TemporaryDirectory(prefix="acpc-notes-") as temp:
        work = Path(temp)
        verify_baseline(work)
        verify_current(work, "GNU widened", "g++", ["-O2"], False)
        verify_current(work, "GNU native", "g++", ["-O2"], True)
        verify_current(work, "Clang ASan/UBSan widened", "clang++", sanitizers, False)
