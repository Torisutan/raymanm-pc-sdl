"""farlan.py EXE INSTANCE [--peer ADDRESS] [--server NAME] [--arena] [--same] [--against tests/baseline/ref] [SCENARIO ..]

A LAN scenario between two computers: started on each of them with the same scenarios, INSTANCE 0 on the host and 1 on the other, which
gets the host's address. The game's packets go over the network as they do for a player; turnlink (tests/turnlink.c, beside EXE)
passes the turns on, so that the lines are those of the baseline.

--server: by way of a server for games over the internet (tools/server), on both.
--same: both are network namespaces of one computer (lantest.sh), which have the turns in common; INSTANCE 0 is started first."""
import argparse
import gzip
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import regress  # noqa: E402

PORT = "41900"  # of turnlink, by TCP


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("exe")
    ap.add_argument("instance", type=int)
    ap.add_argument("scenario", nargs="*", default=["lan", "lan-finish", "lan-client"])
    ap.add_argument("--peer", default="")
    ap.add_argument("--server")
    ap.add_argument("--arena", action="store_true")
    ap.add_argument("--same", action="store_true")
    ap.add_argument("--against")
    o = ap.parse_args()
    if o.arena:
        regress.arena()
    regress.GROUP = 100  # the same on both
    good = True
    for s in o.scenario:
        name, group = "%s-%d" % (s, o.instance), regress.group(s, 0)
        if not (o.same and o.instance):
            regress.forget(group)
        exe = os.path.join(os.path.dirname(os.path.abspath(o.exe)), "turnlink" + (".exe" if regress.WINDOWS else ""))
        p = None if o.same else subprocess.Popen([exe, str(group), str(o.instance), PORT] + ([o.peer] if o.peer else []))
        ok, lines = regress.run(o.exe, name, 0, "", far="OnlineServer=" + o.server if o.server else o.peer)
        if p and not ok:
            p.kill()
        good &= ok and (p is None or p.wait(20) == 0)
        if o.against:
            good &= regress.compare(name + " / baseline", lines, gzip.open(os.path.join(o.against, name + ".txt.gz"), "rt").read().split("\n"))
    sys.exit(0 if good else 1)


if __name__ == "__main__":
    main()
