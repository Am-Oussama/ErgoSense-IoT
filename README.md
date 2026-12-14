# ErgoSense

**A connected posture coach for your desk.** A small ESP32 device with a motion sensor warns you when you stay slouched, and a live web app shows your posture over time.

<!-- Videos: add links here (demo, how to use, how to build) -->

![The ErgoSense prototype running](images/prototype_running.jpg)

## What it does

- Measures the tilt of your upper body with an MPU6050 motion sensor, 50 times per second.
- Compares it with the posture you calibrated as "upright".
- If you stay beyond a limit for too long, it blinks red and beeps. Short movements are ignored.
- Three modes: **Everyday** (relaxed), **Focus** (stricter) and **Silent** (no sound).
- One button controls everything: change mode, pause, calibrate, standby.
- Sends events and a per-minute summary over Wi-Fi (MQTT) to a live web app.
- Detection runs on the device, so alerts keep working without Wi-Fi.

ErgoSense is an awareness tool, **not a medical device**. It does not diagnose or treat pain.

## How it works

![Architecture](images/architecture.png)

## Where to start

| I want to... | Read |
|---|---|
| **Use** a finished device | [User Guide](docs/USER_GUIDE.pdf) ([Markdown](docs/USER_GUIDE.md)) |
| **Build** it, wire it, flash it, run the broker and the app | [Build guide](docs/BUILD_GUIDE.md) and [Hardware and wiring](docs/HARDWARE_AND_WIRING.md) |
| **Connect** to it or extend it | [MQTT interface](docs/MQTT_API.md) |
| Understand what was planned and what differs | [Documentation status](docs/DOCUMENTATION_STATUS.md) |

## Quick start (builders)

1. Wire the hardware and unplug the camera ribbon on the Freenove board.
2. Copy `firmware/ErgoSense_MQTT/config.example.h` to `config.h` and enter your Wi-Fi and your computer's IPv4 address.
3. Upload `ErgoSense_MQTT.ino` with the Arduino IDE (board "ESP32 Wrover Module", ESP32 core 3.x, library PubSubClient).
4. Start the broker: `mosquitto -c broker/mosquitto.conf -v`.
5. Open `dashboard/ergosense_app.html`, enter the computer's IPv4 address and press Connect.
6. Calibrate: sit upright, hold the button until the high beep (2 s), then release.

The full steps and troubleshooting are in the [Build guide](docs/BUILD_GUIDE.md).

## Modes and button at a glance

| Mode | LED | Limit | Delay |
|---|---|---|---|
| Everyday | green | 15° | 10 s |
| Focus | blue | 10° | 3 s |
| Silent | purple | 15° | 10 s (no sound) |

| Gesture | Action |
|---|---|
| Tap | Next mode |
| Double tap | Pause 30 s (again to cancel) |
| Hold 2 to 6 s, release | Calibrate (high beep at 2 s) |
| Hold more than 6 s, release | Standby / wake |

## Repository layout

```
ErgoSense-IoT/
├── firmware/ErgoSense_MQTT/   ESP32 sketch and config.example.h
├── dashboard/                 web app (one HTML file)
├── broker/                    Mosquitto configuration
├── docs/                      user guide, build guide, hardware, MQTT interface, status
│   └── design/                planning documents (kept for reference)
├── images/                    photos, wiring diagram, figures
└── presentation/              project slides
```

## Documentation status

The prototype works (firmware, web app and hardware), but the early design documents do **not match it 100%**. For example, the design planned a vibration motor and the university supplied a buzzer, so the prototype gives sound feedback. Everything that differs is listed in [docs/DOCUMENTATION_STATUS.md](docs/DOCUMENTATION_STATUS.md). The files outside `docs/design/` describe the prototype as built.

## Known limitations

- Powered by USB, no battery yet.
- Settings changed in the app are not saved after a restart.
- One total tilt angle only: no forward versus sideways, and no neck sensing.
- The broker accepts anonymous connections: use a private network.
- No movement detection or break reminders yet.

## Roadmap

LiPo battery and compact board (XIAO ESP32-C3), saved settings, break reminders and movement detection, guided calibration, a vibration motor option, history in a database, a phone app.

## License

[MIT](LICENSE).
