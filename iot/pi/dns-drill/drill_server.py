"""Serve one legitimate and one spoofed set of made-up DHCP/DNS values as JSON.

Each request also publishes LEGIT or SPOOF to lab/dns-drill/state.
"""
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, HTTPServer
import json
import subprocess

RECORDS = {
    "legit": {
        "gateway": "10.0.10.1",
        "dns": "10.0.10.1",
        "portal_ip": "192.0.2.34",
        "status": "LEGIT",
    },
    "spoof": {
        "gateway": "10.0.10.99",
        "dns": "10.0.10.254",
        "portal_ip": "10.0.10.1",
        "status": "SPOOF",
    },
}


def publish_state(state):
    subprocess.run(
        ["mosquitto_pub", "-h", "127.0.0.1", "-t", "lab/dns-drill/state", "-m", state, "-r"],
        check=False,
    )


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        if "favicon" in self.path:
            self.send_response(204)
            self.end_headers()
            return
        key = "spoof" if "spoof" in self.path else "legit"
        publish_state(RECORDS[key]["status"])
        body = json.dumps(RECORDS[key]).encode()
        ts = datetime.now(timezone.utc).isoformat()
        print(f"{ts} client={self.client_address[0]} path={self.path} mode={key}", flush=True)
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, format, *args):
        return


if __name__ == "__main__":
    publish_state("IDLE")
    HTTPServer(("127.0.0.1", 8092), Handler).serve_forever()
