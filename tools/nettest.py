"""nettest.py [msvc|clang|gcc] : the tests of the network code's readers and writers (tests/nettest.cpp) in build/NAME, over every
recording of tests/packets. Prints what was checked, added up; the exit code is 0 if all is right."""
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


def run(exe, f):
    return subprocess.run([exe], input=gzip.open(f).read(), capture_output=True, timeout=120)


def main():
    exe = os.path.join(ROOT, "build", (sys.argv[1:] or ["clang"])[0], "nettest" + (".exe" if os.name == "nt" else ""))
    files = sorted(glob.glob(os.path.join(ROOT, "tests", "packets", "*.txt.gz")))
    good, total = bool(files), collections.Counter()
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as ex:
        for f, p in zip(files, ex.map(lambda f: run(exe, f), files)):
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
    for what, n in sorted(total.items()):
        print("%8d %s" % (n, what))
    sys.exit(0 if good else 1)


if __name__ == "__main__":
    main()
