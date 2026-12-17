#!/usr/bin/env python3

import socket

IPV6_ADDRFORM = getattr(socket, "IPV6_ADDRFORM", 1)
TCP_DEFER_ACCEPT = getattr(socket, "TCP_DEFER_ACCEPT", 9)


def test(family, level, option, value, description):
    try:
        with socket.socket(family, socket.SOCK_STREAM,
                           socket.IPPROTO_TCP) as s:
            s.setsockopt(level, option, value)
            print(f"{description}: succeeded")
    except OSError as e:
        print(f"{description}: {e.strerror} (errno={e.errno})")


for family, name in [(socket.AF_INET, "IPv4"),
                     (socket.AF_INET6, "IPv6")]:

    test(family, socket.IPPROTO_IPV6,
         IPV6_ADDRFORM, socket.AF_INET,
         f"{name} IPV6_ADDRFORM")

    test(family, socket.IPPROTO_TCP,
         TCP_DEFER_ACCEPT, 5,
         f"{name} TCP_DEFER_ACCEPT")
