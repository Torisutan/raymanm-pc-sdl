"""firststart.py EXE REFERENCE

The first start of EXE: no settings, a save of the retail game in the game's folder, letters outside ASCII in the folder's name. The
scenarios "menu" and "race" must run as with the size of the picture set that the game chose for full screen, and with the usual settings and 640 x 480
as with REFERENCE (the VC6 build), which gets the same save. Settings and save must be in the user's folder afterwards. About a minute.
The first start is in full screen: on a desktop nobody sees, where the reference does not run ("first" in place of REFERENCE).
Exit code 1: a step failed."""
import concurrent.futures as cf
import os
import re
import sys
import threading

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import desktop  # noqa: E402
import lowprio  # noqa: E402,F401
import regress  # noqa: E402

SCEN = ("menu", "race")
make = regress.folder
lock = threading.Lock()


def folder(name, exe):
    """a run's folder with the save in it; the port's has letters outside ASCII in its name and no settings"""
    with lock:
        regress.RUN = PORT_RUN if exe == PORT else REF_RUN
        d = make(name, exe)
    os.makedirs(os.path.join(d, "Menu", "SaveGame"))
    open(os.path.join(d, "Menu", "SaveGame", "raymanm.sav"), "wb").write(SAVE)
    if name.endswith(".9") and exe == PORT:
        os.remove(os.path.join(d, "UbiSoft", "Ubi.ini"))
    elif exe == PORT:  # with settings nothing is taken over
        os.makedirs(os.path.join(d, "UbiSoft", "SaveGame"), exist_ok=True)
        open(os.path.join(d, "UbiSoft", "SaveGame", "raymanm.sav"), "wb").write(SAVE)
    return d


def main(exe, ref):
    global SAVE, PORT, PORT_RUN, REF_RUN
    run = REF_RUN = regress.RUN
    PORT, PORT_RUN = exe, os.path.join(run, "Jürgen ñ")
    kept = os.path.join(run, "firststart.sav")
    if ref == "first":
        SAVE = open(kept, "rb").read()
        regress.folder = folder
        with cf.ThreadPoolExecutor() as ex:
            return 0 if all([ok for ok, _ in ex.map(lambda s: regress.run(exe, s, 9, ""), SCEN)]) else 1
    ok, _ = regress.run(ref, "race", 8, "")  # writes a save
    part = os.path.basename(os.path.dirname(os.path.abspath(ref)))
    SAVE = open(os.path.join(run, "%s.race.8" % part, "MENU", "SaveGame", "raymanm.sav"), "rb").read()
    open(kept, "wb").write(SAVE)
    regress.folder = folder
    os.environ["LOCALAPPDATA"] = os.path.join(run, "none")  # not the user's own files
    with cf.ThreadPoolExecutor(4) as ex:
        refs = [ex.submit(regress.run, ref, s, 9, "") for s in SCEN]
        same = [ex.submit(regress.run, exe, s, 10, "") for s in SCEN]
        ok &= desktop.run([sys.executable, "-I", os.path.abspath(__file__), exe, "first"]) == 0
        refs, same = ([f.result() for f in x] for x in (refs, same))
        name = os.path.join(PORT_RUN, os.path.basename(os.path.dirname(os.path.abspath(exe))) + ".%s.%d", "UbiSoft")
        first = [open(os.path.join(os.path.dirname(name % (s, 9)), "out.txt")).read().split("\n") for s in SCEN]
        size = re.search(r"Gli_Mode=1 - (\d+ x \d+) x 32", open(os.path.join(name % (SCEN[0], 9), "Ubi.ini")).read()).group(1)
        print("the game chose", size)
        regress.UBI = regress.UBI.replace("640 x 480", size)
        sized = list(ex.map(lambda s: regress.run(exe, s, 11, ""), SCEN))
    for i, s in enumerate(SCEN):
        ok &= refs[i][0] and same[i][0] and sized[i][0]
        ok &= regress.compare(s + " / reference", same[i][1], refs[i][1])
        ok &= regress.compare(s + ", first start", first[i], sized[i][1])
        old = open(os.path.join(run, "%s.%s.9" % (part, s), "MENU", "SaveGame", "raymanm.sav"), "rb").read()
        for k in (9, 10):
            new = open(os.path.join(name % (s, k), "SaveGame", "raymanm.sav"), "rb").read()
            print("%-9s %-50s %s" % (s, "save as the reference's, %d bytes" % len(new), "ok" if new == old else "WRONG"))
            ok &= new == old
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:3]))
