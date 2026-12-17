/*
 * Mitigation for Linux kernel "UAR" vulnerabilities, cases 1-4, 6-7
 * (also covers https://sharemd.nikhef.nl/s/eCMxAmL8ay, cases 1-3).
 * Source: https://sharemd.nikhef.nl/s/eHqm28Zo0s
 * See https://github.com/V4bel/UAR
 */
#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_tracing.h>

#define SOL_IPV6          41
#define IPV6_ADDRFORM      1

#define SOL_TCP            6
#define TCP_DEFER_ACCEPT   9

#define EPERM              1


SEC("lsm/socket_setsockopt")
int BPF_PROG(block_unwanted_opts,
             struct socket *sock,
             int level, int optname, int ret)
{
    if (ret)
        return -EPERM;

    if ((__u32)bpf_get_current_uid_gid() == 0)
        return 0;

    if (level == SOL_IPV6 &&
        optname == IPV6_ADDRFORM)
        return -EPERM;

    if (level == SOL_TCP &&
        optname == TCP_DEFER_ACCEPT)
        return -EPERM;

    if (ret)
        return -EPERM;
    else
        return 0;
}

char LICENSE[] SEC("license") = "GPL";
