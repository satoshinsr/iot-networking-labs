# IoT lab 4: Wi-Fi awareness portal

Look at a simulated captive portal and explain what a fake access point can and cannot see.

Sketch: `evil-twin-oled`. Topic: `lab/evil-twin/clients`.

## Tutor setup

```bash
python3 /opt/awareness-portal/portal.py
```

The page listens on loopback only. To show each learner's account name on the screen, the script must run as root, because it looks up who owns each SSH tunnel. Without root it shows `lab` for everyone.

## Learner steps

1. Open a tunnel and leave it open.

   ```bash
   ssh -L 8094:127.0.0.1:8094 lab1@labpi.local
   ```

2. Open `http://localhost:8094/`. The screen shows the number of visits.
3. Enter the alias `learner-test` and select **Acknowledge**. Never type a real name, email address or password. The screen shows ACK.
4. Close the tunnel with `exit`.

## Questions

1. What clues would tell you that a real captive portal is fake?
2. Why can a fake access point not silently read a site that uses HTTPS and HSTS?
3. What can it still see?
