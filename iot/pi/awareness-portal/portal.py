"""A labelled, simulated captive portal for a Wi-Fi awareness lesson.

It listens on loopback, has no password field and asks for a made-up alias only.
Each visit publishes <account>:<count>, and each acknowledgement <account>:ACK.
"""
from collections import defaultdict
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, HTTPServer
import os
import pwd
import re
import subprocess
from urllib.parse import parse_qs

PORT = 8094
COUNTS = defaultdict(int)

PAGE = """<!doctype html>
<html lang="en">
<head><meta charset="utf-8"><title>Lab Wi-Fi awareness portal</title></head>
<body style="font-family:sans-serif;padding:2rem;max-width:640px;">
<h1>Lab Wi-Fi awareness portal</h1>
<p><strong>Simulated captive portal for {learner}.</strong>
Never enter a real password on a network you do not trust.</p>
<form method="POST">
<label>Made-up alias: <input name="lab_alias" placeholder="learner-test" required></label>
<button type="submit">Acknowledge</button>
</form>
</body>
</html>"""


def detect_learner(client_port):
    """Find which lab account owns the SSH tunnel. Needs root to see other users' processes."""
    try:
        out = subprocess.check_output(["ss", "-tnp"], text=True, stderr=subprocess.DEVNULL)
        for line in out.splitlines():
            if f"127.0.0.1:{PORT}" in line and f"127.0.0.1:{client_port}" in line:
                match = re.search(r"pid=(\d+)", line)
                if match:
                    name = pwd.getpwuid(os.stat(f"/proc/{match.group(1)}").st_uid).pw_name
                    if re.fullmatch(r"lab[1-8]", name):
                        return name
    except (OSError, KeyError, subprocess.CalledProcessError):
        pass
    return "lab"


def publish(payload):
    subprocess.run(
        ["mosquitto_pub", "-h", "127.0.0.1", "-t", "lab/evil-twin/clients", "-m", payload, "-r"],
        check=False,
    )


def log(event, learner, detail):
    print(f"{datetime.now(timezone.utc).isoformat()} event={event} learner={learner} {detail}", flush=True)


class Handler(BaseHTTPRequestHandler):
    def reply(self, body, content_type):
        self.send_response(200)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        learner = detect_learner(self.client_address[1])
        COUNTS[learner] += 1
        publish(f"{learner}:{COUNTS[learner]}")
        log("GET", learner, f"count={COUNTS[learner]}")
        self.reply(PAGE.format(learner=learner).encode(), "text/html; charset=utf-8")

    def do_POST(self):
        learner = detect_learner(self.client_address[1])
        length = min(int(self.headers.get("Content-Length", "0")), 1024)
        form = parse_qs(self.rfile.read(length).decode("utf-8", errors="replace"))
        alias = re.sub(r"[^A-Za-z0-9_-]", "", form.get("lab_alias", ["demo"])[0])[:24] or "demo"
        publish(f"{learner}:ACK")
        log("POST", learner, f"alias={alias}")
        self.reply(f"Acknowledged for {learner} ({alias}).\n".encode(), "text/plain; charset=utf-8")

    def log_message(self, format, *args):
        return


if __name__ == "__main__":
    HTTPServer(("127.0.0.1", PORT), Handler).serve_forever()
