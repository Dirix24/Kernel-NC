#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Terminate QEMU if an active soak workload stops reporting progress."""
import os
import re
import selectors
import signal
import subprocess
import sys
import time

WORKLOADS = ("cpu", "memory", "disk", "network")
HEARTBEAT = re.compile(rb"^KERNEL_NC_SOAK_(PROGRESS|WORKER) workload=(\w+) ")
START_DEADLINE = 180
DEADLINE = 180
KERNEL_FAULT = re.compile(
    rb"Kernel panic|BUG:|WARNING: CPU:|Oops:|Out of memory:|"
    rb"Memory cgroup out of memory|soft lockup|hard LOCKUP|blocked for more than|"
    rb"rcu.*(?:detected stalls|kthread starved)|EXT4-fs error|Buffer I/O error|"
    rb"I/O error, dev|NETDEV WATCHDOG",
    re.IGNORECASE,
)


def watch(command):
    deadlines = {}
    start_deadline = time.monotonic() + START_DEADLINE
    booting = True
    pending = b""
    with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          start_new_session=True) as process, selectors.DefaultSelector() as selector:
        selector.register(process.stdout, selectors.EVENT_READ)
        try:
            while True:
                ready = selector.select(1)
                now = time.monotonic()
                if ready:
                    data = os.read(process.stdout.fileno(), 65536)
                    if not data:
                        return process.wait()
                    sys.stdout.buffer.write(data)
                    sys.stdout.buffer.flush()
                    *lines, pending = (pending + data).split(b"\n")
                    for line in lines:
                        if KERNEL_FAULT.search(line):
                            print("KERNEL_NC_SOAK_KERNEL_FAULT", file=sys.stderr, flush=True)
                            return 1
                        if line.startswith(b"KERNEL_NC_SOAK_BEGIN "):
                            booting = False
                            deadlines = dict.fromkeys(WORKLOADS, now + DEADLINE)
                        else:
                            match = HEARTBEAT.match(line)
                            if match and (workload := match[2].decode()) in deadlines:
                                if match[1] == b"WORKER":
                                    deadlines.pop(workload)
                                else:
                                    deadlines[workload] = now + DEADLINE
                if booting and now > start_deadline:
                    print("KERNEL_NC_SOAK_BOOT_TIMEOUT", file=sys.stderr, flush=True)
                    return 124
                stalled = [name for name, deadline in deadlines.items() if now > deadline]
                if stalled:
                    print("KERNEL_NC_SOAK_WATCHDOG workloads=" + ",".join(stalled),
                          file=sys.stderr, flush=True)
                    return 124
        finally:
            if process.poll() is None:
                os.killpg(process.pid, signal.SIGTERM)
                try:
                    process.wait(timeout=15)
                except subprocess.TimeoutExpired:
                    os.killpg(process.pid, signal.SIGKILL)
                    process.wait()


if __name__ == "__main__":
    sys.exit(watch(sys.argv[1:]))
