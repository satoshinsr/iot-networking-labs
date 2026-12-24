# How it works

## IoT labs

The Pi does the thinking. A script there publishes a short text message over MQTT, and a board that subscribes to the topic draws it on the screen. The probe counter is the exception, because it does its own counting.

| Lab | Publisher in `iot/pi/` | Topic | Messages |
| --- | --- | --- | --- |
| 1 | `tls-lab/auto_mqtt.sh` | `lab/trust-meter/state` | `AMBER`, `GREEN`, `RED`, `IDLE` |
| 2 | `dns-drill/drill_server.py`, `dns_responder.py` | `lab/dns-drill/state` | `LEGIT`, `SPOOF`, `IDLE` |
| 3 | `alert-tuning/tune_alerts.py` | `lab/alert-tune/state` | `lab1:WARN` |
| 4 | `awareness-portal/portal.py` | `lab/evil-twin/clients` | `lab1:3`, `lab1:ACK` |
| 5 | A learner, using `mosquitto_pub` | `lab/probes/learner` | `lab1:PROBES_UP` |
| 6 | `pmf-lab/record_pmf.sh` | `lab/pmf/state` | `WPA2-OPEN`, `DROP`, `RECOVERED`, `PMF-ON`, `IDLE` |

State messages in labs 1 to 4 and 6 are retained, so a board that restarts shows the current state at once.

### Sketches

Read one sketch and you can follow five of them. `setup()` joins Wi-Fi, `reconnect()` subscribes to the topic, and `callback()` checks the message and redraws the screen. They read `WIFI_SSID`, `WIFI_PASS` and `MQTT_HOST` from `secrets.h`.

`probe-sniffer-oled` is the odd one out. `snifferCb()` receives each frame in promiscuous mode and reads the type and subtype from the first byte of the 802.11 header. It counts all management frames, and separately counts subtype 4, which is a probe request.

### Pi scripts

- `auto_mqtt.sh` follows three Nginx logs with `tail -F`. When the active log changes, `tail` prints its name, and the script uses that to choose the state.
- `dns_responder.py` builds DNS replies by hand. It answers `portal.lab.local` with the lab address and forwards or refuses everything else. It uses port 5354 because 53 and 5353 are often taken by dnsmasq and Avahi.
- `portal.py` uses `ss` to find the process behind a connection, and takes the account name from that process. It accepts only `lab1` to `lab8`.

The web services listen on `127.0.0.1`, so learners need an SSH tunnel or an SSH session to reach them. Mosquitto also listens on the lab address, because the boards connect to it over Wi-Fi.

## Networking labs

The seven lab sheets use one Packet Tracer file, `Branch.pkt`, which grows from lab to lab.

| Lab | Adds |
| --- | --- |
| 1 | A plan on paper |
| 2 | Router R1, switch SW1, two PCs and a server |
| 3 | IPv6 beside IPv4 |
| 4 | VLANs 10, 20 and 30, routing between them, and a head office link |
| 5 | DHCP with a relay, and DNS |
| 6 | Traces and measurements |
| 7 | Guest Wi-Fi, a connection fault and a security fault |

The addresses in these labs exist only inside Packet Tracer.
