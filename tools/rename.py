"""rename.py [keep|same] : give everything its name of docs/NAMES.md, and prove that the compiled code stays the same

Every row of a table in docs/NAMES.md whose old name is still used is carried out in the files git knows. The object files of
build/clang before and after are compared section by section: contents, and what each reference points at. A function whose
address would be lost with its old name gets it in a comment. When a comparison fails the files stay changed.
keep only sets the object files aside in build/names, same only compares with them: for changes made by hand."""
import concurrent.futures
import glob
import os
import re
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KEEP = ("docs/NAMES.md", "docs/DECOMP_ERRORS.md")  # they speak of the old names
# the hash table of the sections, and clang's table of addressed symbols, which is made of indices
SKIP = (b".chks64", b".llvm_addrsig")


def names():
    new = {}
    for line in open(os.path.join(ROOT, "docs/NAMES.md"), encoding="utf-8"):
        m = re.match(r"\| `(\w+)` \| `(\w+)` \|", line)
        if m:
            if m[1] in new:
                sys.exit("%s stands twice in docs/NAMES.md" % m[1])
            new[m[1]] = m[2]
    return new


def sections(path, change):
    """[(name, contents, [(offset, type, symbol)])] of a COFF object file, with the names changed"""
    d = open(path, "rb").read()
    _, count, _, symbols, nsymbols, optional, _ = struct.unpack_from("<HHIIIHH", d)
    text = symbols + 18 * nsymbols
    first = 20
    if d[:4] == b"\0\0\xff\xff":  # more sections than 16 bits can count
        count, = struct.unpack_from("<I", d, 44)
        symbols, nsymbols = struct.unpack_from("<II", d, 48)
        first, optional, text = 56, 0, symbols + 20 * nsymbols
    size = 20 if first == 56 else 18

    def string(at):
        return d[text + at:d.index(b"\0", text + at)]

    symbol, i = {}, 0
    while i < nsymbols:
        s = d[symbols + size * i:symbols + size * (i + 1)]
        name = s[:8].rstrip(b"\0") if s[:4] != b"\0\0\0\0" else string(struct.unpack_from("<I", s, 4)[0])
        value, number = struct.unpack_from("<Ii" if size == 20 else "<Ih", s, 8)
        symbol[i] = (change(name), value, number)
        i += 1 + s[-1]
    out = []
    for i in range(count):
        name, _, _, length, at, relocs, _, nrelocs, _, flags = struct.unpack_from("<8sIIIIIIHHI", d, first + optional + 40 * i)
        name = name.rstrip(b"\0")
        name = string(int(name[1:])) if name[:1] == b"/" else name
        if name in SKIP:
            continue
        if flags & 0x01000000:  # more references than 16 bits can count
            nrelocs, = struct.unpack_from("<I", d, relocs)
        refs = []
        for r in range(1 if flags & 0x01000000 else 0, nrelocs):
            offset, index, kind = struct.unpack_from("<IIH", d, relocs + 10 * r)
            refs.append((offset, kind, symbol[index]))
        data = change(d[at:at + length]) if at else length
        if at and b".?A" in data[:12]:  # a class name of the type information, filled up to a multiple of 4
            data = data.rstrip(b"\0")
        out.append((name, flags, data, refs))
    out.append(("symbols", sorted(symbol.values())))
    return out


def objects(top, new):
    pattern = re.compile(rb"(%s)(?![A-Za-z0-9_])" % b"|".join(sorted(map(str.encode, new), key=len, reverse=True)))
    table = {k.encode(): v.encode() for k, v in new.items()}

    def change(b):
        return pattern.sub(lambda m: table[m[1]], b)
    files = glob.glob(top + "/*.dir/**/*.obj", recursive=True)
    with concurrent.futures.ThreadPoolExecutor() as ex:
        return dict(zip([os.path.relpath(f, top) for f in files], ex.map(lambda f: sections(f, change), files)))


def build():
    if subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools/build.py"), "clang"]).returncode:
        sys.exit("build failed")


def replace(new):
    files = subprocess.run(["git", "ls-files", "src", "include", "tests", "tools", "docs"], cwd=ROOT, capture_output=True, text=True,
                           check=True).stdout.split("\n")
    text = {}
    for f in files:
        if f.endswith((".c", ".cpp", ".h", ".hpp", ".py", ".md", ".txt")) and f not in KEEP:
            text[f] = open(os.path.join(ROOT, f), encoding="latin-1", newline="").read()
    used = set(re.findall(r"\w+", "\n".join(text.values())))
    new = {k: v for k, v in new.items() if k in used}
    if not new:
        sys.exit("nothing to rename")
    word = re.compile(r"\b(%s)\b" % "|".join(new))
    for f, t in text.items():
        if f.startswith("src/"):
            t = address(t, new)
        changed = word.sub(lambda m: new[m[1]], t)
        if changed != text[f]:
            open(os.path.join(ROOT, f), "w", encoding="latin-1", newline="").write(changed)
    return new


def address(text, new):
    lines = text.split("\n")
    out = []
    for i, line in enumerate(lines):
        m = re.match(r"[A-Za-z_][^=;]*\b(?:FUN|DAT)_([0-9A-Fa-f]{8})\([^;]*$", line)
        if m and re.search(r"FUN_%s|DAT_%s" % (m[1], m[1]), line)[0] in new:
            if "0X" + m[1].upper() not in "\n".join(lines[max(0, i - 6):i + 1]).upper():
                out.append("/* 0x%s */%s" % (m[1].upper(), "\r" if line.endswith("\r") else ""))
        out.append(line)
    return "\n".join(out)


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ""
    top, kept = (os.path.join(ROOT, "build", d) for d in ("clang/CMakeFiles", "names"))
    new = names()
    build()
    if what != "same":
        shutil.rmtree(kept, ignore_errors=True)
        shutil.copytree(top, kept, ignore=lambda d, files: [f for f in files if "." in f and not f.endswith((".obj", ".dir"))])
    if what == "keep":
        return 0
    if not what:
        print("%d names" % len(replace(new)))
        build()
    before, after = objects(kept, new), objects(top, new)
    bad = sorted(f for f in before.keys() | after.keys() if before.get(f) != after.get(f))
    for f in bad:
        print("DIFFERS", f)
    print("%d object files, %d differ" % (len(after), len(bad)))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
