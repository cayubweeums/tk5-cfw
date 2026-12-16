#!/usr/bin/env python3
import ctypes, os
from pathlib import Path
SHIM = Path('.').resolve()
os.environ['LD_LIBRARY_PATH'] = str(SHIM) + ':' + os.environ.get('LD_LIBRARY_PATH','')
# Preload versioned libc first
ctypes.CDLL(str(SHIM/'libc_shim.so'), mode=ctypes.RTLD_GLOBAL)
ctypes.CDLL(str(SHIM/'liblog.so'), mode=ctypes.RTLD_GLOBAL)
ctypes.CDLL(str(SHIM/'libandroid.so'), mode=ctypes.RTLD_GLOBAL)
so = SHIM/'libjl_ota_auth.so'
print('LOADING', so)
lib = ctypes.CDLL(str(so))
print('LOADED E1', hasattr(lib, 'function_E1test'))
lib.function_E1test.argtypes = [
    ctypes.POINTER(ctypes.c_ubyte),
    ctypes.POINTER(ctypes.c_ubyte),
    ctypes.POINTER(ctypes.c_ubyte),
    ctypes.POINTER(ctypes.c_ubyte),
]
lib.function_E1test.restype = None
MAGIC = bytes.fromhex('112233332211')
STATIC = bytes.fromhex('06775f87918dd423005df1d8cf0c142b')
inp = bytes(range(16))
magic = (ctypes.c_ubyte * 6)(*MAGIC)
din = (ctypes.c_ubyte * 16)(*inp)
seed = (ctypes.c_ubyte * 16)(*STATIC)
out = (ctypes.c_ubyte * 16)()
lib.function_E1test(magic, din, seed, out)
h = bytes(out).hex()
print('VECTOR', h)
print('MATCH', h == 'e5807e887bde07630b4d0e715b3e8991')
