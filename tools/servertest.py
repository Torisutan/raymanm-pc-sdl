"""servertest.py RMSERVER [--fuzz SECONDS] : tests tools/server/rmserver.c (Linux, python3-cryptography): list, join, relay by TCP and UDP
over IPv6 and IPv4, the encryption against one of its own, what it has to refuse, its limits; then damaged messages and packets while a link
works. The exit code is 0 if all is right."""
import argparse
import atexit
import hashlib
import hmac
import os
import random
import socket
import subprocess
import struct
import sys
import tempfile
import time

from cryptography.exceptions import InvalidTag
from cryptography.hazmat.primitives.asymmetric.x25519 import X25519PrivateKey, X25519PublicKey
from cryptography.hazmat.primitives.ciphers.aead import ChaCha20Poly1305

PORT = 41599
MAGIC = b"RMON\2"
bad = 0


def check(what, ok):
    global bad
    bad += not ok
    print("%-62s %s" % (what, "ok" if ok else "FAILED"), flush=True)


class Noise:
    """Noise_NX_25519_ChaChaPoly_BLAKE2b, the side that asks"""

    def __init__(self, prologue, secret, payload=b""):
        self.h = b"Noise_NX_25519_ChaChaPoly_BLAKE2b".ljust(64, b"\0")
        self.ck = self.h
        self.mix(prologue)
        self.e = X25519PrivateKey.from_private_bytes(secret)
        self.ask = self.e.public_key().public_bytes_raw()
        self.mix(self.ask)
        self.mix(payload)
        self.ask += payload

    def mix(self, data):
        self.h = hashlib.blake2b(self.h + data).digest()

    def two(self, data):
        t = hmac.digest(self.ck, data, "blake2b")
        a = hmac.digest(t, b"\1", "blake2b")
        return a, hmac.digest(t, a + b"\2", "blake2b")

    def open(self, public, data):
        self.ck, k = self.two(self.e.exchange(X25519PublicKey.from_public_bytes(public)))
        r = ChaCha20Poly1305(k[:32]).decrypt(bytes(12), data, self.h)
        self.mix(data)
        return r

    def end(self, answer):
        """key of the server, payload, key to send, key to receive"""
        self.mix(answer[:32])
        static = self.open(answer[:32], answer[32:80])
        payload = self.open(static, answer[80:])
        a, b = self.two(b"")
        return static, payload, a[:32], b[:32]


def nonce(n):
    return bytes(4) + struct.pack("<Q", n)


def vector():
    """one of the published vectors (cacophony)"""
    n = Noise(b"John Galt", bytes.fromhex("893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a"), b"Ludwig von Mises")
    static, payload, a, b = n.end(bytes.fromhex(
        "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f144808843fdaf85de47075ed5e21615917ab0102033d6d1386f48638b4a85564f1241fc97"
        "24442a45c3a4593c2807c7535264cb7c9e9cb8f278497efc16ced9b2105e10b89323f13d60f847508a32c040a993a5"))
    return payload == b"Murray Rothbard" and ChaCha20Poly1305(a).encrypt(nonce(0), b"F. A. Hayek", None).hex() == \
        "bbedcc446e8aea8a083113d1b32a290ba453cbdb7f18b3cbdc9e84"


class Line:
    def __init__(self, host="::1", hello="HELLO M"):
        self.s = socket.create_connection((host, PORT), 5, (host, 0))     # 127.0.0.2 is another visitor than 127.0.0.1
        self.f = self.s.makefile("rb")
        n = Noise(MAGIC, os.urandom(32))
        self.s.sendall(MAGIC + n.ask)
        answer = self.f.read(5 + 96)
        if len(answer) != 101:
            raise ConnectionError("no answer")
        self.key, _, a, b = n.end(answer[5:])
        self.out, self.into, self.nout, self.nin = ChaCha20Poly1305(a), ChaCha20Poly1305(b), 0, 0
        if hello:
            self.hello = self.ask(hello)

    def seal(self, data):
        b = self.out.encrypt(nonce(self.nout), data, None)
        self.nout += 1
        return struct.pack(">H", len(b)) + b

    def sendraw(self, data):
        self.s.sendall(self.seal(data))

    def send(self, text):
        self.sendraw(text.encode("latin-1"))

    def readraw(self):
        h = self.f.read(2)
        if len(h) < 2:
            return b""
        r = self.into.decrypt(nonce(self.nin), self.f.read(struct.unpack(">H", h)[0]), None)
        self.nin += 1
        return r

    def read(self):
        return self.readraw().decode()

    def ask(self, text):
        self.send(text)
        return self.read()

    def list(self):
        self.send("LIST")
        r = []
        while (x := self.read()) not in ("END", "", "WAIT"):
            r.append(x.split())
        return r

    def ended(self):
        try:
            while self.readraw():
                pass
        except ConnectionError:
            pass
        except TimeoutError:
            return False
        return True

    def close(self):
        self.f.close()
        self.s.close()


class Link:
    def __init__(self, token, host="::1"):
        self.token = token
        self.t = Line(host, None)
        self.t.send("LINK " + token)
        self.u = socket.socket(socket.AF_INET6 if ":" in host else socket.AF_INET, socket.SOCK_DGRAM)
        self.u.settimeout(1)
        self.to = (host, PORT)

    def begin(self):
        x = self.t.read().split()
        if len(x) != 4 or x[0] != "OK":
            return False
        self.id, a, b = (bytes.fromhex(y) for y in x[1:])
        self.out, self.into, self.n = ChaCha20Poly1305(a), ChaCha20Poly1305(b), 0
        return True

    def packet(self, data, n=None):
        if n is None:
            n = self.n
            self.n += 1
        h = self.id + struct.pack("<Q", n)
        return h + self.out.encrypt(nonce(n), data, h)

    def udp(self, data, n=None):
        self.u.sendto(self.packet(data, n), self.to)

    def got(self):
        try:
            b, sender = self.u.recvfrom(4096)
        except TimeoutError:
            return None
        if sender[:2] != self.to:       # no router would let it in
            return None
        return self.into.decrypt(nonce(struct.unpack("<Q", b[8:16])[0]), b[16:], b[:16])


def pair(hosting, player, code, a="::1", b="::1"):
    t = player.ask("JOIN " + code).split()
    h = hosting.read().split()
    assert t[0] == "LINK" and h[0] == "PLAYER", (t, h)
    x, y = Link(t[1], a), Link(h[1], b)
    return x, y, x.begin() and y.begin()


def works(x, y):
    x.udp(b""), y.udp(b"")
    time.sleep(0.05)
    for p, q in ((x, y), (y, x)):
        p.udp(b"abc" * 300)
        if q.got() != b"abc" * 300:
            return False
        for d in (b"\0\n\xff" * 400, b"", b"1"):
            p.t.sendraw(d)
            if q.t.readraw() != d:
                return False
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("exe")
    ap.add_argument("--fuzz", type=float, default=15)
    ap.add_argument("--port", type=int, default=41599)
    a = ap.parse_args()
    global PORT
    PORT = a.port
    folder = tempfile.TemporaryDirectory()
    command = [os.path.abspath(a.exe), "--key", folder.name + "/key", "--port", str(PORT)]
    p = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    atexit.register(p.kill)
    key = p.stdout.readline().split()[-1]
    memory = lambda: int(open("/proc/%d/statm" % p.pid).read().split()[1]) * 4  # noqa: E731

    check("our encryption gives the published vector", vector())
    h = Line()
    check("hello", h.hello == "OK")
    check("the server shows that it has its key", h.key.hex() == key and os.stat(folder.name + "/key").st_mode & 0o777 == 0o600)
    code = h.ask("HOST My%20game 1 4 A=B|").split()[1]
    c = Line("127.0.0.1")
    check("the list has the game", c.list() == [["GAME", code, "My%20game", "1", "4", "A=B|"]])
    check("a second list at once has to wait", c.ask("LIST") == "WAIT")
    check("the other edition does not see it", Line(hello="HELLO A").list() == [] and Line(hello="HELLO A").ask("JOIN " + code) == "NONE")
    h.send("UPDATE 2 4 A=C|")
    time.sleep(1.1)
    check("changed game", c.list() == [["GAME", code, "My%20game", "2", "4", "A=C|"]])
    x, y, ok = pair(h, c, code)
    check("link over IPv6", ok and works(x, y))
    x4, y6, ok = pair(h, c, code, "127.0.0.1", "::1")
    check("link between IPv4 and IPv6", ok and works(x4, y6))
    check("the first link still works", works(x, y))
    x5, y5, ok = pair(h, c, code, "127.0.0.5", "127.0.0.6")
    check("answers come from the address asked", ok and works(x5, y5))
    x5.t.s.close()
    y5.t.s.close()
    x.u.close()
    x.u = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
    x.u.settimeout(1)
    check("goes on when the router changes the port", works(x, y))

    m = Line("127.0.0.4")
    check("joins without a connection are few", [m.ask("JOIN " + code).split()[0] for _ in range(6)] == ["LINK"] * 4 + ["NONE"] * 2)
    check("others can join", c.ask("JOIN " + code).startswith("LINK"))
    for _ in range(5):
        h.read()

    u = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
    u.settimeout(0.5)
    for n in (0, 1, 15, 16, 31, 32, 33, 500, 1400):
        u.sendto(os.urandom(n), ("::1", PORT))
    changed = bytearray(x.packet(b"changed"))
    changed[20] ^= 1
    u.sendto(changed, ("::1", PORT))
    try:
        answered = u.recv(4096)
    except TimeoutError:
        answered = None
    check("no answer to a packet that is not sealed right", answered is None)
    check("and the link keeps its address", works(x, y))
    y.u.settimeout(0.3)
    n = x.n
    x.n += 100
    got = []
    for k, d in ((n + 2, b"2"), (n + 1, b"1"), (n + 2, b"2"), (n + 1, b"1"), (n + 99, b"99"), (n + 3, b"3"), (n + 36, b"36"), (n + 35, b"35")):
        x.udp(d, k)
        got.append(y.got())
    check("packets twice or too old are dropped, late ones not", got == [b"2", b"1", None, None, b"99", None, b"36", None])
    y.u.settimeout(1)
    check("a token is good for one connection", Line(hello=None).ask("LINK " + x.token) == "ERROR link")
    check("a wrong token is refused", Line(hello=None).ask("LINK " + "0" * 32) == "ERROR link")
    s = socket.create_connection(("::1", PORT), 5)
    s.sendall(b"RMON\x63" + bytes(32))
    check("another version is told", s.recv(100) == MAGIC and s.recv(100) == b"")
    s = socket.create_connection(("::1", PORT), 5)
    s.sendall(b"GET / HTTP/1.1\r\nHost: something-long\r\n\r\n")
    try:
        answered = s.recv(100)
    except ConnectionError:
        answered = b""
    check("something else gets nothing", answered == b"")
    m = Line()
    b = bytearray(m.seal(b"LIST"))
    b[4] ^= 1
    m.s.sendall(b)
    check("a changed message ends the connection", m.ended())
    m = Line()
    b = m.seal(b"JOIN AAAAAA")
    m.s.sendall(b + b)
    check("so does one that comes twice", m.ended())
    for what, line in (("no hello", "LIST"), ("a long line", "HELLO " + "A" * 1390), ("a wrong letter", "HELLO M\x01"), ("nonsense", "HOST")):
        check("refused: " + what, Line(hello=None).ask(line) == "ERROR line")
    for line in ("HOST x 0 4 -", "HOST x 1 99 -", "HOST %s 1 4 -" % ("n" * 97), "HOST x 1 4 " + "s" * 1201):
        check("refused: " + line[:24], Line().ask(line) == "ERROR game")
    t = time.time()
    x.t.s.settimeout(0.2)
    sent = 0
    try:
        while time.time() < t + 3:
            x.t.sendraw(b"x" * 1400)
            sent += 1400
    except TimeoutError:
        pass
    check("a side that is not read is held up (%d kB taken)" % (sent // 1024), sent < 16 << 20 and memory() < 20000)
    x4.t.close()
    t = time.time()
    check("one side ends, the other is told at once", y6.t.ended() and time.time() < t + 0.1)
    h.s.shutdown(socket.SHUT_RDWR)
    time.sleep(1.1)
    check("the host ends, its game is gone", c.list() == [])
    many = []
    try:
        for i in range(40):
            many.append(Line("127.0.0.2", None))
            time.sleep(0.02)
        refused = 0
    except ConnectionError:
        refused = 1
    check("too many connections of one address", refused > 0)
    for m in many:
        m.close()
    time.sleep(0.5)

    # damaged lines and packets, while a link of others works
    r, h, c = random.Random(1), Line(), Line()
    code = h.ask("HOST g 1 4 -").split()[1]
    x, y, ok = pair(h, c, code)
    words = ["HELLO", "M", "A", "HOST", "LIST", "JOIN", "LINK", "UPDATE", code, "4", "-1", "99999999999", "%00", "", "a" * 900]
    end, lines, packets, before, update = time.time() + a.fuzz, 0, 0, memory(), time.time()
    while time.time() < end and p.poll() is None:
        try:
            if r.random() < 0.2:
                s = socket.create_connection(("127.0.0.3", PORT), 5)
                s.sendall((MAGIC if r.random() < 0.5 else b"") + os.urandom(r.randrange(200)))
                s.close()
            time.sleep(0.02)
            m = Line("127.0.0.3", "HELLO M" if r.random() < 0.8 else None)
            m.s.settimeout(0.02)
            for _ in range(r.randrange(1, 30)):
                b = bytearray(" ".join(r.choice(words) for _ in range(r.randrange(1, 9))).encode()[:1400])
                if b and r.random() < 0.1:
                    b[r.randrange(len(b))] = r.randrange(256)
                b = bytearray(m.seal(bytes(b)))
                if r.random() < 0.03:
                    b[r.randrange(len(b))] = r.randrange(256)
                m.s.sendall(b)
                lines += 1
            if r.random() < 0.5:
                m.read()
            m.close()
        except (OSError, InvalidTag):
            pass
        for _ in range(10):
            d = bytearray(x.packet(os.urandom(r.randrange(40)), r.randrange(1 << 64)))
            d[r.randrange(len(d))] ^= 1 << r.randrange(8)
            if r.random() < 0.3:
                del d[r.randrange(len(d)):]
            u.sendto(bytes(d), ("::1", PORT))
            packets += 1
        if time.time() > update:
            update += 5
            h.send("UPDATE 1 4 -")
            x.udp(b"")        # as the game does: a link without a right packet ends after two minutes
    check("%d lines, %d packets: still running" % (lines, packets), p.poll() is None)
    x.u.settimeout(0.05), y.u.settimeout(0.05)
    while x.got() or y.got():
        pass
    x.u.settimeout(1), y.u.settimeout(1)
    check("the link of the others works", p.poll() is None and works(x, y))
    if b"AddressSanitizer" not in open(a.exe, "rb").read():     # that keeps what was freed
        check("memory %d kB before, %d after" % (before, memory()), memory() < before + 500)
    p.terminate()
    out, err = p.communicate(timeout=10)
    check("ends by the signal, no report of a sanitizer", p.returncode == 0 and not err)
    p = subprocess.Popen(command, stdout=subprocess.PIPE, text=True)
    check("the key is the same after a new start", p.stdout.readline().split()[-1] == key)
    p.terminate()
    p.wait(10)
    print(out.strip(), err[:3000], "%d errors" % bad, sep="\n")
    sys.exit(bad > 0)


if __name__ == "__main__":
    main()
