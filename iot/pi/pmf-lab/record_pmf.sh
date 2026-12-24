#!/usr/bin/env bash
# Publish a Protected Management Frames lab state and log it with a note.
# States the display knows: IDLE, WPA2-OPEN, DROP, RECOVERED, PMF-ON
set -euo pipefail
LOG_FILE="${PMF_LAB_LOG:-/opt/pmf-lab/pmf.log}"
STATE="${1:-IDLE}"
NOTE="${2:-baseline}"
mosquitto_pub -h 127.0.0.1 -t "lab/pmf/state" -m "$STATE" -r
printf '%s state=%s note=%s\n' "$(date -Iseconds)" "$STATE" "$NOTE" >> "$LOG_FILE"
