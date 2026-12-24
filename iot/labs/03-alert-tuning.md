# IoT lab 3: alert tuning

Test one alert rule against different thresholds and find where it is too noisy or too quiet.

Sketch: `alert-tune-oled`. Topic: `lab/alert-tune/state`.

## Tutor setup

Let the learner accounts write to the log:

```bash
touch /opt/alert-lab/events.log
chmod 666 /opt/alert-lab/events.log
```

Any account can now change this log, so don't treat it as evidence.

## The rule

| Event rate | State |
| --- | --- |
| Below the threshold | OK |
| At or above the threshold | WARN |
| At or above 1.5 times the threshold | ALERT |

## Learner steps

1. Connect with `ssh lab1@labpi.local`.
2. Test event rates of 25, 120 and 200 per minute against thresholds of 50, 100 and 250. That makes nine runs. For example:

   ```bash
   tune-alerts 120 100
   ```

3. Record the nine results in a table. The screen shows your account name and the state.
4. Run `tune-alerts --reset` when you finish.

## Questions

1. Suppose 120 events a minute is normal for this network. Which threshold causes alert fatigue?
2. Which threshold misses a burst of 200?
3. Write a rule that needs two separate signals before it wakes anyone up. Explain your choice.
