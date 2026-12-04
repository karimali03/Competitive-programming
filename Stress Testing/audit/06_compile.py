#!/usr/bin/env python3
"""Compile graph snippets in their documented paste contexts with the actual preamble."""
import concurrent.futures
import os
from pathlib import Path
import subprocess

root = Path(__file__).resolve().parents[2]
templates = root / "templates"
graph = templates / "06- Graph Theory"
preamble = (templates / "01- Notes/main.cpp").read_text().split("void solve()")[0]
contexts = {
    "BFS/get diameter.cpp": "vector<vector<pair<int,int>>> adj;",
    "Cycles/bipartie.cpp": '#include "Forward Star.cpp"',
    "Cycles/cycle.cpp": "const int N = 300005;",
    "DFS/is_ansestor.cpp": "const int N = 300005;",
    "Flow/GomoryHu.cpp": '#include "Flow/Dinic.cpp"',
    "Flow/Lower Bound.cpp": '#include "Flow/Dinic.cpp"',
}
# The edge walk is a paste-in statement block. The notes are explanatory prose.
inline = {
    "DFS/edge walk.cpp": "",
}
notes = {"Flow/Modeling.cpp", "Flow/swapable nodes.cpp", "Bridges , Arc Points/connectivity.cpp"}


def check(job):
    path, macro = job
    name = str(path.relative_to(graph))
    prefix = preamble if macro else preamble.replace("#define int long long", "")
    prefix += "\n" + contexts.get(name, "") + "\n"
    directive = f'#include "{path}"\n'
    if name in inline:
        directive = f"void smoke() {{\n{directive}}}\n"
    process = subprocess.run(
        [os.environ.get("CXX", "g++"), "-std=gnu++17", "-fsyntax-only",
         "-x", "c++", "-I", str(graph), "-"],
        input=prefix + directive, text=True, capture_output=True,
    )
    return process.returncode, name, macro, process.stderr


def main():
    files = [p for p in sorted(graph.rglob("*.cpp")) if str(p.relative_to(graph)) not in notes]
    jobs = [(p, macro) for p in files for macro in (False, True)]
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        results = list(pool.map(check, jobs))
    for rc, path, macro, error in results:
        if rc:
            print(f"FAIL {path}, int macro {macro}\n{error}")
    passed = sum(rc == 0 for rc, *_ in results)
    print(f"{passed}/{len(jobs)} compilations passed ({len(files)} files, {len(notes)} notes excluded)")
    return passed != len(jobs)


if __name__ == "__main__":
    raise SystemExit(main())
