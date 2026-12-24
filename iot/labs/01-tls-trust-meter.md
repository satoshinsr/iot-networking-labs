# IoT lab 1: TLS trust meter

Compare plain HTTP, valid TLS and a certificate with the wrong name. The screen shows AMBER, GREEN or RED.

Sketch: `trust-meter-oled`. Topic: `lab/trust-meter/state`.

## Tutor setup

```bash
/opt/tls-lab/make_cert.sh
touch /opt/tls-lab/amber.log /opt/tls-lab/green.log /opt/tls-lab/red.log
sudo cp /opt/tls-lab/nginx-tls-lab.conf /etc/nginx/sites-available/tls-lab
sudo ln -sf /etc/nginx/sites-available/tls-lab /etc/nginx/sites-enabled/tls-lab
sudo nginx -t && sudo systemctl reload nginx
/opt/tls-lab/auto_mqtt.sh
```

Leave `auto_mqtt.sh` running. It watches the Nginx logs and publishes the state.

## Learner steps

1. Open a tunnel with your own account, and leave the window open.

   ```bash
   ssh -L 8081:127.0.0.1:8081 -L 8443:127.0.0.1:8443 -L 8444:127.0.0.1:8444 lab1@labpi.local
   ```

2. Open `http://localhost:8081/`. The browser says the page is not secure and the screen shows AMBER.
3. In the SSH window, make a request that checks the certificate.

   ```bash
   curl -i --cacert /opt/tls-lab/certs/lab.crt --resolve tls-ok.lab.local:8443:127.0.0.1 https://tls-ok.lab.local:8443/
   ```

   Find `Strict-Transport-Security` in the headers. The screen shows GREEN.
4. Repeat it with the other name and port.

   ```bash
   curl -i --cacert /opt/tls-lab/certs/lab.crt --resolve tls-mismatch.lab.local:8444:127.0.0.1 https://tls-mismatch.lab.local:8444/
   ```

   The request fails because the name is not in the certificate. The screen does not change, because curl stops before it sends a request.
5. Ask your tutor to repeat step 4 with `-k`, which skips the check. The page loads and the screen shows RED.
6. Open `https://localhost:8443/` in a browser. You get a warning here too. Do not click past it.

## Questions

1. Why does the browser warn you about `https://localhost:8443/` when curl accepted the same certificate?
2. What does the HSTS header tell a browser to do next time?
3. Why is `-k` a bad habit in scripts?

Close the tunnel with `exit`.
