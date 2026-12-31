"""mathtest.py [msvc|clang|msvc64|clang64 ..] [FUNCTION] : the arithmetic of build/NAME against the code of the original's compiler

tests/mathtest.c calls the functions with the same 20000 made records in both programs and compares every bit of the results. The
one with the VC6 objects of the reference is build/ref/mathtest.exe, linked anew when the test has changed. With FUNCTION: the
first record that differs, as words before and after the call. The exit code is 0 if all is equal."""
import concurrent.futures as cf
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "ref")]
import lowprio  # noqa: E402,F401
import link as ref  # noqa: E402

SRC = os.path.join(ref.ROOT, "tests", "mathtest.c")
REF = os.path.join(ref.REF, "mathtest.exe")


def run(exe, *args):
    env = dict(os.environ, PATH=os.environ["PATH"] + os.pathsep + os.path.join(ref.ROOT, "build", "game"))  # the original's DLLs
    p = subprocess.run([exe, *args], capture_output=True, text=True, timeout=100, env=env)
    if p.returncode:
        sys.exit("%s: exit %d after %s" % (exe, p.returncode, p.stdout.split("\n")[-2:]))
    return p.stdout.splitlines()


def reference():
    if os.path.exists(REF) and os.path.getmtime(REF) > os.path.getmtime(SRC):
        return
    objs = [line.strip('"') for line in open(os.path.join(ref.REF, "RaymanM_h.txt")).read().split("\n")]
    test = open(SRC).read()     # the reference knows its functions by their old names
    names = re.findall(r"^\| `(FUN_\w+)` \| `(\w+)`", open(os.path.join(ref.ROOT, "docs", "NAMES.md"), encoding="utf-8").read(), re.M)
    ref.DEFS += ["/D%s=%s" % (n, o) for o, n in names if re.search(r"\bX\(%s," % n, test)]
    p = ref.link("mathtest", objs + [ref.compile_(SRC, os.path.join(ref.REF, "harness"), [])], "console")
    if p.returncode or not os.path.exists(REF):
        sys.exit(p.stdout[-2000:])


if __name__ == "__main__":
    names = [a for a in sys.argv[1:] if a in ("msvc", "clang", "msvc64", "clang64")] or ["msvc", "clang"]
    function = [a for a in sys.argv[1:] if a not in names]
    reference()
    exes = [REF] + [os.path.join(ref.ROOT, "build", n, "mathtest.exe") for n in names]
    with cf.ThreadPoolExecutor(4) as ex:
        want, *got = ex.map(lambda e: run(e, *function), exes)
    bad = 0
    for name, exe, have in zip(names, exes[1:], got):
        differ = [i for i, (a, b) in enumerate(zip(want, have)) if a != b]
        bad += len(differ) + (len(want) != len(have))
        print("%s: %d of %d %s differ" % (name, len(differ), len(want), "records" if function else "functions"))
        if function and differ:
            for e in (REF, exe):
                print("\n".join([os.path.relpath(e, ref.ROOT)] + run(e, *function, str(differ[0]))))
        elif differ:
            print("  " + "\n  ".join(want[i].split()[0] for i in differ))
    sys.exit(bool(bad))
