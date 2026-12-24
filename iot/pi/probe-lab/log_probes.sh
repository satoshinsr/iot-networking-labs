#!/usr/bin/env bash
# Append every message under lab/probes/ to a log, with a timestamp.
set -euo pipefail
LOG_FILE="${PROBE_LAB_LOG:-/opt/probe-lab/probes.log}"
mosquitto_sub -h 127.0.0.1 -t "lab/probes/#" -v | while IFS= read -r line; do
  printf '%s %s\n' "$(date -Iseconds)" "$line" | tee -a "$LOG_FILE"
done
