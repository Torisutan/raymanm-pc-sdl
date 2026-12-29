"""loadtest.py [arena] [msvc|clang|gcc] [LEVEL ..] : the loaders of the modules (tests/loadtest.c, in build/NAME) over all levels of the game
(arena: Rayman Arena in build/arena), side by side. The exit code is 0 if every level is right."""
import concurrent.futures
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def test(exe, level):
    fix = os.path.join(os.path.dirname(os.path.dirname(level)), "fix")
    p = subprocess.run([exe, fix, level[:-4]], capture_output=True, text=True, timeout=100,
                       cwd=os.path.dirname(os.path.dirname(fix)))
    return p.returncode, p.stdout


if __name__ == "__main__":
    game = "arena" if "arena" in sys.argv else "game"
    sys.argv = [a for a in sys.argv if a != "arena"]
    which = (sys.argv[1:] or ["clang"])[0]
    exe = os.path.join(ROOT, "build", which, "loadtest" + (".exe" if os.name == "nt" else ""))
    levels = sorted(f for f in glob.glob(os.path.join(ROOT, "build", game, "*Bin", "*", "*.lvl"))
                    if os.path.basename(f).lower() == os.path.basename(os.path.dirname(f)).lower() + ".lvl")
    levels = [f for f in levels if not sys.argv[2:] or os.path.basename(f)[:-4].lower() in sys.argv[2:]]
    wrong = 0
    total = [0, 0]
    with concurrent.futures.ThreadPoolExecutor() as pool:
        for level, (code, out) in zip(levels, pool.map(lambda f: test(exe, f), levels)):
            for i, n in enumerate(re.search(r"area 1: .* (\d+) of (\d+) pointers", out + "area 1: 0, 0 of 0 pointers").groups()):
                total[i] += int(n)
            wrong += code != 0
            print("%s: %s" % (os.path.basename(level)[:-4], "exit %d\n%s" % (code, out) if code else "right"))
    print("%d of %d levels right, %d of %d pointers of the levels loaded" % (len(levels) - wrong, len(levels), *total))
    sys.exit(wrong != 0 or not levels)
