#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Verifica el filtrado IP de systemd con tráfico UDP local."""
import socket
import subprocess


def send(port, *, deny):
    sender = """
import socket
import sys

with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sender:
    try:
        sender.sendto(b"kernel-nc", ("127.0.0.1", int(sys.argv[1])))
    except PermissionError:
        pass
"""
    command = ["systemd-run", "--quiet", "--wait", "--collect", "--pipe"]
    if deny:
        command.append("--property=IPAddressDeny=any")
    command.extend(["/usr/bin/python3", "-c", sender, str(port)])
    subprocess.run(command, check=True, timeout=30)


def main():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as receiver:
        receiver.bind(("127.0.0.1", 0))
        port = receiver.getsockname()[1]
        receiver.settimeout(5)
        send(port, deny=False)
        if receiver.recv(64) != b"kernel-nc":
            raise RuntimeError("Falló la prueba de control UDP")
        send(port, deny=True)
        try:
            receiver.recv(64)
        except TimeoutError:
            print("KERNEL_NC_SYSTEMD_IP_FIREWALL_OK")
            return
        raise RuntimeError("La regla IPAddressDeny=any permitió tráfico")


if __name__ == "__main__":
    main()
