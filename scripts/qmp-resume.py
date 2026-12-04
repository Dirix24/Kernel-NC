#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Wait for QEMU ACPI S3 and wake the suspended VM via QMP."""
import json
import os
import sys
import time


def send(stream, command):
    stream.write(json.dumps({"execute": command}) + "\n")
    stream.flush()


def main(path):
    # Opening both ends read-write lets QEMU and this helper start in either order.
    command_fd = os.open(path + ".in", os.O_RDWR)
    event_fd = os.open(path + ".out", os.O_RDWR)
    with os.fdopen(command_fd, "w") as commands, os.fdopen(event_fd) as events:
        for line in events:
            message = json.loads(line)
            print(line.rstrip(), flush=True)
            if "error" in message:
                raise RuntimeError(message["error"])
            if "QMP" in message:
                send(commands, "qmp_capabilities")
            elif message.get("event") == "SUSPEND":
                time.sleep(3)
                send(commands, "system_wakeup")
            elif message.get("event") == "WAKEUP":
                return


if __name__ == "__main__":
    main(sys.argv[1])
