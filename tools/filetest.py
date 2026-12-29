"""filetest.py [msvc|clang|gcc|linux] : the tests of file names, settings and the user's folder (tests/filetest.c) in build/NAME;
linux, on Windows, builds them with the gcc and SDL3 of WSL, in a folder there, where case counts. The exit code is 0 if all is right."""
import os
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LINUX = """set -e
d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
gcc -w -D__cdecl= -Iinclude tests/filetest.c src/FIL/Specif/PC_Path.c src/FIL/Specif/PC_Directory.c -o "$d/filetest" $(pkg-config --cflags --libs sdl3)
mkdir "$d/Jürgen ñ"
"$d/filetest" "$d/Jürgen ñ"
"""

if __name__ == "__main__":
    which = (sys.argv[1:] or ["clang"])[0]
    if which == "linux":
        sys.exit(subprocess.run(["wsl", "bash", "-s"], input=LINUX.encode(), cwd=ROOT, timeout=100).returncode)
    d = tempfile.mkdtemp(prefix="Jürgen ñ ", dir=os.path.join(ROOT, "build"))
    try:
        code = subprocess.run([os.path.join(ROOT, "build", which, "filetest" + (".exe" if os.name == "nt" else "")), d], timeout=60).returncode
    finally:
        shutil.rmtree(d)
    sys.exit(code)
