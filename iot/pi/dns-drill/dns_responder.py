"""Answer portal.lab.local with the lab address, on UDP port 5354.

Other names go to LAB_UPSTREAM_DNS, or are refused if it is not set.
Port 5354 avoids dnsmasq on 53 and Avahi on 5353.
"""
import os
import socket
import struct
import subprocess

LAB_AP_IP = os.environ.get("LAB_AP_IP", "10.0.10.1")
UPSTREAM = os.environ.get("LAB_UPSTREAM_DNS", "")
PORT = 5354


def publish_state(state):
    subprocess.run(
        ["mosquitto_pub", "-h", "127.0.0.1", "-t", "lab/dns-drill/state", "-m", state, "-r"],
        check=False,
    )


def parse_qname(data):
    """Return the lower-case query name and the offset where the question ends."""
    i, parts = 12, []
    while i < len(data) and data[i] != 0:
        length = data[i]
        parts.append(data[i + 1:i + 1 + length].decode("ascii", errors="ignore"))
        i += 1 + length
    return ".".join(parts).lower(), i + 5


def spoofed_answer(data, qend):
    header = data[:2] + b"\x81\x80" + struct.pack("!HHHH", 1, 1, 0, 0)
    answer = b"\xc0\x0c" + struct.pack("!HHIH", 1, 1, 30, 4) + socket.inet_aton(LAB_AP_IP)
    return header + data[12:qend] + answer


def refused(data, qend):
    return data[:2] + b"\x81\x85" + struct.pack("!HHHH", 1, 0, 0, 0) + data[12:qend]


def forward(data):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as up:
        up.settimeout(2)
        up.sendto(data, (UPSTREAM, 53))
        return up.recvfrom(512)[0]


def main():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind((LAB_AP_IP, PORT))
    while True:
        data, addr = sock.recvfrom(512)
        if len(data) < 12:
            continue
        qname, qend = parse_qname(data)
        if qname == "portal.lab.local":
            publish_state("SPOOF")
            sock.sendto(spoofed_answer(data, qend), addr)
            continue
        publish_state("LEGIT")
        if not UPSTREAM:
            sock.sendto(refused(data, qend), addr)
            continue
        try:
            sock.sendto(forward(data), addr)
        except OSError as exc:
            print(f"upstream lookup failed: {exc}", flush=True)


if __name__ == "__main__":
    main()
