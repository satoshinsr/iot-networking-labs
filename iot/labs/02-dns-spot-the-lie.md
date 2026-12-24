# IoT lab 2: DNS and DHCP, spot the lie

Compare a normal set of network settings with a spoofed one, then query a DNS server that lies about one name.

Sketch: `dns-drill-oled`. Topic: `lab/dns-drill/state`.

## Tutor setup

From the `iot/pi` folder, run each script in its own terminal:

```bash
python3 /opt/dns-drill/drill_server.py
```

```bash
set -a; . ./lab.env; set +a
python3 /opt/dns-drill/dns_responder.py
```

Set `LAB_UPSTREAM_DNS` in `lab.env` if you want ordinary names to resolve. Otherwise they are refused.

## Learner steps

1. Connect with `ssh lab1@labpi.local`.
2. Record the Pi's own settings.

   ```bash
   ip -br addr
   ip route
   cat /etc/resolv.conf
   ```

3. Fetch both records and compare the gateway, DNS server and portal address.

   ```bash
   curl -s http://127.0.0.1:8092/legit; echo
   curl -s http://127.0.0.1:8092/spoof; echo
   ```

   The screen shows LEGIT, then SPOOF.
4. Query the lab DNS server.

   ```bash
   dig @10.0.10.1 -p 5354 portal.lab.local +short
   dig @10.0.10.1 -p 5354 example.com
   ```

   The first name returns the Pi's address and the screen shows SPOOF. The second shows LEGIT.

The JSON values are examples. They are not the settings of your own computer, so don't expect them to match `ipconfig`.

## Questions

1. Which values in the spoofed record would worry you, and why?
2. How does DHCP snooping stop a rogue DHCP server?
3. What does DNSSEC prove? What does DNS over HTTPS protect?
4. If your computer trusts a dishonest DNS server, does encrypting the query help?
