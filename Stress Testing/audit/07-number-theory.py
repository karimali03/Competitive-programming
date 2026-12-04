#!/usr/bin/env python3
"""Compile and test repository snippets under the contest preamble."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

REPO = Path(__file__).resolve().parents[2]
TEMPLATES = REPO / "templates/07- Number Theory"

GROUPS = {
    "gcd": ["GCD/gcd.cpp"],
    "bezout": ["GCD/Extended Gcd.cpp"],
    "inverse": ["GCD/mod inv.cpp"],
    "crt64": ["modular arthimetic/CRT.cpp"],
    "crt_wide": ["modular arthimetic/CRT int128.cpp"],
    "mod_ops": ["modular arthimetic/mod operations.cpp"],
    "quotients": ["modular arthimetic/modular artimetic.cpp"],
    "floor_sum_case": ["modular arthimetic/floor sum.cpp"],
    "primes_case": ["primes/primes.cpp"],
    "totient": ["primes/Euler's totient function.cpp"],
    "divisors_case": ["divisors.cpp"],
    "sums": ["equations.cpp"],
    "bases": ["numbers bases.cpp"],
    "manhattan": ["Geometry/man.cpp"],
    "matrix": ["Matrix/matrix.cpp", "Matrix/matrix_power.cpp", "Matrix/expo.cpp"],
    "fft": ["Polynomials/FFT.cpp", "Polynomials/Big int Multiply.cpp"],
    "fft_mod": ["Polynomials/FFTMOD.cpp"],
    "split_ntt": ["Polynomials/FFTmodeBigSize.cpp"],
    "ntt": ["Polynomials/NTT.cpp", "Polynomials/pow.cpp"],
    "ntt_crt": ["Polynomials/NTTCRT.cpp"],
    "fwht": ["Polynomials/FWHT.cpp"],
    "polynomial": ["Polynomials/multiply.cpp"],
    "wild_fft": ["Polynomials/String matching with Wild Cards.cpp"],
    "wild_indicators": ["Polynomials/Exact match but multiplied with the number of chars.cpp"],
    "notes": ["law.cpp", "Matrix/matrix_notes.cpp"],
}


def include(path):
    return f'#include "{path}"\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default=os.environ.get("CXX", "g++"))
    parser.add_argument("--sanitize", action="store_true")
    parser.add_argument("--compile-without-int-macro", action="store_true")
    args = parser.parse_args()
    preamble = (REPO / "templates/01- Notes/main.cpp").read_text().split("void solve()", 1)[0]
    assert "#define int long long" in preamble
    code = "#include <bits/stdc++.h>\n"
    if not args.compile_without_int_macro:
        # Existing stand-alone main functions lose their implicit return when renamed.
        code += '#pragma GCC diagnostic push\n#pragma GCC diagnostic ignored "-Wreturn-type"\n'
        for directory, namespace in [
            ("number-theory", "Number"), ("numerical", "Numerical"),
        ]:
            for name in ("gen", "brute"):
                code += f"namespace {namespace}{name} {{\n"
                code += "#define main template_driver_main\n"
                code += include(REPO / f"Stress Testing/lib/{directory}/{name}.cpp")
                code += "#undef main\n}\n"
        code += "#pragma GCC diagnostic pop\n"
    code += preamble
    if args.compile_without_int_macro:
        code += "\n#undef int\n"
    for namespace, paths in GROUPS.items():
        code += f"\nnamespace {namespace} {{\n"
        if namespace == "fwht":
            code += "const int mod = 1000000007;\n"
        code += "".join(include(TEMPLATES / path) for path in paths)
        code += "}\n"
    if not args.compile_without_int_macro:
        code += include(REPO / "Stress Testing/audit/07-number-theory.cpp")

    with tempfile.TemporaryDirectory(prefix="acpc-number-theory-") as directory:
        source = Path(directory) / "audit.cpp"
        source.write_text(code)
        command = [args.compiler, "-std=gnu++17", str(source)]
        if args.compile_without_int_macro:
            subprocess.run(command + ["-fsyntax-only"], check=True)
            print(f"Syntax checked {sum(map(len, GROUPS.values()))} templates without the int macro")
            return
        binary = Path(directory) / "audit"
        flags = ["-O2"]
        if args.sanitize:
            flags = ["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
                     "-fno-omit-frame-pointer"]
        subprocess.run(command + flags + ["-o", str(binary)], check=True)
        environment = dict(os.environ)
        if args.sanitize:
            environment.setdefault("ASAN_OPTIONS", "detect_leaks=0")
        subprocess.run([str(binary)], check=True, env=environment)


if __name__ == "__main__":
    main()
