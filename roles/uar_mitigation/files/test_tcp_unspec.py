#!/usr/bin/env python3

import socket
import ctypes
import os

libc = ctypes.CDLL(None, use_errno=True)

libc.connect.argtypes = [
    ctypes.c_int,
    ctypes.c_void_p,
    ctypes.c_uint
]

libc.connect.restype = ctypes.c_int


class Sockaddr(ctypes.Structure):
    _fields_ = [
        ("sa_family", ctypes.c_ushort),
        ("sa_data", ctypes.c_char * 14)
    ]


def test(family, socktype, protocol, name):
    try:
        with socket.socket(family, socktype, protocol) as s:
            addr = Sockaddr()
            addr.sa_family = socket.AF_UNSPEC

            rc = libc.connect(
                s.fileno(),
                ctypes.byref(addr),
                ctypes.sizeof(addr)
            )

            if rc == 0:
                print(f"{name}: succeeded")
            else:
                err = ctypes.get_errno()
                print(f"{name}: {os.strerror(err)} (errno={err})")

    except OSError as e:
        print(f"{name}: {e.strerror} (errno={e.errno})")


print(f"UID: {os.getuid()}")

for family, name in [
    (socket.AF_INET, "IPv4"),
    (socket.AF_INET6, "IPv6")
]:
    test(family, socket.SOCK_STREAM,
         socket.IPPROTO_TCP, f"{name} TCP")

    test(family, socket.SOCK_DGRAM,
         socket.IPPROTO_UDP, f"{name} UDP")

