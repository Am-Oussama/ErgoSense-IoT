# MQTT interface

The device is called `dev01`. Every topic starts with `ergosense/dev01/`. The broker is Mosquitto, configured in [../broker/mosquitto.conf](../broker/mosquitto.conf): port 1883 for the ESP32, port 9001 (WebSockets) for the web app.

## Published by the device

| Topic | Retained | Payload | When |
|---|---|---|---|
| `status` | yes | `online` or `offline` | `online` after connecting. The broker publishes `offline` (last will) if the device disappears. |
| `state` | yes | `{"mode":"EVERYDAY","paused":false,"standby":false}` | At connection and after every change |
| `event` | no | See below | When something happens |
| `summary` | no | See below | Every 60 seconds |

### Events

| Payload | Meaning |
|---|---|
| `{"event":"alert_on","tilt":17.3}` | An alert started. `tilt` is in degrees. |
| `{"event":"alert_off","duration_s":14}` | The alert ended. `duration_s` counts from the moment the tilt first passed the limit, so it includes the delay. |
| `{"event":"mode_change","mode":"FOCUS"}` | The mode changed (button or app). |
| `{"event":"pause_on"}` / `{"event":"pause_off"}` | Pause started / ended or cancelled. |
| `{"event":"calibrated"}` | A new upright reference was saved. |
| `{"event":"standby_on"}` / `{"event":"standby_off"}` | Standby on / off. |

### Summary (one per minute)

```json
{"mode":"EVERYDAY","tilt_avg":3.2,"tilt_max":11.5,"good_pct":97,"slouch_s":0,"active_pct":100}
```

| Field | Meaning |
|---|---|
| `tilt_avg`, `tilt_max` | Average and maximum tilt (degrees) while active |
| `good_pct` | Percentage of active time with the tilt at or under the limit |
| `slouch_s` | Seconds spent in an alert during the minute |
| `active_pct` | Percentage of the minute the device was not paused or in standby |

## Commands sent to the device

Publish to `ergosense/dev01/cmd/...`:

| Topic | Payload | Effect |
|---|---|---|
| `cmd/mode` | `EVERYDAY`, `FOCUS` or `SILENT` | Changes the mode |
| `cmd/limit_everyday` | 5 to 40 (degrees) | Everyday limit. Silent uses the same value. |
| `cmd/limit_focus` | 5 to 40 (degrees) | Focus limit |
| `cmd/delay_everyday` | 1 to 60 (seconds) | Everyday delay. Silent uses the same value. |
| `cmd/delay_focus` | 1 to 60 (seconds) | Focus delay |

Values outside the range are clamped. Changes are not saved: the device returns to its defaults after a restart. The device does not publish the current limits back.

## Try it from a terminal

```bash
# watch everything the device publishes
mosquitto_sub -h localhost -t "ergosense/dev01/#" -v

# change the mode, then the Focus limit
mosquitto_pub -h localhost -t ergosense/dev01/cmd/mode -m FOCUS
mosquitto_pub -h localhost -t ergosense/dev01/cmd/limit_focus -m 12
```

## Security

The broker allows anonymous connections. Use it on a private network only. To use several devices, change `DEV` in the firmware and the topic prefix in the web app.
