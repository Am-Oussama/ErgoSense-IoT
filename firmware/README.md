# Firmware

`ErgoSense_MQTT/ErgoSense_MQTT.ino` is the whole firmware: sensor reading, tilt detection, modes, button gestures, LED and buzzer feedback, and MQTT.

## Requirements

- Arduino IDE 2.x
- ESP32 board package **3.x** (the sketch uses `ledcAttachChannel`, which needs core 3.0 or later)
- Library **PubSubClient** by Nick O'Leary (Library Manager)
- Board: Freenove ESP32-WROVER, selected as **ESP32 Wrover Module**

## Steps

1. Copy `ErgoSense_MQTT/config.example.h` to `ErgoSense_MQTT/config.h`.
2. Edit `config.h`: Wi-Fi name (2.4 GHz), password, and the IPv4 address of the computer running Mosquitto.
3. Open `ErgoSense_MQTT.ino`, choose the board and the serial port, and upload. If upload stays on "Connecting...", hold the BOOT button on the board.
4. Open the serial monitor at **115200 baud**. You should see `MPU6050 initialized` and, once the broker is running, `MQTT connected`.

`config.h` is listed in `.gitignore` so your password is never uploaded.

## Values you may want to change

| In the sketch | What it does |
|---|---|
| `MODE_ALERT_DEG`, `MODE_PERSIST_MS` | Default limit (degrees) and delay for each mode |
| `HYST_DEG` | Recovery margin below the limit (3°) |
| `PAUSE_MS` | Length of the pause (30 s, a test value) |
| `SCALE_R`, `SCALE_G`, `SCALE_B` | RGB brightness balance |
| `DEV` | Device name used in the MQTT topics (`dev01`) |
| Pin constants at the top | GPIO numbers. See [../docs/HARDWARE_AND_WIRING.md](../docs/HARDWARE_AND_WIRING.md). |

## Behavior

Everything is described in [../docs/USER_GUIDE.md](../docs/USER_GUIDE.md). The MQTT topics are in [../docs/MQTT_API.md](../docs/MQTT_API.md).

Full setup steps and troubleshooting: [../docs/BUILD_GUIDE.md](../docs/BUILD_GUIDE.md).
