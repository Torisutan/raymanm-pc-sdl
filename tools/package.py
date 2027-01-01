"""package.py VERSION EXE32 EXE64 : the packages of a release for Windows, in build/release

One zip for 32 and one for 64 bits (RecompLauncher chooses by the words in their names): the program, recomplauncher.json, the runtime of Visual C++ it needs, how to install it and the licences. Beside them the source
of FFmpeg, which has to be offered in the same place, and the checksums. Nothing is published. The programs must be built from the
commit that is checked out, without changes."""
import glob
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "release")
VSWHERE = "C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe"
RUNTIME = ("msvcp140.dll", "vcruntime140.dll", "vcruntime140_1.dll")
LIBRARIES = ("ffmpeg", "libjpeg-turbo", "libpng", "sdl3", "zlib")


def git(*args):
    return subprocess.run(["git", "-C", ROOT, *args], capture_output=True, text=True, check=True).stdout.strip()


def machine(data):
    return struct.unpack_from("<H", data, struct.unpack_from("<I", data, 60)[0] + 4)[0]


def main(version, *exes):
    if git("status", "--porcelain"):
        sys.exit("there are changes that are not committed")
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-property", "installationPath"], capture_output=True, text=True, check=True).stdout.strip()
    ffmpeg = json.load(open(os.path.join(ROOT, "ports", "ffmpeg", "vcpkg.json")))["version"]
    text = open(os.path.join(ROOT, "tools", "release", "README.txt"), encoding="ascii").read()
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT)
    for bits, exe, x, number in zip((32, 64), exes, ("x86", "x64"), (0x14C, 0x8664)):
        program = open(exe, "rb").read()
        if machine(program) != number:
            sys.exit(exe + " is not a program of %d bits" % bits)
        files = {"RaymanM.exe": program}
        folder = sorted(glob.glob(vs + "/VC/Redist/MSVC/*/" + x + "/Microsoft.VC*.CRT"))[-1]
        for name in RUNTIME:
            if name.encode() in program.lower():
                files[name] = open(os.path.join(folder, name), "rb").read()
        values = {"VERSION": version, "BITS": str(bits), "FFMPEG": ffmpeg, "COMMIT": git("rev-parse", "HEAD")}
        readme = re.sub(r"@([A-Z]+)@", lambda m: values[m[1]], text)
        files["README-port.txt"] = readme.replace("\n", "\r\n").encode("ascii")
        files["recomplauncher.json"] = open(os.path.join(ROOT, "recomplauncher.json"), "rb").read()
        for name in ("LICENSE.md", "THIRD-PARTY-NOTICES.md"):
            files["licenses/" + name] = open(os.path.join(ROOT, name), "rb").read()
        for name in LIBRARIES:
            files["licenses/%s.txt" % name] = open(os.path.join(ROOT, "build", "vcpkg64" if bits == 64 else "vcpkg", x + "-windows-static-md", "share", name, "copyright"), "rb").read()
        with zipfile.ZipFile(os.path.join(OUT, "raymanm-pc-sdl-%s-Windows-%s.zip" % (version, x)), "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for name, data in files.items():
                z.writestr(name, data)
    source = glob.glob(vs + "/VC/vcpkg/downloads/ffmpeg-*-n%s.tar.gz" % ffmpeg) + glob.glob(os.path.expandvars("%LOCALAPPDATA%/vcpkg/downloads/ffmpeg-*-n") + ffmpeg + ".tar.gz")
    data = open(source[0], "rb").read()
    if hashlib.sha512(data).hexdigest() != re.search(r"SHA512 (\w+)", open(os.path.join(ROOT, "ports", "ffmpeg", "portfile.cmake")).read())[1]:
        sys.exit("the source of FFmpeg is another one")
    open(os.path.join(OUT, "ffmpeg-%s-source.tar.gz" % ffmpeg), "wb").write(data)
    sums = ["%s  %s" % (hashlib.sha256(open(os.path.join(OUT, f), "rb").read()).hexdigest(), f) for f in sorted(os.listdir(OUT))]
    open(os.path.join(OUT, "SHA256SUMS.txt"), "w", newline="\n").write("\n".join(sums) + "\n")
    print("\n".join(sums))


if __name__ == "__main__":
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    main(*sys.argv[1:])
