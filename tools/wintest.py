"""wintest.py EXE

The window's events, with the harness (no focus, no sound) on a desktop nobody sees, three runs side by side of the scenario "training": one is minimised for
a while; it must stand still, go on afterwards and give the same lines as the
baseline, but for the clock in the frame of the pause. Another does the same in full screen and goes to
a window and back with F11 before. The third is closed; it must end by itself.
About 45 seconds. Exit code 1: a step failed."""
import concurrent.futures as cf
import ctypes as C
import ctypes.wintypes as W
import gzip
import os
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import desktop  # noqa: E402
import lowprio  # noqa: E402,F401
import regress  # noqa: E402

u = C.WinDLL("user32")
u.GetWindowRect.argtypes = [W.HWND, C.POINTER(W.RECT)]
u.GetWindowTextW.argtypes = [W.HWND, W.LPWSTR, C.c_int]
u.PostMessageW.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]
u.ShowWindow.argtypes = [W.HWND, C.c_int]


def window(pid):
    """the game's; a bare desktop gives the program others, which Windows makes"""
    found = []

    @C.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
    def each(h, _):
        p = W.DWORD()
        u.GetWindowThreadProcessId(h, C.byref(p))
        name = C.create_unicode_buffer(20)
        u.GetClassNameW(W.HWND(h), name, 20)
        if p.value == pid and u.IsWindowVisible(h) and name.value == "SDL_app":
            found.append(h)
        return True
    u.EnumWindows(each, 0)
    return found[0] if found else None


def title(h):
    t = C.create_unicode_buffer(200)
    u.GetWindowTextW(h, t, 200)
    return t.value


def extent(h):
    r = W.RECT()
    u.GetWindowRect(h, C.byref(r))
    return r.right - r.left, r.bottom - r.top


def play(exe, what):
    d = regress.folder("wintest." + what, exe)
    if what == "full":
        ini = os.path.join(d, "UbiSoft", "Ubi.ini")
        s = open(ini).read()
        open(ini, "w").write(s.replace("Gli_Mode=0", "Gli_Mode=1"))
    out = os.path.join(d, "out.txt")
    e = dict(os.environ, RM_WINDIR=d, RAYMANM_USER_DIR=os.path.join(d, "UbiSoft"), RM_REGRESS_OUT=out, RM_REGRESS_INPUT=os.path.join(regress.SCEN, "training.txt"), RM_REGRESS_FRAMES="4000")
    p = subprocess.Popen([os.path.join(d, "RaymanM.exe")], cwd=d, env=e, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL)
    steps = []

    def size(more_than=None, wait=30):
        """of the lines written; waits until they are more"""
        end = time.time() + wait
        while True:
            n = os.path.getsize(out) if os.path.exists(out) else 0
            if more_than is None or n > more_than or time.time() > end or p.poll() is not None:
                return n
            time.sleep(0.05)

    def step(name, good):
        steps.append(good)
        print("%-9s %-32s %s" % (what, name, "ok" if good else "FAILED"), flush=True)

    try:
        step("runs", size(100000) > 100000)
        h = window(p.pid)
        if what == "closed":
            u.PostMessageW(h, 0x10, 0, 0)  # WM_CLOSE
            try:
                code = p.wait(10)
            except subprocess.TimeoutExpired:
                code = "none"
            step("ended, exit code %s" % code, code == 0 and "# end" not in open(out).read())
        else:
            if what == "full":
                screen = (u.GetSystemMetrics(0), u.GetSystemMetrics(1))
                step("fills the screen, %d x %d" % screen, extent(h) == screen)
                for name, good in (("a window", lambda e: e[0] < screen[0]), ("full screen again", lambda e: e == screen)):
                    u.PostMessageW(h, 0x100, 0x7A, 0x570001)  # WM_KEYDOWN, VK_F11
                    u.PostMessageW(h, 0x101, 0x7A, 0xC0570001 - (1 << 32))
                    time.sleep(2)
                    step("F11: %s, %d x %d" % ((name,) + extent(h)), good(extent(h)))
            u.ShowWindow(h, 7)  # SW_SHOWMINNOACTIVE
            time.sleep(2)
            n = size()
            time.sleep(3)
            step("stands still, title %r" % title(h), size() == n and title(h).endswith("- pause"))
            u.ShowWindow(h, 4)  # SW_SHOWNOACTIVATE
            step("goes on", size(n) > n)
            step("title %r" % title(h), title(h) == "Rayman M")
            p.wait(60)
            base = gzip.open(os.path.join(regress.ROOT, "tests", "baseline", "ref", "training.txt.gz"), "rt").read()
            a, b = ([x.split() for x in t.split("\n") if x[:1].isdigit()] for t in (open(out).read(), base))
            differ = [{p.split("=")[0] for p, q in zip(x, y) if p != q} for x, y in zip(a, b) if x != y]
            step("%d frames, %d differ" % (len(a), len(differ)), len(a) == len(b) and len(differ) <= 1 and all(x <= {"timer", "hash"} for x in differ))
    finally:
        if p.poll() is None:
            p.kill()
    return all(steps)


if __name__ == "__main__":
    desktop.enter()
    with cf.ThreadPoolExecutor() as pool:
        sys.exit(0 if all(pool.map(lambda w: play(os.path.abspath(sys.argv[1]), w), ("paused", "full", "closed"))) else 1)
