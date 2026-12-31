"""linetest.py EXE [CASE ..] [--scenario lan]

A LAN race over lines that are worse than the cable: the harness (RM_REGRESS_LINE in src/app/regress.c) holds back what each of the two
instances receives by UDP, or loses it. In the cases of STEPS the line is the cable, but one of the two is a slower computer. For every case, in the race itself:

  behind   how far the other computer shows a player from where the player is, in metres: middle and 95 % of the frames
  jump     the longest way a player makes there in one frame, and the own computer's for comparison
  packets  the packets a second that each instance sends, and their bytes
  podium   this instance saw the end of the race: its own player was put on the podium

Exit code 1: a run crashed or hung."""
import argparse
import concurrent.futures as cf
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import regress  # noqa: E402

# the break holds one lap of lan-finish and lan-client and ends before the next: the script of the level keeps only one waiting, a second
# would take its place
CASES = {  # delay, up to so much more, lost in 1000, first and last frame without anything
    "cable": "0 0 0", "wlan": "5 20 10", "near": "25 10 5", "far": "60 30 10", "bad": "120 80 50", "worst": "250 150 100",
    "break": "0 0 0 3000 3140", "cut": "0 0 0 3000 99999"}

STEPS = {  # the host and the client make a frame every so many 1/60 s
    "30-60": (2, 1), "60-30": (1, 2), "20-60": (3, 1), "60-20": (1, 3), "30-20": (2, 3)}
CASES.update(dict.fromkeys(STEPS, "0 0 0"))


def places(lines):
    """frame -> {player: place}"""
    d, n = {}, 0
    for x in lines:
        if x[:1].isdigit():
            n = int(x.split()[0])
        elif x.startswith("#p "):
            p = x.split()
            d.setdefault(n, {})[int(p[1])] = tuple(map(float, p[2:5]))
    return d


def far(a, b):
    return sum((x - y) ** 2 for x, y in zip(a, b)) ** 0.5


def jumps(d, p):
    n = sorted(d)
    return [far(d[b][p], d[a][p]) for a, b in zip(n, n[1:]) if b - a <= 3 and p in d[a] and p in d[b]]


def report(name, line, two):
    d = [places(x[1]) for x in two]
    for p in (1, 2):  # player 1 is the host, instance 0
        own, other = d[p - 1], d[2 - p]
        n = [f for f in own if f in other and p in own[f] and p in other[f]]
        if not n:
            print("%-6s player %d: never seen by the other" % (name, p))
            continue
        e = sorted(far(own[f][p], other[f][p]) for f in n)
        path = os.path.join(regress.RUN, two[p - 1][2], "packets.txt")
        sent = [x.split() for x in open(path) if " sendto " in x and min(own) <= int(x.split()[0]) <= max(own) and " error" not in x]
        s = (max(own) - min(own)) / 60.0
        print("%-6s %-22s player %d: behind %6.2f %6.2f  jump %6.2f (own %5.2f)  packets %3.0f/s %5.0f bytes/s, %d frames%s"
              % (name, line, p, e[len(e) // 2], e[len(e) * 95 // 100], max(jumps(other, p)), max(jumps(own, p)),
                 len(sent) / s, sum(len(x[3]) // 2 for x in sent) / s, len(n),
                 ", podium" if max(jumps(own, p)) > 100 else ""))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("exe")
    ap.add_argument("case", nargs="*")
    ap.add_argument("--scenario", default="lan")
    ap.add_argument("--frames", type=int, default=0)
    ap.add_argument("--shots", default="")
    o = ap.parse_args()
    names = o.case or list(CASES)
    good = True
    with cf.ThreadPoolExecutor(2 * 6) as ex:
        res = {(c, i): ex.submit(regress.run, o.exe, "%s-%d" % (o.scenario, i), 10 + list(CASES).index(c), o.shots, o.frames, CASES[c], step=STEPS.get(c, (1, 1))[i]) for c in names for i in (0, 1)}
        res = {k: v.result() for k, v in res.items()}
    for c in names:
        two = [res[c, i] + ("%s.%s-%d.%d" % (os.path.basename(os.path.dirname(os.path.abspath(o.exe))), o.scenario, i, 10 + list(CASES).index(c)),) for i in (0, 1)]
        good &= all(x[0] for x in two)
        report(c, CASES[c], two)
    sys.exit(0 if good else 1)


if __name__ == "__main__":
    main()
