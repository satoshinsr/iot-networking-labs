# Build log

## Changed for the public version

- Wi-Fi details and the broker address moved out of five sketches and into `secrets.h`.
- Lab addresses became `10.0.10.x`, and the made-up public address became `192.0.2.34`.
- Mosquitto now listens on loopback and one lab address, instead of every interface.
- The DNS responder takes its upstream server from `LAB_UPSTREAM_DNS`, and refuses other names if none is set.
- The learner portal limits how much form data it reads.
- Lab 1 uses curl to check the certificate. Through a tunnel to `localhost`, a browser shows a name warning for both TLS ports, so it could not show the difference.
- The probe counter uses `IRAM_ATTR`, because the older name gives a warning in the current ESP8266 core.
- The IoT lab sheets were rewritten from longer class notes. The networking sheets were converted from Word.

One thing to watch if you have older notes for the probe counter: they put the frame header at the wrong offset. The sketch here has the right one.

## Tested in a Linux container

- All six sketches compile for NodeMCU 1.0 with ESP8266 core 3.1.2, PubSubClient 2.8 and U8g2 2.37.1. Each sketch body was compiled as a C++ file, because the Arduino prototype tool wasn't available.
- Every Pi script ran against a real Mosquitto broker, and each expected message arrived.
- Nginx loaded the config. Curl accepted `tls-ok.lab.local` and rejected `tls-mismatch.lab.local`.
- `dig` returned the lab address for `portal.lab.local` and a refusal for `example.com`.
- All nine alert combinations gave the result in the rule table.
- The shell scripts pass ShellCheck.

## Still to check

This version hasn't been near real hardware: no ESP8266 board, no Raspberry Pi, and no upload from the Arduino IDE. DNS forwarding to an upstream server is untested. So are learner names in the portal, which need root and real SSH accounts. Nobody has worked through the Packet Tracer sheets from start to finish in this format.

## Checked on Windows 11

24 December 2026: all four Python scripts pass `python -m py_compile` on Python 3.14.6. Nothing else was run there.
