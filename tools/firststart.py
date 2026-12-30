"""firststart.py EXE REFERENCE

The first start of EXE: no settings, a save of the retail game in the game's folder, letters outside ASCII in the folder's name. The
scenarios "menu" and "race" must run as with REFERENCE (the VC6 build), which gets the same save and the usual settings; settings
and save must be in the user's folder afterwards. About a minute. Exit code 1: a step failed."""
import concurrent.futures as cf
import os
import sys
import threading

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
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
    if exe == PORT:
        os.remove(os.path.join(d, "UbiSoft", "Ubi.ini"))
    return d


def main(exe, ref):
    global SAVE, PORT, PORT_RUN, REF_RUN
    run = REF_RUN = regress.RUN
    PORT, PORT_RUN = exe, os.path.join(run, "Jürgen ñ")
    ok, _ = regress.run(ref, "race", 8, "")  # writes a save
    part = os.path.basename(os.path.dirname(os.path.abspath(ref)))
    SAVE = open(os.path.join(run, "%s.race.8" % part, "MENU", "SaveGame", "raymanm.sav"), "rb").read()
    regress.folder = folder
    os.environ["LOCALAPPDATA"] = os.path.join(run, "none")  # not the user's own files
    with cf.ThreadPoolExecutor(4) as ex:
        refs = [ex.submit(regress.run, ref, s, 9, "") for s in SCEN]
        ports = [ex.submit(regress.run, exe, s, 9, "") for s in SCEN]
        for s, a, b in zip(SCEN, ports, refs):
            ok &= a.result()[0] and b.result()[0] and regress.compare(s + " / reference", a.result()[1], b.result()[1])
            d = os.path.join(PORT_RUN, "%s.%s.9" % (os.path.basename(os.path.dirname(os.path.abspath(exe))), s), "UbiSoft")
            new = open(os.path.join(d, "SaveGame", "raymanm.sav"), "rb").read()
            old = open(os.path.join(run, "%s.%s.9" % (part, s), "MENU", "SaveGame", "raymanm.sav"), "rb").read()
            for what, right in (("settings are there", os.path.exists(os.path.join(d, "Ubi.ini"))), ("save as the reference's, %d bytes" % len(new), new == old)):
                print("%-9s %-50s %s" % (s, what, "ok" if right else "WRONG"))
                ok &= right
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:3]))
