# Field guide

A walk through the labs for a tutor or technician who has to set them up, explain them, or fix them ten minutes before a lesson. Setup commands are in [`iot/README.md`](../iot/README.md). [How it works](HOW_IT_WORKS.md) has the full table of topics and messages.

## What it does

Security ideas such as certificate trust or a spoofed DNS answer are hard to see. In the IoT labs, a learner does something on the network and a small screen on the desk changes straight away. The learner can connect the action with the result, and the tutor can see it from across the room.

The networking labs do a different job. Over seven sheets, learners plan, build, address and secure a branch office in Cisco Packet Tracer, then fix faults that the tutor adds. They need no hardware and share no files with the IoT labs.

## How it is built

Each IoT lab has three parts: a script on the Raspberry Pi, a topic on an MQTT broker, and a sketch on an ESP8266 board. The Pi decides what happened and publishes a short word. The board shows it.

| Lab | Pi side, in `iot/pi/` | Sketch, in `iot/firmware/` |
| --- | --- | --- |
| 1. TLS trust | `tls-lab/auto_mqtt.sh` with Nginx | `trust-meter-oled/` |
| 2. DNS and DHCP | `dns-drill/drill_server.py`, `dns-drill/dns_responder.py` | `dns-drill-oled/` |
| 3. Alert tuning | `alert-tuning/tune_alerts.py`, run through `alert-tuning/tune-alerts` | `alert-tune-oled/` |
| 4. Awareness portal | `awareness-portal/portal.py` | `evil-twin-oled/` |
| 5. Probe counter | `probe-lab/log_probes.sh`, for learners' notes | `probe-sniffer-oled/` |
| 6. Management frames | `pmf-lab/record_pmf.sh` | `pmf-observer-oled/` |

The Python scripts use only the standard library, and publish by calling `mosquitto_pub`. The lab sheets are in `iot/labs/` and `networking/branch-office/`.

### Choices that shape the labs

**The board stays simple.** It matches a few known words and draws them. Anything else is ignored. The logic is on the Pi, so you can change most labs without flashing a board.

**Messages are retained.** The state messages in labs 1 to 4 and 6 use the `-r` flag, so a board that restarts shows the current state. It also means yesterday's state is still there tomorrow.

**The probe counter does not use Wi-Fi to report.** An ESP8266 has one radio. An earlier version listened for probes and used MQTT at the same time, and it kept losing its connection. The current sketch only listens, and learners write down the number.

**Lab 1 uses curl for the certificate check.** Learners reach the Pi through a tunnel to `localhost`. A browser then warns about the name on both TLS ports, so it can't show the difference between a good certificate and a bad one.

**DNS runs on port 5354.** dnsmasq often holds 53 and Avahi holds 5353.

**Wi-Fi details live in `secrets.h`.** They used to be written in the sketches. Git ignores the file, and each networked sketch has a `secrets.h.example` to copy.

**Web pages listen on loopback only.** Learners use SSH to reach them. The broker and the DNS script also use the Pi's lab address. Boards need to reach the broker, and learners query the DNS script by that address.

## What happens when you run it

### Following one message in lab 1

1. The tutor starts `auto_mqtt.sh`, which publishes `IDLE` and starts watching three Nginx logs.
2. A learner opens the plain HTTP page. The config in `iot/pi/tls-lab/nginx-tls-lab.conf` gives each port its own log, so the request is written to `amber.log`.
3. `tail` prints the name of a log when it changes. The script uses that name to choose `AMBER`, `GREEN` or `RED`.
4. `pub()` sends the word to `lab/trust-meter/state`.
5. On the board, `loop()` keeps the MQTT connection alive. `callback()` receives the word, checks it is one it knows, and calls `renderScreen()`.

A certificate that fails the check never appears on the screen. curl stops before it sends a request, so Nginx has nothing to log. That is why the tutor repeats the step with `-k`.

### The other labs

- **Lab 2.** `drill_server.py` returns one of two made-up sets of settings. `dns_responder.py` reads the name with `parse_qname()`, sends the lab address for `portal.lab.local`, and refuses or forwards everything else.
- **Lab 3.** `classify()` compares a rate with a threshold: `WARN` at the threshold, `ALERT` at 1.5 times. Each result is also added to a log.
- **Lab 4.** `do_GET()` counts visits and `do_POST()` publishes an acknowledgement. `detect_learner()` finds which account owns the tunnel, and needs root to do it.
- **Lab 5.** `snifferCb()` counts frames as they arrive. `loop()` redraws the screen every two seconds.
- **Lab 6.** The tutor publishes each state with `record_pmf.sh`. Nothing is attacked or measured.

### When it goes wrong

Start on the Pi with `mosquitto_sub -h 127.0.0.1 -t 'lab/#' -v` and trigger the lab. This tells you which half to look at.

**No message appears.** The problem is on the Pi.

- Mosquitto won't start if the address in `mosquitto/lab.conf` isn't on the Pi.
- In lab 1, the three log files must exist and Nginx must be running.
- `dns_responder.py` stops at once if `LAB_AP_IP` isn't an address on the Pi, because it can't open the port.
- In lab 3, learners need permission to write to `/opt/alert-lab/events.log`. Without it, the screen changes but the command ends with an error, because `publish()` runs before the log is written.

**The message appears but the screen doesn't change.** The problem is the board or the network.

- Stuck on `BOOT` in lab 1: it hasn't joined Wi-Fi.
- Stuck on `IDLE`: it may not have reached the broker. Check `MQTT_HOST` in `secrets.h` and the listener in `lab.conf`.
- Blank screen: the pins are wrong for your board. See the wiring table in `iot/README.md`.

**The screen shows an old state.** That is the retained message. In lab 1, `trust-meter-oled` understands `OFF` but not the `IDLE` that `auto_mqtt.sh` sends, so restarting the script does not clear it. Send `OFF` yourself:

```bash
mosquitto_pub -h 127.0.0.1 -t lab/trust-meter/state -m OFF -r
```

**Every learner shows as `lab` in lab 4.** The portal isn't running as root, or the accounts aren't named `lab1` to `lab8`.

## Running, testing and extending

Start with a syntax check, which works on any PC with Python 3:

```bash
python -m py_compile iot/pi/alert-tuning/tune_alerts.py iot/pi/awareness-portal/portal.py iot/pi/dns-drill/dns_responder.py iot/pi/dns-drill/drill_server.py
```

It prints nothing when the files are fine. It only proves that they parse.

For the sketches, copy `secrets.h.example` to `secrets.h` in each folder first. It sets `WIFI_SSID`, `WIFI_PASS` and `MQTT_HOST`, and the sketch won't compile without it. The placeholder values are enough for **Verify** in the Arduino IDE. Uploading needs the real ones, and from then on the built `.bin` contains your Wi-Fi password. `probe-sniffer-oled` needs no `secrets.h`.

You can test the rest of the Pi half without a board. Start Mosquitto, subscribe as above, then run a script and watch for its message:

```bash
ALERT_LAB_LOG=/tmp/alert.log python3 iot/pi/alert-tuning/tune_alerts.py 120 100 --user lab1
```

The subscriber should print `lab/alert-tune/state lab1:WARN`.

For the board, use the [hardware checklist](../README.md#quick-hardware-verification-checklist) in the README. There is no automated test suite.

**To change a state or message,** change both halves: the script that publishes it, and the list of words in that sketch's `callback()`. The board drops words it doesn't know, without an error.

**To add a lab,** copy `dns-drill-oled/` as a starting sketch, change the topic in `reconnect()` and the words in `callback()`, and publish to a new topic under `lab/`.

**To add learners,** extend the `lab[1-8]` pattern in `portal.py` and create the accounts.

Safety rules to keep when you change anything:

- Use an isolated network you own. The broker has no login and no encryption.
- Keep the portal labelled as simulated, on loopback, and without a password field.
- Don't store MAC addresses, and don't add anything that transmits deauthentication frames.
- Never share a compiled `.bin`. The Wi-Fi password can be read from it.

## Limits, and what has not been tested

- **No real hardware yet.** This version has not run on an ESP8266 or a Raspberry Pi, and nobody has uploaded it from the Arduino IDE. The sketches compile for NodeMCU 1.0 with the versions listed in the [build log](BUILD_LOG.md).
- The Pi scripts were tested in a Linux container against a real Mosquitto broker. Each expected message arrived.
- Forwarding DNS queries to another server is untested. So are learner names in lab 4, which need root and real SSH accounts.
- A screen shows one message at a time, so in a full class the last person to act wins.
- Any device on the lab network can publish a false state.
- The Packet Tracer sheets have not been worked through from start to finish in this format. There are no `.pkt` files or answer keys.
- On Windows, only the Python syntax check has been run. The Arduino IDE and Packet Tracer were not tried with this version.
