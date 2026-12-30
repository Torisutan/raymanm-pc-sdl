"""nettest.py [msvc|clang|gcc] [--fuzz SECONDS [--seed N]] : the tests of the network code's readers and writers (tests/nettest.cpp) in
build/NAME, over every recording of tests/packets; with --fuzz damaged messages instead (tests/netfuzz.cpp), for SECONDS with each
recording. Prints what was checked, added up; the exit code is 0 if all is right."""
import argparse
import collections
import concurrent.futures
import glob
import gzip
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def run(command, f, timeout):
    try:
        return subprocess.run(command, input=gzip.open(f).read(), capture_output=True, timeout=timeout)
    except subprocess.TimeoutExpired as e:
        return subprocess.CompletedProcess(command, -1, e.stdout or b"", (e.stderr or b"") + b"\ndid not end\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("name", nargs="?", default="clang")
    ap.add_argument("--fuzz", type=int, metavar="SECONDS")
    ap.add_argument("--seed", type=int, default=1, help="the first recording's; the others count on")
    a = ap.parse_args()
    exe = os.path.join(ROOT, "build", a.name, ("nettest" if a.fuzz is None else "netfuzz") + (".exe" if os.name == "nt" else ""))
    files = sorted(glob.glob(os.path.join(ROOT, "tests", "packets", "*.txt.gz")))
    good, total = bool(files), collections.Counter()
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as ex:
        commands = [[exe] if a.fuzz is None else [exe, str(a.seed + i), str(a.fuzz)] for i in range(len(files))]
        for f, p in zip(files, ex.map(run, commands, files, [120 + (a.fuzz or 0)] * len(files))):
            lines = p.stdout.decode("latin-1").splitlines()
            ok = p.returncode == 0 and lines[-1:] == ["0 errors"]
            good &= ok
            print("%-16s %s" % (os.path.basename(f)[:-7], "ok" if ok else "FAILED, exit 0x%X" % (p.returncode & 0xFFFFFFFF)))
            for x in lines:
                n, _, what = x.strip().partition(" ")
                if x.startswith(" ") and n.isdigit():
                    total[what] += int(n)
                elif not ok:
                    print("  " + x[:300])
            if not ok:
                print("  " + "\n  ".join(p.stderr.decode("latin-1").splitlines()[-3:]))
    for what, n in sorted(total.items()):
        print("%8d %s" % (n, what))
    sys.exit(0 if good else 1)


if __name__ == "__main__":
    main()
