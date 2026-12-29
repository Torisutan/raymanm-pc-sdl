"""Importing this gives the script the lowest CPU priority class; the processes it starts inherit it."""
import os

if os.name == "nt":
    import ctypes

    _k = ctypes.windll.kernel32
    _k.GetCurrentProcess.restype = ctypes.c_void_p
    if not _k.SetPriorityClass(ctypes.c_void_p(_k.GetCurrentProcess()), 0x40):  # IDLE_PRIORITY_CLASS
        raise ctypes.WinError()
else:
    os.nice(19)
