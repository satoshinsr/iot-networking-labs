# IoT lab 6: Protected Management Frames

Follow a client through four states and explain what 802.11w changes.

Sketch: `pmf-observer-oled`. Topic: `lab/pmf/state`.

This lab displays states that the tutor publishes. It does not attack anything or measure a real access point.

## Tutor demo

```bash
/opt/pmf-lab/record_pmf.sh WPA2-OPEN "PMF off"
sleep 10
/opt/pmf-lab/record_pmf.sh DROP "client disconnected"
sleep 8
/opt/pmf-lab/record_pmf.sh RECOVERED "client back"
sleep 10
/opt/pmf-lab/record_pmf.sh PMF-ON "PMF required"
cat /opt/pmf-lab/pmf.log
```

`WPA2-OPEN` is the label for WPA2 with PMF turned off. It does not mean an open network.

## Learner steps

1. Watch the screen and write down each state.
2. Use the times in `pmf.log` to work out how long the client was away.
3. Complete the table.

| Setting | PMF off | PMF required |
| --- | --- | --- |
| Are deauthentication frames checked? | | |
| What happens to a forged one? | | |
| Can old devices still connect? | | |

## Questions

1. Why could anyone forge a deauthentication frame before 802.11w?
2. Which security type requires PMF: WPA2 or WPA3?
3. Does PMF stop radio jamming? Explain your answer.
