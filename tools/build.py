"""build.py [msvc|clang|gcc|msvc64|clang64|gcc64 ..] [-k] [src/DIR ..] : configure and build build/NAME with Ninja, at the lowest CPU priority

src/DIR compiles only the files of that folder.
msvc and clang on Windows, clang and gcc on Linux, where VCPKG_ROOT is the folder of vcpkg; 64: for 64-bit x86. Without a name: both of
the system, 32-bit. On macOS there is clang64 alone, for the processor of the computer.
-k goes on after errors and ends with a count of them; the full output is in build/NAME/log.txt."""
import collections
import glob
import os
import platform
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CLANG = "C:/Program Files/LLVM/bin/"
VSWHERE = "C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe"
JOBS = str(os.cpu_count())
WINDOWS = os.name == "nt"
MACOS = sys.platform == "darwin"
COMPILERS = ["msvc", "clang"] if WINDOWS else ["clang64"] if MACOS else ["clang", "gcc"]


def environment(wide):
    if not WINDOWS:
        env = dict(os.environ)
        if wide:
            return env
        for k in ("CFLAGS", "CXXFLAGS"):
            env[k] = "-m32 " + env.get(k, "")
        return env
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-property", "installationPath"], capture_output=True,
                        text=True, check=True).stdout.strip()
    out = subprocess.run('"%s\\VC\\Auxiliary\\Build\\vcvars%s.bat" >nul && set' % (vs, "64" if wide else "32"), shell=True, capture_output=True,
                         text=True, errors="replace", check=True).stdout
    env = dict(line.split("=", 1) for line in out.splitlines() if "=" in line)
    path = next(k for k in env if k.upper() == "PATH")
    env[path] = vs + "\\Common7\\IDE\\CommonExtensions\\Microsoft\\CMake\\Ninja;" + env[path]
    os.environ["PATH"] = env[path]
    return env


def build(name, env, keep, targets):
    wide = name.endswith("64")
    compiler = name.removesuffix("64")
    d = os.path.join(ROOT, "build", name)
    if not os.path.exists(os.path.join(d, "build.ninja")):
        if WINDOWS:
            cc = ["cl", "cl"] if compiler == "msvc" else [CLANG + "clang-cl.exe"] * 2
            vcpkg, triplet = env["VSINSTALLDIR"] + "VC/vcpkg", "x64-windows-static-md" if wide else "x86-windows-static-md"
        else:
            cc = ["gcc", "g++"] if compiler == "gcc" else ["clang", "clang++"]
            vcpkg, triplet = env["VCPKG_ROOT"], "x64-linux" if wide else "x86-linux"
            if MACOS:
                triplet = "arm64-osx" if platform.machine() == "arm64" else "x64-osx"
        args = ["cmake", "-S", ROOT, "-B", d, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_C_COMPILER=" + cc[0],
                "-DCMAKE_CXX_COMPILER=" + cc[1], "-DCMAKE_TOOLCHAIN_FILE=" + vcpkg + "/scripts/buildsystems/vcpkg.cmake",
                "-DVCPKG_TARGET_TRIPLET=" + triplet, "-DVCPKG_INSTALLED_DIR=" + ROOT.replace("\\", "/") + ("/build/vcpkg64" if wide else "/build/vcpkg")]
        if WINDOWS and compiler == "clang":
            args += ["-DCMAKE_%s_COMPILER_TARGET=%s-pc-windows-msvc" % (x, "x86_64" if wide else "i686") for x in ("C", "CXX")]
            args += ["-DCMAKE_LINKER=" + CLANG + "lld-link.exe"]
        if subprocess.run(args, env=env).returncode:
            return 1
    targets = ["CMakeFiles/RaymanM.dir/%s.%s" % (f.replace("\\", "/"), "obj" if WINDOWS else "o") for t in targets
               for f in glob.glob(t + "/**/*.c*", root_dir=ROOT, recursive=True)]
    p = subprocess.run(["ninja", "-C", d, "-j", JOBS] + (["-k", "0"] if keep else []) + targets, env=env,
                       capture_output=True, text=True, errors="replace")
    open(os.path.join(d, "log.txt"), "w", encoding="utf8").write(p.stdout + p.stderr)
    errors = sorted(set(re.findall(r"(?m)^.*?(?:fatal |: )error .*$|^.*?: (?:fatal )?error: .*$|^.*undefined reference.*$", p.stdout)))
    print("%s: exit %d, %d errors" % (name, p.returncode, len(errors)))
    if keep:
        print("  %d files failed" % p.stdout.count("FAILED: "))
        kinds = collections.Counter(re.sub(r"'[^']*'", "'x'", re.sub(r"^.*?error:? ", "", e))[:110] for e in errors)
        for k, n in kinds.most_common(30):
            print("  %5d %s" % (n, k))
    else:
        print("\n".join(errors[:20]))
    return p.returncode


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if a != "-k"]
    names = [a for a in args if a in COMPILERS or a.removesuffix("64") in COMPILERS] or COMPILERS
    environments = {wide: environment(wide) for wide in {n.endswith("64") for n in names}}
    results = [build(n, environments[n.endswith("64")], "-k" in sys.argv, [a for a in args if a not in names]) for n in names]
    sys.exit(any(results))
