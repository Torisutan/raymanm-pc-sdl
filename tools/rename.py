"""rename.py [keep|same] : give everything its name of docs/NAMES.md, and prove that the compiled code stays the same

Every row of a table in docs/NAMES.md whose old name is still used is carried out in the files git knows: `name` wherever the word
stands, `Class::name` (after the others, so with the new name of the class) by clangd, which knows whose name it is.
A function whose address would be lost with its old name gets it in a comment.
The object files of build/clang before and after are compared section by section: contents, and what each reference points at, one new
name for one old name. When a comparison fails the files stay changed.
keep only sets the object files aside in build/names, same only compares with them: for changes made by hand."""
import concurrent.futures
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import urllib.parse
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import build as compilers  # noqa: E402
KEEP = ("docs/NAMES.md", "docs/DECOMP_ERRORS.md")  # they speak of the old names
# the hash table of the sections, and clang's table of addressed symbols, which is made of indices
SKIP = (b".chks64", b".llvm_addrsig")


def names():
    new = {}
    for line in open(os.path.join(ROOT, "docs/NAMES.md"), encoding="utf-8"):
        m = re.match(r"\| `([\w:]+)` \| `(\w+)` \|", line)
        if m:
            if m[1] in new:
                sys.exit("%s stands twice in docs/NAMES.md" % m[1])
            new[m[1]] = m[2]
    return {k: v for k, v in new.items() if ":" not in k}, {k: v for k, v in new.items() if ":" in k}


# ---- the comparison

def sections(path, change):
    """(the symbols, [(name, contents, [(offset, type, symbol)])]) of a COFF object file, with the names changed"""
    d = open(path, "rb").read()
    _, count, _, symbols, nsymbols, optional, _ = struct.unpack_from("<HHIIIHH", d)
    first, size = 20, 18
    if d[:4] == b"\0\0\xff\xff":  # more sections than 16 bits can count
        count, = struct.unpack_from("<I", d, 44)
        symbols, nsymbols = struct.unpack_from("<II", d, 48)
        first, size, optional = 56, 20, 0
    text = symbols + size * nsymbols

    def string(at):
        return d[text + at:d.index(b"\0", text + at)]

    symbol, i = {}, 0
    while i < nsymbols:
        s = d[symbols + size * i:symbols + size * (i + 1)]
        name = s[:8].rstrip(b"\0") if s[:4] != b"\0\0\0\0" else string(struct.unpack_from("<I", s, 4)[0])
        symbol[i] = (change(name),) + struct.unpack_from("<Ii" if size == 20 else "<Ih", s, 8)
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
            refs.append((offset, kind, index))
        data = change(d[at:at + length]) if at else length
        if at and b".?A" in data[:12]:  # a class name of the type information, filled up to a multiple of 4
            data = data.rstrip(b"\0")
        out.append((name, flags, data, refs))
    return symbol, out


def objects(top, new):
    pattern = re.compile(rb"(%s)(?![A-Za-z0-9_])" % b"|".join(sorted(map(str.encode, new), key=len, reverse=True)))
    table = {k.encode(): v.encode() for k, v in new.items()}

    def change(b):
        return pattern.sub(lambda m: table[m[1]], b)
    files = glob.glob(top + "/*.dir/**/*.obj", recursive=True)
    with concurrent.futures.ThreadPoolExecutor() as ex:
        return dict(zip([os.path.relpath(f, top) for f in files], ex.map(lambda f: sections(f, change), files)))


def compare(before, after):
    bad, renamed = [], {}
    for f in sorted(before.keys() | after.keys()):
        (a, code), (b, other) = before.get(f, ({}, 0)), after.get(f, ({}, 0))
        pairs = {(a[i][0], b[i][0]) for i in a.keys() & b.keys()}
        same = code == other and a.keys() == b.keys() and all(a[i][1:] == b[i][1:] for i in a)
        same = same and len({x for x, _ in pairs}) == len({y for _, y in pairs}) == len(pairs)
        for x, y in pairs:
            same = same and renamed.setdefault(x, y) == y
        if not same:
            bad.append(f)
    return bad, {x: y for x, y in renamed.items() if x != y}


# ---- the changes

def build():
    if subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools/build.py"), "clang"]).returncode:
        sys.exit("build failed")


def read(f):
    return open(os.path.join(ROOT, f), encoding="latin-1", newline="").read()


def write(f, text):
    open(os.path.join(ROOT, f), "w", encoding="latin-1", newline="").write(text)


def replace(new):
    files = subprocess.run(["git", "ls-files", "src", "include", "tests", "tools", "docs"], cwd=ROOT, capture_output=True, text=True,
                           check=True).stdout.split("\n")
    text = {f: read(f) for f in files if f.endswith((".c", ".cpp", ".h", ".hpp", ".py", ".md", ".txt")) and f not in KEEP}
    used = set(re.findall(r"\w+", "\n".join(text.values())))
    new = {k: v for k, v in new.items() if k in used}
    if new:
        word = re.compile(r"\b(%s)\b" % "|".join(new))
        for f, t in text.items():
            changed = word.sub(lambda m: new[m[1]], address(t, new) if f.startswith("src/") else t)
            if changed != t:
                write(f, changed)
    return len(new)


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


class Clangd:
    """the language server, asked for the places of a name"""

    def __init__(self):
        top = os.path.join(ROOT, "build/clangd")
        os.makedirs(top, exist_ok=True)
        base = subprocess.run(["ninja", "-C", os.path.join(ROOT, "build/clang"), "-t", "compdb"], env=compilers.environment(),
                              capture_output=True, text=True, check=True).stdout
        base = {e["file"]: e for e in json.loads(base[base.index("["):]) if re.search(r"\.cp*$", e["file"])}  # each file once
        base = list(base.values())
        json.dump(base, open(os.path.join(top, "compile_commands.json"), "w"))
        self.p = subprocess.Popen([compilers.CLANG + "clangd.exe", "--compile-commands-dir=" + top, "--background-index",
                                   "--rename-file-limit=0", "--limit-results=0", "--enable-config=false", "--log=error",
                                   "--background-index-priority=low"],
                                  stdin=subprocess.PIPE, stdout=subprocess.PIPE, cwd=ROOT)
        self.number, self.opened, self.indexed = 0, set(), False
        self.ask("initialize", {"processId": None, "rootUri": self.uri(ROOT),
                                "capabilities": {"window": {"workDoneProgress": True}}})
        self.tell("initialized", {})
        self.open(base[0]["file"] if os.path.isabs(base[0]["file"]) else os.path.join(base[0]["directory"], base[0]["file"]))
        while not self.indexed:
            self.receive()

    @staticmethod
    def uri(path):
        return "file:///" + urllib.parse.quote(os.path.abspath(path).replace("\\", "/"))

    @staticmethod
    def path(uri):
        return os.path.normpath(urllib.request.url2pathname(urllib.parse.urlparse(uri).path))

    def send(self, message):
        body = json.dumps(dict(message, jsonrpc="2.0")).encode()
        self.p.stdin.write(b"Content-Length: %d\r\n\r\n" % len(body) + body)
        self.p.stdin.flush()

    def tell(self, method, params):
        self.send({"method": method, "params": params})

    def receive(self):
        length = 0
        while True:
            line = self.p.stdout.readline()
            if not line:
                sys.exit("clangd ended")
            if not line.strip():
                break
            if line.lower().startswith(b"content-length"):
                length = int(line.split(b":")[1])
        m = json.loads(self.p.stdout.read(length))
        if "method" in m and "id" in m:
            self.send({"id": m["id"], "result": None})
        if m.get("method") == "$/progress" and m["params"]["value"]["kind"] == "end":
            self.indexed = True
        return m

    def ask(self, method, params):
        self.number += 1
        self.send({"id": self.number, "method": method, "params": params})
        while True:
            m = self.receive()
            if m.get("id") == self.number and "method" not in m:
                return m

    def open(self, path):
        if path not in self.opened:
            self.opened.add(path)
            self.tell("textDocument/didOpen", {"textDocument": {
                "uri": self.uri(path), "languageId": "c" if path.endswith(".c") else "cpp", "version": 1,
                "text": open(path, encoding="latin-1", newline="").read()}})

    def places(self, name, new):
        """{(path, line, column)} of Class::name, None if there is no such name"""
        scope, last = name.rsplit("::", 1)
        for s in self.ask("workspace/symbol", {"query": name})["result"]:
            if s["name"] == last and s.get("containerName", "") == scope:
                path = self.path(s["location"]["uri"])
                self.open(path)
                at = s["location"]["range"]["start"]
                line = open(path, encoding="latin-1", newline="").read().split("\n")[at["line"]]
                column = re.compile(r"\b%s\b" % last).search(line, at["character"] if last in line[at["character"]:] else 0).start()
                r = self.ask("textDocument/rename", {"textDocument": {"uri": s["location"]["uri"]}, "newName": new,
                                                     "position": {"line": at["line"], "character": column}})
                if "error" in r:
                    sys.exit("%s: %s" % (name, r["error"]["message"]))
                return {(self.path(u), e["range"]["start"]["line"], e["range"]["start"]["character"])
                        for u, edits in r["result"]["changes"].items() for e in edits}
        return None


def replace_members(new):
    """all places are asked for before the first change, so that they fit the files clangd has read"""
    text = "".join(read(os.path.relpath(f, ROOT)) for d in ("include", "src") for f in glob.glob(ROOT + "/" + d + "/**/*.*p*", recursive=True))
    used = set(re.findall(r"\w+", text))
    new = {k: v for k, v in new.items() if k.rsplit("::", 1)[1] in used and k.rsplit("::", 2)[-2] in used}
    if not new:
        return 0
    clangd, edits, done = Clangd(), {}, 0
    for k, v in new.items():
        places = clangd.places(k, v)
        done += places is not None
        for p in places or ():
            if edits.setdefault(p, (k.rsplit("::", 1)[1], v))[1] != v:
                sys.exit("%s: two new names for %s" % (p, edits[p]))
    clangd.p.kill()
    files = {}
    for (path, line, column), (old, v) in sorted(edits.items(), reverse=True):
        lines = files.setdefault(path, open(path, encoding="latin-1", newline="").read().split("\n"))
        if not lines[line].startswith(old, column):
            sys.exit("%s:%d is not %s" % (path, line + 1, old))
        lines[line] = lines[line][:column] + v + lines[line][column + len(old):]
    for path, lines in files.items():
        write(os.path.relpath(path, ROOT), "\n".join(lines))
    return done


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ""
    top, kept = (os.path.join(ROOT, "build", d) for d in ("clang/CMakeFiles", "names"))
    words, members = names()
    build()
    if what != "same":
        shutil.rmtree(kept, ignore_errors=True)
        shutil.copytree(top, kept, ignore=lambda d, files: [f for f in files if "." in f and not f.endswith((".obj", ".dir"))])
    if what == "keep":
        return 0
    if not what:
        print("%d names, " % replace(words), end="")
        print("%d members" % replace_members(members), flush=True)
        build()
    before, after = objects(kept, words), objects(top, words)
    bad, renamed = compare(before, after)
    for f in bad:
        print("DIFFERS", f)
    print("%d object files, %d differ, %d more symbols renamed" % (len(after), len(bad), len(renamed)))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
