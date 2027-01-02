"""regress.py EXE [SCENARIO ..] [--runs N] [--save DIR] [--against DIR] [--size WxH] [--part X] [--shots N,N] [--peer EXE] [--packets DIR]

Runs the scenarios of tools/scenarios (all of them without a name; "levels": the level sweep) with an exe that has the harness of
src/app/regress.c, side by side, each in a folder of its own under build/run. No run takes the focus or the mouse.

  --runs N       every scenario N times; the runs must give the same lines
  --save DIR     keep each scenario's lines as DIR/NAME.txt.gz (a baseline)
  --against DIR  compare with the lines kept there
  --arena        Rayman Arena: the data in build/arena, the scenarios of tools/scenarios/arena
  --peer EXE     only LAN scenarios: every instance but the host (number 0) runs this exe
  --packets DIR  keep the packets of the first run of each LAN instance as DIR/NAME.txt.gz
  --size WxH     another size of the window; the baselines are of 640x480, the camera and the finder of another shape differ
  --part X       with Interpolation=1, every picture at the part X (0 to 1) of the way from the frame before to its own
  --shots N,N    pictures of these frames: build/run/BUILD.NAME.0/shotNNNNN.png (BUILD: the folder of the exe)

A scenario is a script (see src/app/regress.c) whose first line is "# frames N", or "# frames N net M" for a LAN game of
M instances, which are compared as NAME-0, NAME-1 .. ("net M menu": the menu opens and joins the game, not the harness),
and with "unused" at its end the game shows its unused content.  "levels" takes the menus of
"race" (levels of TribeBin) and "battle" (FishBin) and visits every level of the game in eight runs; level-NAME is one level alone. Exit code 1: a run
crashed, hung or differs."""
import argparse
import concurrent.futures as cf
import ctypes
import glob
import gzip
import json
import os
import random
import re
import shutil
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RUN = os.path.join(ROOT, "build", "run")
GAME = os.path.join(ROOT, "build", "game")  # a copy of the installed game: runs never see the original
SCEN = os.path.join(ROOT, "tools", "scenarios")
WINDOWS = os.name == "nt"
MACOS = sys.platform == "darwin"
DLLS = ("MSVCP60.DLL", "binkw32.dll", "stlport_vc6.4.1.b6.dll") if WINDOWS else ()  # of the reference
STILL = 60  # seconds of processor time a run may use without a new line; a level loads in five
WALL = 600  # and seconds that may pass: on a busy computer a level loads for minutes
ENTER = 2292  # level sweep: the frame at which "race" and "battle" load their level
PREFIX = ""  # of the folders of the runs, by edition
GROUP = random.randrange(1, 60000)  # LAN games of this call: their addresses
STAY = 1000  # and how long each level runs; the players are free after 300 frames

UBI = """[RaymanM]
Directory=%s
Language=English
Adapter=0
Identifier=00000000-0000-0000-0000-000000000000
Gli_Mode=0 - 640 x 480 x 32
TexturesFile=tex32.cnt
VignettesFile=vignette.cnt
TexturesMem=Agp
TexturesCompressed=0
TnL=1
TriLinear=1
DynamicShadows=1
StaticShadows=1
Outline=0
SoundOnHD=0
Complete=1
YamakasiVideo=0
Video_BPP=32
Video_WantedQuality=0
Video_RealQuality=0
Video_AutoAdjustQuality=0
"""


def arena():
    global GAME, SCEN, DLLS, ENTER, STAY, PREFIX
    GAME, SCEN, DLLS, ENTER, PREFIX = os.path.join(ROOT, "build", "arena"), os.path.join(SCEN, "arena"), DLLS[1:], 2302, "arena-"
    STAY = 900  # bonus2 is lost by then, and a later key of the script would lead back to the menu


def link(source, name):
    if WINDOWS:
        import _winapi
        _winapi.CreateJunction(source, name)
    else:
        os.symlink(source, name)


def folder(name, exe, ini=""):
    d = os.path.join(RUN, name)
    if os.path.isdir(d):  # only what a run made: links are removed as links
        for f in os.listdir(d):
            p = os.path.join(d, f)
            if WINDOWS and os.path.isjunction(p):
                os.rmdir(p)
            elif os.path.isdir(p) and not os.path.islink(p):
                shutil.rmtree(p)
            else:
                os.remove(p)
    os.makedirs(os.path.join(d, "UbiSoft"), exist_ok=True)
    for f in os.listdir(GAME):
        if os.path.isdir(os.path.join(GAME, f)) and f not in ("Videos", "DX8_LOC"):
            link(os.path.join(GAME, f), os.path.join(d, f))
    for f in DLLS:
        shutil.copy(os.path.join(GAME, f), d)
    if os.path.basename(exe) == "R_Arena.exe":  # the original program, with the harness as one of its libraries
        shutil.copy(os.path.join(ROOT, "build", "ref", "arena", "dinput8.dll"), d)
    if WINDOWS:
        shutil.copy(exe, os.path.join(d, "RaymanM.exe"))
    else:  # a copy could still be open for writing in a process that another thread starts
        os.link(exe, os.path.join(d, "RaymanM.exe"))
    text = UBI + ini
    open(os.path.join(d, "UbiSoft", "Ubi.ini"), "w").write(text % d + text.replace("[RaymanM]", "[Rayman Arena]") % d)
    return d


def levels():
    """[scenario whose menus lead to the data folder, its levels]"""
    return [(s, [d.lower() for d in sorted(os.listdir(os.path.join(GAME, f)))
                 if os.path.isdir(os.path.join(GAME, f, d))
                 and d.lower() + ".lvl" in (x.lower() for x in os.listdir(os.path.join(GAME, f, d)))])
            for f, s in (("TribeBin", "race"), ("FishBin", "battle"))]


def sweep():
    """levels-SCENARIO-N -> its levels, one after the other: the menus are gone through once for all of them"""
    return {"levels-%s-%d" % (s, k): names[k::4] for s, names in levels() for k in range(4)}


def head(scen):
    return open(os.path.join(SCEN, scen + ".txt")).readline()


def lan(scen):
    """the instances of a LAN scenario, [] for the others"""
    m = re.search(r" net (\d)", head(scen)) if os.path.exists(os.path.join(SCEN, scen + ".txt")) else None
    return ["%s-%d" % (scen, i) for i in range(int(m[1]))] if m else []


def group(scen, k):
    return GROUP + 32 * k + sorted(os.listdir(SCEN)).index(scen + ".txt")


def forget(group):
    """remove what an earlier run of the group has left of its turns (src/app/Specif/LNX_turns.c)"""
    if MACOS:
        libc = ctypes.CDLL(None)
        libc.shm_unlink(b"/RM_REGRESS_%d_M" % group)
        for i in range(4):
            libc.sem_unlink(b"/RM_REGRESS_%d_%d" % (group, i))
    for f in glob.glob("/dev/shm/*RM_REGRESS_%d_*" % group):
        os.remove(f)


def used(p):
    """seconds of processor time a running process has used"""
    if MACOS:
        t = subprocess.run(["ps", "-o", "time=", "-p", str(p.pid)], capture_output=True, text=True).stdout.strip()
        return sum(float(x) * 60 ** i for i, x in enumerate(reversed(t.split(":")))) if t else 0
    if os.name != "nt":
        try:
            f = open("/proc/%d/stat" % p.pid).read().rsplit(")", 1)[1].split()
        except OSError:
            return 0
        return (int(f[11]) + int(f[12])) / os.sysconf("SC_CLK_TCK")
    t = [ctypes.c_uint64() for _ in range(4)]  # created, ended, kernel, user: in 100 ns
    ctypes.windll.kernel32.GetProcessTimes(ctypes.c_void_p(int(p._handle)), *map(ctypes.byref, t))
    return (t[2].value + t[3].value) / 1e7


def run(exe, scen, k, shots, frames=0, line="", far=None, step=1):
    """step: a frame only every step/60 s, in a LAN game
    far: the other instances are on another computer (farlan.py), its address, or "" for the one that is asked;
    OnlineServer=NAME on all of them: by way of a server"""
    net = re.fullmatch(r"(.+)-(\d)", scen)
    net = net if net and scen in lan(net[1]) else None
    names = [scen[6:]] if scen.startswith("level-") else sweep()[scen] if scen.startswith("levels-") else []
    script = os.path.join(SCEN, ([s for s, n in levels() if names[0] in n][0] if names else net[1] if net else scen) + ".txt")
    frames = frames or (ENTER + len(names) * STAY if names else int(re.search(r"frames (\d+)", open(script).readline())[1]))
    d = folder("%s.%s%s.%d" % (os.path.basename(os.path.dirname(os.path.abspath(exe))), PREFIX, scen, k), exe, "UnusedContent=1\n" if " unused" in open(script).readline() else "")
    out = os.path.join(d, "out.txt")
    e = dict(os.environ, RM_WINDIR=d, RAYMANM_USER_DIR=os.path.join(d, "UbiSoft"), RM_REGRESS_OUT=out, RM_REGRESS_INPUT=script, RM_REGRESS_FRAMES=str(frames),
             RM_REGRESS_SHOTS=shots, RM_REGRESS_LEVEL=",".join(names), RM_REGRESS_STAY=str(STAY))
    if far:
        ini = os.path.join(d, "UbiSoft", "Ubi.ini")
        s = open(ini).read()
        open(ini, "w").write(s.replace("Adapter=0", "Adapter=0\n" + (far if "=" in far else "LanAddresses=" + far)))
    if MACOS:
        e["SDL_MAC_BACKGROUND_APP"] = "1"  # no icon in the dock, and the focus stays where it is
    if line:
        e["RM_REGRESS_LINE"] = line
    if step != 1:
        e["RM_REGRESS_STEP"] = str(step)
    if net:
        e.update(RM_REGRESS_PACKETS=os.path.join(d, "packets.txt"), RM_REGRESS_NET="%s/%d%s" % (net[2], len(lan(net[1])), (" menu" if " menu" in head(net[1]) else "") + (" far" if far is not None else "")), RM_REGRESS_GROUP=str(group(net[1], k)))
    t = time.time()
    p = subprocess.Popen([os.path.join(d, "RaymanM.exe")], cwd=d, env=e, stdin=subprocess.DEVNULL,
                         stdout=subprocess.DEVNULL, stderr=open(os.path.join(d, "err.txt"), "w"))
    code, size, moved, cpu = None, -1, t, 0
    while code is None:
        try:
            code = p.wait(2)
        except subprocess.TimeoutExpired:
            now = os.path.getsize(out) if os.path.exists(out) else 0
            if now != size:
                size, moved, cpu = now, time.time(), used(p)
            elif used(p) - cpu > STILL or time.time() - moved > WALL:
                p.kill()
                p.wait()
                code = "hung"
    lines = open(out).read().split("\n") if os.path.exists(out) else []
    ok = code == 0 and "# end" in lines
    note = open(os.path.join(d, "err.txt")).read().strip()
    print("%-16s run %d: %s, %d of %d frames, %.0f s %s" % (scen, k, "ok" if ok else "FAILED (%s)" % code,
          sum(1 for x in lines if x[:1].isdigit()), frames, time.time() - t, note), flush=True)
    for f in glob.glob(os.path.join(d, "shot*.bmp")):
        try:
            from PIL import Image
        except ImportError:  # the pictures stay as they are
            break
        Image.open(f).convert("RGB").save(f[:-3] + "png")
        os.remove(f)
    return ok, lines


def packets(d, group):
    """an instance's packets, without the broadcasts of LAN games that ran next to it"""
    own = "127.%d.%d." % (group >> 8, group & 255)
    return [x for x in open(os.path.join(d, "packets.txt")).read().split("\n")
            if x and (re.match(r"-|127\.0\.0\.1:|127\.255\.255\.255:", x.split()[2]) or x.split()[2].startswith(own))]


def compare(name, a, b):
    """the first line that differs, and which fields"""
    a, b = ([x for x in y if x[:1].isdigit()] for y in (a, b))
    n = sum(1 for x, y in zip(a, b) if x != y)
    if n == 0 and len(a) == len(b):
        print("%-24s same, %d frames, last %s" % (name, len(a), a[-1].split("hash=")[-1] if a else "-"))
        return True
    for x, y in zip(a, b):
        if x != y:
            f = [p.split("=")[0] for p, q in zip(x.split(), y.split()) if p != q]
            print("%-24s DIFFERENT: %d of %d/%d frames, first %s: %s" % (name, n, len(a), len(b), x.split()[0], f))
            return False
    print("%-24s DIFFERENT length: %d and %d frames" % (name, len(a), len(b)))
    return False


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("exe")
    ap.add_argument("scenario", nargs="*")
    ap.add_argument("--runs", type=int, default=1)
    ap.add_argument("--save")
    ap.add_argument("--against")
    ap.add_argument("--size", default="640x480")
    ap.add_argument("--part", type=float)
    ap.add_argument("--shots", default="")
    ap.add_argument("--peer")
    ap.add_argument("--packets")
    ap.add_argument("--arena", action="store_true")
    o = ap.parse_args()
    global UBI
    UBI = UBI.replace("640 x 480", o.size.replace("x", " x "))
    if o.part is not None:
        UBI += "Interpolation=1\n"
        os.environ["RM_REGRESS_PART"] = str(o.part)
    if o.arena:
        arena()
    if not os.path.isdir(GAME):
        shutil.copytree(json.load(open(os.path.join(ROOT, "local.json")))["game"], GAME)
    names = o.scenario or sorted(os.path.splitext(f)[0] for f in os.listdir(SCEN) if f.endswith(".txt"))
    if o.peer:
        names = [n for n in names if lan(n)]
    if "levels" in names:
        names = [n for n in names if n != "levels"] + list(sweep())
    names = [i for n in names for i in lan(n)] + [n for n in names if not lan(n)]  # those of one game start together
    good = True
    with cf.ThreadPoolExecutor(12) as ex:
        res = {(s, k): ex.submit(run, o.peer if o.peer and not s.endswith("-0") else o.exe, s, k, o.shots) for k in range(o.runs) for s in names}
        res = {k: v.result() for k, v in res.items()}
    for s in names:
        good &= all(res[s, k][0] for k in range(o.runs))
        for k in range(1, o.runs):
            good &= compare("%s run 0 / %d" % (s, k), res[s, 0][1], res[s, k][1])
        if o.against:
            good &= compare(s + " / baseline", res[s, 0][1], gzip.open(os.path.join(o.against, s + ".txt.gz"), "rt").read().split("\n"))
        if o.packets and lan(s[:-2]):
            exe = o.peer if o.peer and not s.endswith("-0") else o.exe
            d = os.path.join(RUN, "%s.%s%s.0" % (os.path.basename(os.path.dirname(os.path.abspath(exe))), PREFIX, s))
            os.makedirs(o.packets, exist_ok=True)
            with gzip.GzipFile(os.path.join(o.packets, s + ".txt.gz"), "wb", mtime=0) as f:
                f.write(("\n".join(packets(d, group(s[:-2], 0))) + "\n").encode())
        if o.save and all(res[s, k][0] for k in range(o.runs)):
            os.makedirs(o.save, exist_ok=True)
            with gzip.GzipFile(os.path.join(o.save, s + ".txt.gz"), "wb", mtime=0) as f:
                f.write("\n".join(res[s, 0][1]).encode())
    sys.exit(0 if good else 1)


if __name__ == "__main__":
    main()
