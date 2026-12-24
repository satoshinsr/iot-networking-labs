#!/usr/bin/env bash
# Create a self-signed certificate that is valid for tls-ok.lab.local only.
set -euo pipefail
OUT="${1:-/opt/tls-lab/certs}"
mkdir -p "$OUT"
umask 077
openssl req -x509 -newkey rsa:2048 -nodes -days 365 \
  -keyout "$OUT/lab.key" -out "$OUT/lab.crt" \
  -subj "/O=Example Lab/CN=tls-ok.lab.local" \
  -addext "subjectAltName=DNS:tls-ok.lab.local"
chmod 644 "$OUT/lab.crt"
