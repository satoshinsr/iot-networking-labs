#!/usr/bin/env bash
# Watch the three Nginx access logs and publish AMBER, GREEN or RED over MQTT.
set -euo pipefail
LOG_DIR="${TLS_LAB_DIR:-/opt/tls-lab}"

pub() { mosquitto_pub -h 127.0.0.1 -t "lab/trust-meter/state" -m "$1" -r; }

pub "IDLE"
current=""
# tail prints a "==> file <==" header each time the active log changes.
tail -Fn0 "$LOG_DIR/amber.log" "$LOG_DIR/green.log" "$LOG_DIR/red.log" 2>/dev/null |
while IFS= read -r line; do
  case "$line" in
    "==>"*amber.log*) current="AMBER" ;;
    "==>"*green.log*) current="GREEN" ;;
    "==>"*red.log*)   current="RED" ;;
    ""|*favicon*) ;;
    *) if [[ -n "$current" ]]; then pub "$current"; fi ;;
  esac
done
