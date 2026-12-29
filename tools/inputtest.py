"""inputtest.py [msvc|clang] : the tests of the input devices (tests/inputtest.c) in build/NAME. The exit code is 0 if all is right."""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lowprio  # noqa: E402,F401

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

ENV = dict(os.environ)
ENV.pop("RM_REGRESS_OUT", None)

if __name__ == "__main__":
    exe = os.path.join(ROOT, "build", (sys.argv[1:] or ["clang"])[0], "inputtest.exe")
    sys.exit(subprocess.run([exe], timeout=60, env=ENV).returncode)
