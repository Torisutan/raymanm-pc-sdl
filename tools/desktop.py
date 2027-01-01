"""desktop.py SCRIPT ARGS: a script of the tests and all it starts on a Windows desktop that nobody sees"""
import ctypes as C
import ctypes.wintypes as W
import os
import subprocess
import sys


class StartupInfo(C.Structure):
    _fields_ = [("cb", W.DWORD), ("lpReserved", W.LPWSTR), ("lpDesktop", W.LPWSTR), ("lpTitle", W.LPWSTR), ("numbers", W.DWORD * 7), ("dwFlags", W.DWORD),
                ("words", W.WORD * 2), ("lpReserved2", C.c_void_p), ("handles", W.HANDLE * 3)]


class ProcessInformation(C.Structure):
    _fields_ = [("hProcess", W.HANDLE), ("hThread", W.HANDLE), ("dwProcessId", W.DWORD), ("dwThreadId", W.DWORD)]


def run(args):
    """the program's exit code"""
    u, k = C.WinDLL("user32", use_last_error=True), C.WinDLL("kernel32", use_last_error=True)
    u.CreateDesktopW.restype = k.GetStdHandle.restype = W.HANDLE
    u.CreateDesktopW.argtypes = [W.LPCWSTR, C.c_void_p, C.c_void_p, W.DWORD, W.DWORD, C.c_void_p]
    k.GetStdHandle.argtypes = [W.DWORD]
    k.SetHandleInformation.argtypes = [W.HANDLE, W.DWORD, W.DWORD]
    name = "rm_test_%d" % os.getpid()
    if not u.CreateDesktopW(name, None, None, 0, 0x10000000, None):  # GENERIC_ALL
        raise C.WinError(C.get_last_error())
    handles = [k.GetStdHandle(x & 0xFFFFFFFF) for x in (-10, -11, -12)]
    for h in handles:
        k.SetHandleInformation(h, 1, 1)  # HANDLE_FLAG_INHERIT
    info, process, code = StartupInfo(cb=C.sizeof(StartupInfo), lpDesktop=name, dwFlags=0x100, handles=(W.HANDLE * 3)(*handles)), ProcessInformation(), W.DWORD()
    line = C.create_unicode_buffer(subprocess.list2cmdline(args))
    if not k.CreateProcessW(None, line, None, None, True, 0, None, None, C.byref(info), C.byref(process)):
        raise C.WinError(C.get_last_error())
    k.WaitForSingleObject(process.hProcess, 0xFFFFFFFF)
    k.GetExitCodeProcess(process.hProcess, C.byref(code))
    return code.value


def enter():
    """for the start of a test: goes on there, and ends here with its exit code"""
    if "RM_DESKTOP" not in os.environ:
        os.environ["RM_DESKTOP"] = "1"
        sys.stdout.flush()
        sys.exit(run([sys.executable, "-I", *sys.argv]))


if __name__ == "__main__":
    os.environ["RM_DESKTOP"] = "1"
    sys.exit(run([sys.executable, "-I", *sys.argv[1:]]))
