"""launchertest.py EXE

EXE started as RecompLauncher starts it, after recomplauncher.json: alone in a folder, the game in another one (letters outside ASCII in
its name), settings written before the first start. Both games must give the baseline's lines, keep everything in the launcher's folder,
take over a save of the retail game, write nothing into the game's folder, and end with code 10 without the game. Windows, half a minute.
Exit code 1: a step failed."""
import concurrent.futures as cf
import ctypes
import ctypes.wintypes as W
import gzip
import json
import os
import re
import shutil
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401
import regress  # noqa: E402

RUN = os.path.join(regress.ROOT, "build", "run", "launcher")
FILE = json.load(open(os.path.join(regress.ROOT, "recomplauncher.json"), encoding="utf-8"))
GAMES = {"raymanm": ("game", "RaymanM", "menu", "ref"), "arena": ("arena", "Rayman Arena", "race", "arena")}


class StartupInfo(ctypes.Structure):
    _fields_ = [("cb", W.DWORD), ("lpReserved", W.LPWSTR), ("lpDesktop", W.LPWSTR), ("lpTitle", W.LPWSTR), ("numbers", W.DWORD * 8), ("words", W.WORD * 2), ("lpReserved2", ctypes.c_void_p), ("handles", W.HANDLE * 3)]


class ProcessInformation(ctypes.Structure):
    _fields_ = [("hProcess", W.HANDLE), ("hThread", W.HANDLE), ("dwProcessId", W.DWORD), ("dwThreadId", W.DWORD)]


def files(d):
    """what lies in the folder itself, not behind the links to the data"""
    found = []
    for r, ds, fs in os.walk(d):
        ds[:] = [x for x in ds if not os.path.isjunction(os.path.join(r, x))]
        found += [os.path.join(r, f) for f in fs]
    return sorted(found)


def program(name):
    """alone in its folder"""
    os.makedirs(os.path.join(RUN, name))
    return shutil.copy(EXE, os.path.join(RUN, name, FILE["start"]["program"][0]))


def start(name, args, env):
    exe = program(name)
    e = {k: v for k, v in os.environ.items() if k != "RAYMANM_USER_DIR"}
    return subprocess.Popen([exe] + args, cwd=os.path.dirname(exe), env=dict(e, SDL_AUDIO_DRIVER="dummy", LOCALAPPDATA=os.path.join(RUN, "none"), RECOMPLAUNCHER="1", **env), stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL)


def play(game):
    source, section, scen, base = GAMES[game["id"]]
    source = os.path.join(regress.ROOT, "build", source)
    folder = os.path.join(RUN, "Jürgen ñ " + source[-5:].strip("\\"))
    data = os.path.join(RUN, "data " + game["id"])
    for f in os.listdir(source):
        if os.path.isdir(os.path.join(source, f)) and f not in ("Videos", "DX8_LOC"):
            os.makedirs(folder, exist_ok=True)
            regress.link(os.path.join(source, f), os.path.join(folder, f))
    inputs = {i["id"]: i for i in FILE["inputs"]}
    other = os.path.join(regress.ROOT, "build", "arena" if game["id"] == "raymanm" else "game")
    check = [inputs[i]["check"]["file"] for i in game["inputs"]]
    good = report(game["id"], "its folder is known, the other game's is not", all(os.path.isfile(os.path.join(folder, c)) and not os.path.isfile(os.path.join(other, c)) for c in check))
    script = os.path.join(regress.SCEN, *(["arena"] if base == "arena" else []), scen + ".txt")
    frames = re.search(r"frames (\d+)", open(script).readline())[1]
    args = [a.replace("{input:%s}" % i, folder) for a in game["args"] for i in game["inputs"]]

    def once(data, frames):
        """the first start with the launcher's settings"""
        ini = [c for c in FILE["config"] if c["id"] == game["id"]][0]["file"][0]["path"].replace("{data}", data)
        os.makedirs(os.path.dirname(ini))
        open(ini, "w").write(regress.UBI.replace("[RaymanM]", "[%s]" % section) % folder)
        out = data + ".txt"
        code = start(os.path.basename(data)[5:], args, dict(RECOMPLAUNCHER_DATA=data, RM_REGRESS_OUT=out, RM_REGRESS_INPUT=script, RM_REGRESS_FRAMES=frames)).wait(300)
        return report(game["id"], "ends with code 0", code == 0), open(out).read().split("\n") if os.path.exists(out) else []

    before = files(folder)
    ok, lines = once(data, frames)
    good &= ok
    good &= regress.compare(game["id"] + ", " + scen, lines, gzip.open(os.path.join(regress.ROOT, "tests", "baseline", base, scen + ".txt.gz"), "rt").read().split("\n"))
    good &= report(game["id"], "nothing new in the game's folder", files(folder) == before)
    os.makedirs(os.path.join(folder, "Menu", "SaveGame"))  # where the retail game has its saves
    open(os.path.join(folder, "Menu", "SaveGame", "old.sav"), "wb").write(b"an old save")
    good &= once(data + " 2", "60")[0]
    good &= report(game["id"], "old save taken over", os.path.isfile(os.path.join(game["saves"][0].replace("{data}", data + " 2"), "old.sav")))
    good &= report(game["id"], "nothing new beside the program", os.listdir(os.path.join(RUN, game["id"])) == ["RaymanM.exe"])
    return good


def without():
    """the box on a desktop nobody sees is closed; the code is the one the launcher explains"""
    u, k = ctypes.WinDLL("user32"), ctypes.WinDLL("kernel32")
    call = ctypes.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
    u.CreateDesktopW.restype = W.HANDLE
    u.CreateDesktopW.argtypes = [W.LPCWSTR, ctypes.c_void_p, ctypes.c_void_p, W.DWORD, W.DWORD, ctypes.c_void_p]
    u.EnumDesktopWindows.argtypes = [W.HANDLE, call, W.LPARAM]
    name = "rm_launcher_%d" % os.getpid()
    desk = u.CreateDesktopW(name, None, None, 0, 0x10000000, None)  # GENERIC_ALL
    exe = program("without")
    info, process, code = StartupInfo(cb=ctypes.sizeof(StartupInfo), lpDesktop=name), ProcessInformation(), W.DWORD()
    line = ctypes.create_unicode_buffer('"%s" "--game-dir=%s"' % (exe, os.path.join(RUN, "nowhere")))
    if not desk or not k.CreateProcessW(exe, line, None, None, False, 0, None, os.path.dirname(exe), ctypes.byref(info), ctypes.byref(process)):
        return report("without", "starts", False)
    close = call(lambda h, _: bool(u.PostMessageW(W.HWND(h), 0x10, W.WPARAM(0), W.LPARAM(0))) or True)  # WM_CLOSE
    end = time.time() + 20
    while k.WaitForSingleObject(process.hProcess, 200) and time.time() < end:
        u.EnumDesktopWindows(desk, close, 0)
    k.TerminateProcess(process.hProcess, 99)
    k.GetExitCodeProcess(process.hProcess, ctypes.byref(code))
    return report("without", "ends with code 10, which is explained", code.value == 10 and "10" in FILE["exit_codes"])


def report(what, name, good):
    print("%-9s %-50s %s" % (what, name, "ok" if good else "FAILED"), flush=True)
    return good


def clean(d):
    for r, ds, _ in os.walk(d):
        for x in list(ds):
            if os.path.isjunction(os.path.join(r, x)):
                os.rmdir(os.path.join(r, x))
                ds.remove(x)
    shutil.rmtree(d, ignore_errors=True)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    EXE = os.path.abspath(sys.argv[1])
    clean(RUN)
    os.makedirs(RUN)
    with cf.ThreadPoolExecutor(2) as ex:
        good = all(list(ex.map(play, FILE["games"])))
    good &= without()
    sys.exit(0 if good else 1)
