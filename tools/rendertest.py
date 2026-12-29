"""rendertest.py [msvc|clang] : the renderer against Direct3D 8 (tests/rendertest.c) in build/NAME. The pictures are kept in
build/rendertest, the renderer's on the left. The exit code is 0 if all is right."""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

ENV = dict(os.environ)
ENV.pop("RM_REGRESS_OUT", None)

if __name__ == "__main__":
    exe = os.path.join(ROOT, "build", (sys.argv[1:] or ["clang"])[0], "rendertest.exe")
    out = os.path.join(ROOT, "build", "rendertest")
    os.makedirs(out, exist_ok=True)
    sys.exit(subprocess.run([exe, out], timeout=60, env=ENV).returncode)
