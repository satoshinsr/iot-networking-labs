# IoT lab 5: probe request counter

Count the Wi-Fi probe requests around a board and discuss what a count can tell you.

Sketch: `probe-sniffer-oled`. This sketch does not join Wi-Fi and needs no `secrets.h`.

Read the safety notes in the main README first. Use your own test device.

## Tutor setup

```bash
touch /opt/probe-lab/probes.log
/opt/probe-lab/log_probes.sh
```

## Learner steps

1. Power the board. The large number is probe requests. `mgmt` is all management frames.
2. Write down both numbers. Turn Wi-Fi off and on again on a test phone, wait a minute and write them down again.
3. Connect with `ssh lab1@labpi.local` and log your result. Use a short tag, never a MAC address or a name.

   ```bash
   mosquitto_pub -h 127.0.0.1 -t lab/probes/learner -m "$USER:PROBES_UP"
   tail -n 5 /opt/probe-lab/probes.log
   ```

## Why the board does not publish the count

An ESP8266 has one radio. An earlier version listened and used MQTT at the same time, and the board kept losing its connection. This version only listens.

## Questions

1. Why is `mgmt` much higher than the probe count?
2. Why do modern phones use random MAC addresses when they scan?
3. Why is it better to log a count than a list of addresses?
