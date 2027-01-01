"""package.py VERSION EXE32 EXE64 FOLDER : the packages of a release, in build/release

For Windows with 32 and 64 bits, for the others with what tools/release/unix.sh has put into FOLDER; RecompLauncher chooses by the words in their names.
In each: the program, on Windows the runtime of Visual C++ it needs, recomplauncher.json, how to install it and the licences. Beside them the source
of FFmpeg, which has to be offered in the same place, and the checksums. Nothing is published. The programs must be built from the
commit that is checked out, without changes."""
import glob
import hashlib
import io
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tarfile
import time
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "release")
VSWHERE = "C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe"
RUNTIME = ("msvcp140.dll", "vcruntime140.dll", "vcruntime140_1.dll")
UNIX = {"x64": ("Linux-x64", 0x3E), "x86": ("Linux-x86", 3), "arm64": ("Linux-arm64", 0xB7), "armhf": ("Linux-armhf", 0x28), "macos": ("macOS-x64", None)}
LIBRARIES = ("ffmpeg", "libjpeg-turbo", "libpng", "sdl3", "zlib")


def git(*args):
    return subprocess.run(["git", "-C", ROOT, *args], capture_output=True, text=True, check=True).stdout.strip()


def machine(data):
    return struct.unpack_from("<H", data, struct.unpack_from("<I", data, 60)[0] + 4)[0]


def common(text, values):
    """what every package has beside the program and the licences of the libraries"""
    files = {"README-port.txt": re.sub(r"@([A-Z]+)@", lambda m: values[m[1]], text).encode("ascii")}
    files["recomplauncher.json"] = open(os.path.join(ROOT, "recomplauncher.json"), "rb").read()
    for name in ("LICENSE.md", "THIRD-PARTY-NOTICES.md"):
        files["licenses/" + name] = open(os.path.join(ROOT, name), "rb").read()
    return files


def unix(version, folder, values):
    """a program has to keep its right to be started"""
    text = open(os.path.join(ROOT, "tools", "release", "README-unix.txt"), encoding="ascii").read()
    for target, (name, number) in UNIX.items():
        program = open(os.path.join(folder, target, "RaymanM"), "rb").read()
        if (program[:4] != b"\x7fELF" or struct.unpack_from("<H", program, 18)[0] != number) if number else program[:8] != b"\xcf\xfa\xed\xfe\x07\0\0\1":
            sys.exit(target + ": a program for something else")
        files = {"RaymanM": program, **common(text, dict(values, SYSTEM=name))}
        for library in LIBRARIES:
            files["licenses/%s.txt" % library] = open(os.path.join(folder, target, "licenses", library + ".txt"), "rb").read()
        out = os.path.join(OUT, "raymanm-pc-sdl-%s-%s" % (version, name))
        if target == "macos":
            with zipfile.ZipFile(out + ".zip", "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
                for name, data in files.items():
                    info = zipfile.ZipInfo(name, time.localtime()[:6])
                    info.create_system, info.compress_type = 3, zipfile.ZIP_DEFLATED
                    info.external_attr = (0o100755 if name == "RaymanM" else 0o100644) << 16
                    z.writestr(info, data)
        else:
            with tarfile.open(out + ".tar.gz", "w:gz") as t:
                for name, data in files.items():
                    info = tarfile.TarInfo("raymanm-pc-sdl/" + name)
                    info.size, info.mtime, info.mode = len(data), int(time.time()), 0o755 if name == "RaymanM" else 0o644
                    t.addfile(info, io.BytesIO(data))


def main(version, exe32, exe64, programs):
    if git("status", "--porcelain"):
        sys.exit("there are changes that are not committed")
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-property", "installationPath"], capture_output=True, text=True, check=True).stdout.strip()
    ffmpeg = json.load(open(os.path.join(ROOT, "ports", "ffmpeg", "vcpkg.json")))["version"]
    text = open(os.path.join(ROOT, "tools", "release", "README.txt"), encoding="ascii").read()
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT)
    for bits, exe, x, number in zip((32, 64), (exe32, exe64), ("x86", "x64"), (0x14C, 0x8664)):
        program = open(exe, "rb").read()
        if machine(program) != number:
            sys.exit(exe + " is not a program of %d bits" % bits)
        files = {"RaymanM.exe": program}
        folder = sorted(glob.glob(vs + "/VC/Redist/MSVC/*/" + x + "/Microsoft.VC*.CRT"))[-1]
        for name in RUNTIME:
            if name.encode() in program.lower():
                files[name] = open(os.path.join(folder, name), "rb").read()
        values = {"VERSION": version, "BITS": str(bits), "FFMPEG": ffmpeg, "COMMIT": git("rev-parse", "HEAD")}
        files.update(common(text.replace("\n", "\r\n"), values))
        for name in LIBRARIES:
            files["licenses/%s.txt" % name] = open(os.path.join(ROOT, "build", "vcpkg64" if bits == 64 else "vcpkg", x + "-windows-static-md", "share", name, "copyright"), "rb").read()
        with zipfile.ZipFile(os.path.join(OUT, "raymanm-pc-sdl-%s-Windows-%s.zip" % (version, x)), "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for name, data in files.items():
                z.writestr(name, data)
    unix(version, programs, values)
    source = glob.glob(vs + "/VC/vcpkg/downloads/ffmpeg-*-n%s.tar.gz" % ffmpeg) + glob.glob(os.path.expandvars("%LOCALAPPDATA%/vcpkg/downloads/ffmpeg-*-n") + ffmpeg + ".tar.gz")
    data = open(source[0], "rb").read()
    if hashlib.sha512(data).hexdigest() != re.search(r"SHA512 (\w+)", open(os.path.join(ROOT, "ports", "ffmpeg", "portfile.cmake")).read())[1]:
        sys.exit("the source of FFmpeg is another one")
    open(os.path.join(OUT, "ffmpeg-%s-source.tar.gz" % ffmpeg), "wb").write(data)
    sums = ["%s  %s" % (hashlib.sha256(open(os.path.join(OUT, f), "rb").read()).hexdigest(), f) for f in sorted(os.listdir(OUT))]
    open(os.path.join(OUT, "SHA256SUMS.txt"), "w", newline="\n").write("\n".join(sums) + "\n")
    print("\n".join(sums))


if __name__ == "__main__":
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    main(*sys.argv[1:])
