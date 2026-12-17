/*
 * Mitigation for Linux kernel "UAR" vulnerabilities, case 5.
 * Source: https://sharemd.nikhef.nl/s/CAhK_o2INB
 * See https://github.com/V4bel/UAR
 */
#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_tracing.h>
#include <bpf/bpf_core_read.h>

#define AF_UNSPEC    0
#define AF_INET      2
#define AF_INET6    10
#define IPPROTO_TCP  6
#define EPERM        1

SEC("lsm/socket_connect")
int BPF_PROG(block_tcp_unspec,
             struct socket *sock,
             struct sockaddr *address,
             int addrlen, int ret)
{
    struct sock *sk;
    __u16 family;
    __u16 protocol;

    /* Preserve previous LSM denials */
    if (ret)
        return -EPERM;

    /* Exempt root */
    if ((__u32)bpf_get_current_uid_gid() == 0)
        return 0;

    /* Check destination address */
    if (!address || addrlen < sizeof(__u16))
        return 0;

    if (BPF_CORE_READ(address, sa_family) != AF_UNSPEC)
        return 0;

    /* Obtain underlying socket */
    sk = BPF_CORE_READ(sock, sk);

    if (!sk)
        return 0;

    /* Restrict only IPv4 and IPv6 sockets */
    family = BPF_CORE_READ(sk, __sk_common.skc_family);

    if (family != AF_INET && family != AF_INET6)
        return 0;

    /* Restrict only TCP */
    protocol = BPF_CORE_READ_BITFIELD_PROBED(sk, sk_protocol);

    if (protocol == IPPROTO_TCP)
        return -EPERM;

    return 0;
}

char LICENSE[] SEC("license") = "GPL";
