"""link.py : the reference exe with the test harness -> build/ref/RaymanM_h.exe and .map

The reference is the untouched import (commit IMPORT) built with VC6 as the decompilation builds it. Its objects are
compiled once into build/ref/obj and kept; only the harness (src/app/regress.c, tools/ref/* of commit HARNESS) is
compiled again.
build/ref/lib holds the import libraries, the object order and the export list of the decompilation's own test link,
build/ref/RaymanM.exe and .map that link itself (docs/TESTING.md has the hashes). One field the original does not
initialize is set, and an element outside of an array is zero (DEFINED)."""
import concurrent.futures as cf
import io
import json
import os
import subprocess
import sys
import tarfile

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import lowprio  # noqa: E402,F401

IMPORT = "6ff7757"
HARNESS = "9601166"  # later the harness uses SDL, which VC6 cannot read
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REF = os.path.join(ROOT, "build", "ref")
SRC = os.path.join(REF, "import")
OBJ = os.path.join(REF, "obj")
LOCAL = json.load(open(os.path.join(ROOT, "local.json")))
VC6 = LOCAL["vc6"]
BIN = os.path.join(VC6, "VC98", "Bin")
DEFS = ["/Dinline=__inline", "/DWIN32", "/D_DLL_COMPILATION_MODE", "/DD_USE_LIPSYNC"]
NO_EH = {"netgame.cpp", "netgamehostapi.cpp", "netgameshareapi.cpp", "netgamelanapi.cpp"}
VC6_STL = {"netgameshare.cpp", "netgameshareapi.cpp"}
# What the original leaves undefined and a LAN run would depend on: whatever was in memory (docs/BUGS.md)
DEFINED = [("src/NET/netsharedvar.cpp", "m_iUnknown1C(0), m_bUnknown21(true)", "m_iUnknown1C(0), m_bUnknown20(false), m_bUnknown21(true)"),
           ("src/AI/DsgMem.c", "ret=p_fn_ucGetDsgVar((void *) M_ARRAY_ELEMENT(p_stArray,ucIndex),0,p_stGetSetParam);",
            "{ static C_TypeOfVector stNoElement; ret=p_fn_ucGetDsgVar(ucIndex < M_ARRAY_SIZE(p_stArray) ? "
            "(void *) M_ARRAY_ELEMENT(p_stArray,ucIndex) : (void *) &stNoElement,0,p_stGetSetParam); }")]
SYSLIBS = ("msvcrt kernel32 user32 gdi32 shell32 shlwapi winmm ws2_32 dsound dinput8 dinput d3dx8 dxguid advapi32 "
           "ole32 uuid msvcprt").split()


def env():
    e = dict(os.environ)
    e["PATH"] = os.pathsep.join([BIN, os.path.join(VC6, "Common", "MSDev98", "Bin"), e["PATH"]])
    e["LIB"] = os.pathsep.join([LOCAL["dx8lib"], os.path.join(VC6, "VC98", "Lib")])
    return e


def compile_(src, outdir, include):
    name = os.path.basename(src).lower()
    cpp = name.endswith(".cpp")
    os.makedirs(outdir, exist_ok=True)
    obj = os.path.join(outdir, os.path.splitext(os.path.basename(src))[0] + ".obj")
    e = env()
    stl = [LOCAL["stlport"]] if cpp and name not in VC6_STL and not name.startswith("snd") else []
    e["INCLUDE"] = os.pathsep.join(include + stl + [os.path.join(VC6, "VC98", "Include"), LOCAL["jpeg6b"]])
    flags = ["/nologo", "/c", "/O2", "/Gy", "/MD"] + (["-GX"] if cpp and name not in NO_EH else [])
    runs = 1
    if cpp and name.startswith("netgame"):  # built with an automatic precompiled header that existed already
        flags += ["-Gz", "-GR", "-YX", "-Fp" + obj[:-4] + ".pch"]
        runs = 2
    for _ in range(runs):
        p = subprocess.run([os.path.join(BIN, "CL.EXE")] + flags + DEFS + ["/Fo" + obj, src],
                           env=e, capture_output=True, text=True, errors="replace")
        if p.returncode:
            sys.exit("\n".join((p.stdout + p.stderr).splitlines()[:20]))
    if runs == 2:
        os.remove(obj[:-4] + ".pch")
    return obj


def link(name, objects, subsystem):
    rsp = os.path.join(REF, name + ".txt")
    open(rsp, "w").write("\n".join('"%s"' % o for o in objects))
    libs = [os.path.join(REF, "lib", f + ".lib") for f in "binkw32 d3d8 icmp jpeg6b stlport_vc6".split()]
    libs += [os.path.join(REF, "lib", "dinput8.lib") if n == "dinput8" else n + ".lib" for n in SYSLIBS]
    return subprocess.run([os.path.join(BIN, "LINK.EXE"), "/nologo", "/out:%s.exe" % name, "/map:%s.map" % name,
                           "/subsystem:" + subsystem, "/base:0x400000", "/machine:ix86", "/incremental:no", "/opt:ref",
                           "/opt:icf", "/force", "/nodefaultlib:stlport_vc6_static.lib", "/nodefaultlib:libcpmt.lib",
                           "@" + os.path.join(REF, "lib", "exports.txt"), "@" + rsp] + libs,
                          env=env(), capture_output=True, text=True, errors="replace", cwd=REF)


def main():
    if not os.path.isdir(SRC):
        tar = subprocess.run(["git", "-C", ROOT, "archive", IMPORT, "src", "include"], capture_output=True, check=True)
        tarfile.open(fileobj=io.BytesIO(tar.stdout)).extractall(SRC, filter="data")
    for f, old, new in DEFINED:
        p = os.path.join(SRC, f)
        s = open(p, encoding="latin1", newline="").read()
        if new not in s:
            assert s.count(old) == 1, f
            open(p, "w", encoding="latin1", newline="").write(s.replace(old, new))
            o = os.path.join(OBJ, f[4:].replace("/", "_"), os.path.splitext(os.path.basename(f))[0] + ".obj")
            if os.path.exists(o):
                os.remove(o)
    order = [line.strip('"').replace("\\", "/").split("/obj/")[1]
             for line in open(os.path.join(REF, "lib", "objs.txt")).read().split("\n")]
    order = [o for o in order if "/" in o]  # the others are the decompilation's own test files
    sources = {os.path.relpath(os.path.join(r, f), os.path.join(SRC, "src")).replace("\\", "_").replace("/", "_"):
               os.path.join(r, f) for r, _, fs in os.walk(os.path.join(SRC, "src")) for f in fs}
    todo = [o for o in order if not os.path.exists(os.path.join(OBJ, o))]

    def job(o):
        s = sources[o.split("/")[0]]
        return compile_(s, os.path.join(OBJ, o.split("/")[0]), [os.path.join(SRC, "include"), os.path.dirname(s)])
    with cf.ThreadPoolExecutor(4) as ex:
        list(ex.map(job, todo))
    # the harness is compiled against the headers of the import: it uses only what both sides have
    har = os.path.join(REF, "harness", "src")
    tar = subprocess.run(["git", "-C", ROOT, "archive", HARNESS, "src/app", "include", "tools/ref"], capture_output=True, check=True)
    tarfile.open(fileobj=io.BytesIO(tar.stdout)).extractall(har, filter="data")
    harness = []
    for s in ("src/app/regress.c", "tools/ref/hook.c", "tools/ref/hook_snd.cpp", "tools/ref/mpeg.cpp"):
        o = compile_(os.path.join(har, s), os.path.join(REF, "harness"),
                     [os.path.join(SRC, "include"), os.path.join(har, "include")])
        harness.append(o)
    p = link("RaymanM_h", [os.path.join(OBJ, o) for o in order] + harness, "windows")
    print("%d objects compiled, link exit %d" % (len(todo), p.returncode))
    print((p.stdout + p.stderr).strip())
    sys.exit(p.returncode)


if __name__ == "__main__":
    main()
