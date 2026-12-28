import ctypes
from pathlib import Path

def tracker_lib_init():
    ROOT = Path(__file__).resolve().parent.parent
    LIBRARY = ROOT / "build" / "libtracker.so"

    tracker_lib = ctypes.CDLL(str(LIBRARY))

    tracker_lib.tracker_init.argtypes = [
            ctypes.POINTER(ctypes.c_char_p),
            ctypes.POINTER(ctypes.c_char_p)
            ]
    tracker_lib.tracker_init.restype = ctypes.c_void_p

    tracker_lib.tracker_update.argtypes = [ctypes.c_void_p]
    tracker_lib.tracker_update.restype = ctypes.c_int

    tracker_lib.tracker_save.argtypes = [ctypes.c_void_p]
    tracker_lib.tracker_save.restype = ctypes.c_int

    tracker_lib.tracker_destroy.argtypes = [ctypes.c_void_p]
    tracker_lib.tracker_destroy.restype = None

    tracker_lib.tracker_add_game.argtypes = [
            ctypes.c_void_p, 
            ctypes.POINTER(ctypes.c_char_p), 
            ctypes.POINTER(ctypes.c_char_p)
            ]
    tracker_lib.tracker_add_game.restype = ctypes.c_int

    tracker_lib.tracker_get_game_time.argtypes = [
            ctypes.c_void_p,
            ctypes.c_char_p
            ]
    tracker_lib.tracker_get_game_time.restype = ctypes.c_int64

    tracker_lib.show_processes.argtypes = []
    tracker_lib.show_processes.restype = ctypes.c_int

    tracker_lib.find_in_processes.argtypes = [ctypes.c_char_p]
    tracker_lib.find_in_processes.restype = ctypes.c_int

    return tracker_lib
