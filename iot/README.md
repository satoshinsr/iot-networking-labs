# IoT lab setup

These steps prepare a Raspberry Pi as the lab server. Use an admin account on the Pi. The examples call the Pi `labpi.local`, give it the lab address `10.0.10.1`, and use learner accounts `lab1` to `lab8`. Change these to match your network.

The steps assume that the Pi already has an address on an isolated network that the boards can join. Setting up that network is not covered here.

## Wiring

The sketches were written for a board with a built-in SSD1306 screen on these pins:

| Screen | ESP8266 |
| --- | --- |
| SCL | GPIO14 (D5) |
| SDA | GPIO12 (D6) |

If the screen stays blank, check the pins for your board and change the two numbers in the `u8g2(...)` line. Many boards have a two-colour panel. The sketches keep the title in the top 16 rows so it does not cross the colour change.

## Install

```bash
sudo apt update
sudo apt install -y nginx openssl mosquitto mosquitto-clients dnsutils
sudo mkdir -p /opt/tls-lab /opt/dns-drill /opt/alert-lab /opt/awareness-portal /opt/probe-lab /opt/pmf-lab
sudo chown "$USER" /opt/tls-lab /opt/dns-drill /opt/alert-lab /opt/awareness-portal /opt/probe-lab /opt/pmf-lab
```

From the `iot/pi` folder of this repository:

```bash
cp -r tls-lab/. /opt/tls-lab/
cp dns-drill/*.py /opt/dns-drill/
cp alert-tuning/tune_alerts.py /opt/alert-lab/
cp awareness-portal/portal.py /opt/awareness-portal/
cp probe-lab/log_probes.sh /opt/probe-lab/
cp pmf-lab/record_pmf.sh /opt/pmf-lab/
sudo install -m 755 alert-tuning/tune-alerts /usr/local/bin/tune-alerts
cp lab.env.example lab.env
```

Edit `lab.env` and `mosquitto/lab.conf` if the Pi's lab address is not `10.0.10.1`. Then start the broker:

```bash
sudo cp mosquitto/lab.conf /etc/mosquitto/conf.d/lab.conf
sudo systemctl restart mosquitto
```

Mosquitto will not start if the address in `lab.conf` does not exist on the Pi.

## Check the broker

```bash
mosquitto_sub -h 127.0.0.1 -t 'lab/#' -v
```

Leave this running. Each lab should print a message here, even with no board connected.
