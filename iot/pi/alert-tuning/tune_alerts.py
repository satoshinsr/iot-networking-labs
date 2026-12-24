"""Compare an event rate with a threshold and publish OK, WARN or ALERT."""
import argparse
from datetime import datetime, timezone
import os
import subprocess
import sys

LOG_FILE = os.environ.get("ALERT_LAB_LOG", "/opt/alert-lab/events.log")


def classify(rate, threshold):
    if rate >= threshold * 1.5:
        return "ALERT"
    if rate >= threshold:
        return "WARN"
    return "OK"


def publish(payload):
    subprocess.run(
        ["mosquitto_pub", "-h", "127.0.0.1", "-t", "lab/alert-tune/state", "-m", payload, "-r"],
        check=True,
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rate", type=int, help="events per minute")
    parser.add_argument("threshold", type=int, help="alert threshold per minute")
    parser.add_argument("--user", default="tutor", help="account name to show, such as lab1")
    parser.add_argument("--reset", action="store_true", help="publish IDLE for --user")
    args = parser.parse_args()

    if args.reset:
        state = "IDLE"
    elif args.threshold <= 0:
        print("Threshold must be greater than 0", file=sys.stderr)
        sys.exit(1)
    else:
        state = classify(args.rate, args.threshold)

    publish(f"{args.user}:{state}")
    ts = datetime.now(timezone.utc).isoformat()
    line = f"{ts} user={args.user} rate={args.rate} threshold={args.threshold} state={state}"
    with open(LOG_FILE, "a", encoding="utf-8") as fh:
        fh.write(line + "\n")
    print(line)


if __name__ == "__main__":
    main()
