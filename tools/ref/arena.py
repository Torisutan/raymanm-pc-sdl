"""arena.py : the test harness for the original program of Rayman Arena -> build/ref/arena/dinput8.dll

The harness is the reference's (link.py, commit HARNESS), compiled with VC6 against the headers of the import; arena.h
puts the addresses of R_Arena.exe in place of the engine's names. No LAN games yet."""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link as K  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(K.REF, "arena")
HAR = os.path.join(K.REF, "harness", "src")


def change(s, pairs):
    for old, new in pairs:
        assert s.count(old) == 1, (s.count(old), old)
        s = s.replace(old, new)
    return s


def cut(s, first, last):
    """without the part from first up to last"""
    i = s.index(first)
    return s[:i] + s[s.index(last, i):]


def main():
    os.makedirs(OUT, exist_ok=True)
    s = open(os.path.join(HAR, "src", "app", "regress.c"), encoding="latin1").read()
    s = change(s, [('#include "NET/netsession.h"\n', '#include "%s"\n' % os.path.join(HERE, "arena.h").replace("\\", "/")),
                   ("RND_g_stRandomStructure.a_ulIndex", "ARENA_g_a_ulRandomIndex"),
                   ("fn_p_stDynamGetDynamics(M_GetMSHandle(p_stPlayer, Dynam))", "M_GetMSHandle(p_stPlayer, Dynam)->p_stDynamics"),
                   ("        fn_vStartNet();\n", "        ;\n"),
                   # its sound library reads freed memory when the program ends (docs/BUGS.md)
                   ("        ExitProcess(0);\n", "        TerminateProcess(GetCurrentProcess(), 0);\n")])
    s = cut(s, "static void fn_vPipelineInteger", "static void fn_vPlaceAndEnd")
    open(os.path.join(OUT, "regress.c"), "w", encoding="latin1").write(s)
    h = open(os.path.join(HAR, "tools", "ref", "hook.c"), encoding="latin1").read()
    h = change(h, [('"RaymanM2"', '"R_Arena2"'),
                   ("(unsigned long)g_pfnSoundRandom < 0x60", "(unsigned long)g_pfnSoundRandom < 0xA0"),  # two of them there
                   ("    if (f == GAM_PC_fn_ulEngineThreadProc)\n", "    if (0)\n"),
                   ("extern DWORD WINAPI GAM_PC_fn_ulEngineThreadProc(LPVOID lpParameter);\n", ""),
                   ("        waveOutSetVolume(NULL, 0); /* this process only: a run makes no noise */\n        if (d_pfn[3]",
                    "        waveOutSetVolume(NULL, 0);\n        SetUnhandledExceptionFilter(fn_lCrash);\n        if (d_pfn[3]")])
    h += "\n/* the engine runs in the main thread */\nvoid ARENA_fn_vStart(void)\n{\n    gs_ulEngineThread = GetCurrentThreadId();\n}\n"
    open(os.path.join(OUT, "hook.c"), "w", encoding="latin1").write(h)
    inc = [os.path.join(K.SRC, "include"), os.path.join(HAR, "include"), os.path.join(K.SRC, "src")]
    objs = [K.compile_(f, OUT, inc) for f in (os.path.join(OUT, "regress.c"), os.path.join(OUT, "hook.c"), os.path.join(HERE, "arena.c"))]
    p = subprocess.run([os.path.join(K.BIN, "LINK.EXE"), "/nologo", "/dll", "/out:dinput8.dll", "/map:dinput8.map", "/base:0x38000000",
                        "/export:DirectInput8Create=_ARENA_fn_hDirectInput8Create@20"] + objs + [n + ".lib" for n in
                        "msvcrt kernel32 user32 winmm ws2_32".split()], env=K.env(), capture_output=True, text=True, cwd=OUT)
    print((p.stdout + p.stderr).strip() or "build/ref/arena/dinput8.dll")
    sys.exit(p.returncode)


if __name__ == "__main__":
    main()
