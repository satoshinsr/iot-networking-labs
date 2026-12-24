# IoT and networking labs

Lab sheets and code I teach with: IoT security labs on a Raspberry Pi and an ESP8266, and a seven-part networking course in Cisco Packet Tracer.

[How it works](docs/HOW_IT_WORKS.md) · [Field guide](docs/FIELD_GUIDE.md) · [Build log](docs/BUILD_LOG.md) · [Licence](LICENSE)

In the IoT labs, a learner opens a page or runs a DNS query over SSH, and a small screen on the desk changes to show what just happened. The Pi and the board talk over MQTT.

The networking labs are separate. Over seven lessons in Cisco Packet Tracer, learners build a branch office network and then fix faults in it.

## Safety

- Run the IoT labs on an isolated network that you own. The MQTT broker accepts anonymous connections.
- `probe-sniffer-oled` puts the radio in promiscuous mode and counts management frames. It stores no MAC addresses. Check the rules where you are, and use it only where you have permission.
- Nothing here transmits deauthentication frames. Lab 6 only displays states that the tutor publishes.
- The awareness portal is labelled as simulated, listens on loopback and has no password field. Keep it that way.

## What is here

| Folder | Contents |
| --- | --- |
| `iot/firmware/` | Six ESP8266 sketches for a 128x64 SSD1306 screen |
| `iot/pi/` | Python and shell scripts, plus Nginx and Mosquitto config for the Pi |
| `iot/labs/` | Six lab sheets |
| `networking/branch-office/` | Seven Packet Tracer lab sheets, to be done in order |
| `docs/` | How it works, and what was tested |

## Quickstart: networking labs

Install Cisco Packet Tracer and open [`01-plan-the-branch-office.md`](networking/branch-office/01-plan-the-branch-office.md). You build your own `Branch.pkt` in lab 2 and keep using it. Labs 2 and 7 need a tutor to add faults to the file.

## Quickstart: IoT labs

You need a Raspberry Pi on an isolated network, an ESP8266 NodeMCU board with an SSD1306 screen, and the Arduino IDE.

1. Set up the Pi with [`iot/README.md`](iot/README.md).
2. In a sketch folder, copy `secrets.h.example` to `secrets.h` and fill in your lab Wi-Fi details and the Pi's address.
3. In the Arduino IDE, install the U8g2 and PubSubClient libraries, choose **NodeMCU 1.0 (ESP-12E Module)** and upload.
4. Start with [`01-tls-trust-meter.md`](iot/labs/01-tls-trust-meter.md).

`secrets.h` is git-ignored. Don't share compiled `.bin` files either, because the Wi-Fi password is readable inside them.

## Quick code check

This needs no Pi and no board. From the repository root:

```powershell
python -m py_compile iot/pi/alert-tuning/tune_alerts.py iot/pi/awareness-portal/portal.py iot/pi/dns-drill/dns_responder.py iot/pi/dns-drill/drill_server.py
```

No output means all four Pi scripts parse. It doesn't run them, so it says nothing about MQTT, ports or permissions. It leaves `__pycache__` folders behind, which Git ignores.

The sketches need the Arduino IDE. Five of the six include `secrets.h`, so **Verify** fails until you have copied `secrets.h.example` in that sketch's folder. `probe-sniffer-oled` never joins Wi-Fi and has no such file.

## Quick hardware verification checklist

**Status: not yet run on a real board.** These boxes stay empty until it has been.

The check uses `trust-meter-oled`. First set up the Pi and its broker with [`iot/README.md`](iot/README.md), and stop `auto_mqtt.sh` if it is running.

- [ ] **Flash.** Copy `secrets.h.example` to `secrets.h`, fill it in, and upload `iot/firmware/trust-meter-oled/`. The upload finishes without an error.
- [ ] **Wi-Fi.** The screen goes from `BOOT` to `IDLE`. If it stays on `BOOT`, the board has not joined the network, so check the name and password.
- [ ] **MQTT publish.** On the Pi, run `mosquitto_sub -h 127.0.0.1 -t 'lab/trust-meter/state' -v` in one window. In another, publish a test state:

  ```bash
  mosquitto_pub -h 127.0.0.1 -t lab/trust-meter/state -m GREEN
  ```

  The first window prints `lab/trust-meter/state GREEN`. The board only listens, so the Pi does the publishing.
- [ ] **OLED output.** The screen shows `GREEN` with `TLS + HSTS verified` underneath. Repeat with `AMBER` and `RED`, then send `OFF` to return to `IDLE`.

If the Pi prints the message but the screen doesn't change, check `MQTT_HOST` in `secrets.h` and the listener address in `lab.conf`. `IDLE` alone doesn't prove that the board reached the broker, because it appears as soon as Wi-Fi connects.

When it passes, tick the boxes and note the date and board in the [build log](docs/BUILD_LOG.md).

## Limitations

- The sketches compile for NodeMCU 1.0, but nobody has flashed them since the Wi-Fi settings moved to `secrets.h`. Run the [hardware checklist](#quick-hardware-verification-checklist) before a lesson.
- The Pi scripts were tested in a Linux container, not on a Raspberry Pi.
- MQTT has no encryption and no login here, so any device on the lab network can change the screens.
- A screen only shows the latest message. With a full class, the last learner to act wins.
- The spoofed DHCP and DNS values in lab 2 are made up. The lab does not run a rogue DHCP server.
- There are no Packet Tracer files or answer keys.

## Licence

MIT. See [LICENSE](LICENSE). PubSubClient, U8g2 and the ESP8266 core are separate projects with their own licences and are not included.
