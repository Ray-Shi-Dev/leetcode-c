#!/usr/bin/env python3
"""Mutation testing for the solutions.

For every operator in a solution (comments and strings excluded) a single
small change is made: < becomes <=, + 1 becomes - 1, && becomes ||, and so
on. Each mutant is compiled with the problem's own test and run. A mutant
is "killed" when the test fails, crashes or times out. A test suite that
lets mutants survive is not actually checking that line.

Some mutants cannot change behaviour at all (swapping an element with
itself, a guard that the constraints never reach). Those are listed, with
the reason, in tools/equivalent-mutants.txt. Any other survivor makes the
script exit non-zero, so CI fails.

usage: tools/mutate.py [problem-dir ...]      (default: all problems)
"""
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = os.environ.get("CC", "cc")
FLAGS = ["-std=c11", "-O1", "-w",
         "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]

# (pattern, replacement); lookarounds keep -> and << out of the way
RULES = [
    (r"(?<![<>=!-])<(?![<=])", "<="),
    (r"<=", "<"),
    (r"(?<![<>=!-])>(?![>=])", ">="),
    (r">=", ">"),
    (r"==", "!="),
    (r"!=", "=="),
    (r"&&", "||"),
    (r"\|\|", "&&"),
    (r"\+ 1\b", "- 1"),
    (r"- 1\b", "+ 1"),
    (r"\+\+", "--"),
    (r"(?<![-])--(?!-)", "++"),
    (r"(?<=[\w)\]] )\+(?= [\w(])", "-"),
    (r"(?<=[\w)\]] )%(?= [\w(])", "/"),
    (r"(?<=[\w)\]] )/(?= [\w(])", "%"),
    (r"\breturn true\b", "return false"),
    (r"\breturn false\b", "return true"),
]


def mask(src):
    """Blank out comments, strings and preprocessor lines, keeping offsets."""
    out = list(src)
    i, n = 0, len(src)
    while i < n:
        if src.startswith("//", i):
            j = src.find("\n", i)
            j = n if j < 0 else j
        elif src.startswith("/*", i):
            j = src.find("*/", i) + 2
        elif src[i] in "\"'":
            q, j = src[i], i + 1
            while src[j] != q:
                j += 2 if src[j] == "\\" else 1
            j += 1
        elif src[i] == "#" and (i == 0 or src[i - 1] == "\n"):
            j = src.find("\n", i)
        else:
            i += 1
            continue
        for k in range(i, j):
            if out[k] != "\n":
                out[k] = " "
        i = j
    return "".join(out)


def mutants(src):
    masked = mask(src)
    for pat, rep in RULES:
        for m in re.finditer(pat, masked):
            line = src.count("\n", 0, m.start()) + 1
            yield line, m.group(0), rep, src[:m.start()] + rep + src[m.end():]


def load_equivalent():
    known = set()
    with open(os.path.join(ROOT, "tools", "equivalent-mutants.txt")) as f:
        for raw in f:
            raw = raw.split("#")[0].split()
            if raw:
                known.add((raw[0], int(raw[1]), raw[2], raw[3]))
    return known


def run(problem, known):
    pdir = os.path.join(ROOT, "problems", problem)
    with open(os.path.join(pdir, "solution.c")) as f:
        src = f.read()
    killed, survived = 0, []
    with tempfile.TemporaryDirectory() as tmp:
        exe = os.path.join(tmp, "t")
        with open(os.path.join(pdir, "test.c")) as f:
            test = f.read()
        with open(os.path.join(tmp, "test.c"), "w") as f:
            f.write(test)
        for line, old, new, mutated in mutants(src):
            with open(os.path.join(tmp, "solution.c"), "w") as f:
                f.write(mutated)
            c = subprocess.run([CC, *FLAGS, "-I" + os.path.join(ROOT, "include"),
                                "-I" + tmp, os.path.join(tmp, "test.c"), "-o", exe],
                               capture_output=True)
            if c.returncode != 0:
                continue  # does not compile: not a mutant
            try:
                r = subprocess.run([exe], capture_output=True, timeout=20)
                dead = r.returncode != 0
            except subprocess.TimeoutExpired:
                dead = True
            if dead:
                killed += 1
            else:
                survived.append((line, old, new))
    total = killed + len(survived)
    unexplained = [(ln, o, n) for ln, o, n in survived
                   if (problem, ln, o.replace(" ", ""), n.replace(" ", "")) not in known]
    print(f"{problem:38s} {killed:3d}/{total:<3d} killed"
          f"{'' if not survived else f'  ({len(survived) - len(unexplained)} equivalent)'}")
    for line, old, new in unexplained:
        print(f"    SURVIVED line {line}: {old} -> {new}")
    return killed, total, len(unexplained)


def main():
    problems = [os.path.basename(p.rstrip("/")) for p in sys.argv[1:]] or \
        sorted(os.listdir(os.path.join(ROOT, "problems")))
    known = load_equivalent()
    k = t = bad = 0
    for p in problems:
        a, b, u = run(p, known)
        k, t, bad = k + a, t + b, bad + u
    print(f"{'total':38s} {k:3d}/{t:<3d} killed, {t - k - bad} equivalent, {bad} unexplained")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
