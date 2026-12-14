# Documentation status: planned vs built

The ErgoSense prototype **works**: the firmware, the web app and the hardware all run together. But the early design documents were written before the parts were chosen and the code was finished, so they do **not match the prototype 100%**. This page lists the differences so nobody is confused. Everything outside `docs/design/` describes the prototype as built.

| Documents | What they describe |
|---|---|
| `README.md`, `docs/USER_GUIDE.*` (for people using the device), `docs/BUILD_GUIDE.md`, `docs/HARDWARE_AND_WIRING.md`, `docs/MQTT_API.md` (for builders), `firmware/`, `dashboard/`, `broker/` | The prototype **as built** |
| `docs/design/*` (including `TP0.md`, in French) | The **plan and design intent**, kept for reference |

## Differences between the plan and the prototype

| Topic | Design documents say | Prototype as built |
|---|---|---|
| Alert feedback | Vibration motor, discreet on the back | **Buzzer module** and an RGB LED. The university supplied a buzzer. The rest of the system is unchanged, and a vibration motor can be added later (see `HARDWARE_AND_WIRING.md`). |
| Status light | One LED | RGB LED module: the color shows the mode, red shows an alert, amber shows a pause |
| Main board | XIAO ESP32-C3 for the final compact device | **Freenove ESP32-WROVER** (its camera is not used). The XIAO board is still the plan for a compact version. |
| Dashboard | ThingsBoard considered | **Mosquitto** broker on a computer and a **single-page web app** (`dashboard/ergosense_app.html`) |
| Sensor reading | 25 Hz as a starting point | 50 Hz (every 20 ms), smoothed |
| Data sent | A measurement about every 2 seconds, plus events | Events as they happen, plus **one summary per minute**, and the device state |
| Power | LiPo battery and charger | **USB only**, no battery yet |
| Calibration | Guided capture over about 3 seconds with checks | **Instant**: hold the button 2 to 6 seconds and release. The device also calibrates automatically at power-on. |
| Button | Tap for status or snooze, double tap for mode (draft 0.2) | Tap = next mode, double tap = pause 30 s, hold 2 to 6 s = calibrate, hold more than 6 s = standby |
| Alert logic | Movement and reclined detection, escalation, cooldown, snooze, break reminders | **Limit, delay and a 3° recovery margin only**, plus manual pause |
| Settings | Changed from a dashboard or web page, and saved | Sliders in the web app, **not saved** after a restart |
| Stored data | Session log on the device and history in a database | Nothing stored on the device. The web app keeps today's numbers in the browser page only. |
| Parts list (old) | Coin vibration motor, transistor, diode, resistor | Buzzer module, no driver circuit. See `HARDWARE_AND_WIRING.md` for the real list. |

What did not change: one sensor on the upper back (no neck sensing), the three modes (Everyday, Focus, Silent) with the same default limits and delays, and the idea of an awareness tool rather than a medical device.

## Known quirks of the current firmware

- A tap in standby still changes the mode.
- In Silent mode the RGB LED still blinks red during an alert, and the beeps during a button hold are silent.
- At power-on the device calibrates to whatever posture it is in.
- The pause lasts 30 seconds (a test value).
- The web app sliders start at the default values and do not read the device's current values.
- The web app downloads its MQTT library from the internet.
- The broker accepts anonymous connections: private networks only.

## About two older images

- `images/schema_synoptique.png` is the original planning diagram (in French). It shows a vibration motor, which the prototype replaced with a buzzer.
- `images/ErgoSense_Concept_Illustration.svg` is a concept drawing of the envisioned compact wearable. It is not a picture of the prototype.

## Keeping this up to date

When something in the prototype changes, update `USER_GUIDE.md` and `HARDWARE_AND_WIRING.md` first, then add or edit a line here.
