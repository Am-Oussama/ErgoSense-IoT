# Build and setup guide

This guide is for people who **build, flash and run** ErgoSense. If you only want to use a finished device, read the [User Guide](USER_GUIDE.pdf) ([Markdown](USER_GUIDE.md)) instead.

## 1. What you need

| Item | Details |
|---|---|
| Hardware | Freenove ESP32-WROVER, MPU6050 module, push button, RGB LED module, buzzer module, breadboard, jumper wires, USB-C cable. Details and wiring: [HARDWARE_AND_WIRING.md](HARDWARE_AND_WIRING.md). |
| A computer | Runs the Mosquitto broker and shows the web app. Note its IPv4 address (`ipconfig` on Windows, `ip addr` on Linux). |
| A Wi-Fi network | 2.4 GHz. A phone hotspot works. The computer and the ESP32 must be on the same network. |
| Software | Arduino IDE 2.x with the ESP32 board package **3.x** and the **PubSubClient** library. Mosquitto. |
| Internet in the browser | The web app downloads its MQTT library each time it opens. |

![Wiring diagram](../images/wiring_diagram.png)

## 2. Setup steps

| # | Step | Details |
|---|---|---|
| 1 | Wire it | Follow the wiring diagram above. **Unplug the camera ribbon** from the board, because the RGB LED uses pins 25, 26 and 27. |
| 2 | Set Wi-Fi | In `firmware/ErgoSense_MQTT/`, copy `config.example.h` to `config.h`. Enter the Wi-Fi name, the password and the computer's IPv4 address. `config.h` is ignored by Git. |
| 3 | Upload | Open `ErgoSense_MQTT.ino` in Arduino IDE. Board: **ESP32 Wrover Module**. Upload. If it stays on "Connecting...", hold the BOOT button on the board. |
| 4 | Start the broker | `mosquitto -c broker/mosquitto.conf -v`. Allow ports 1883 and 9001 in the firewall if asked. See [../broker/README.md](../broker/README.md). |
| 5 | Open the app | Open `dashboard/ergosense_app.html` in a browser, type the computer's IPv4 address and press Connect. See [../dashboard/README.md](../dashboard/README.md). |
| 6 | Check | The app shows Connected and Device: Online. In the Arduino serial monitor (115200 baud) you see `MPU6050 initialized` and `MQTT connected`. |

## 3. First test

1. The RGB LED shows red, green, blue, then white, and you hear a beep. The device then calibrates itself.
2. Tilt the sensor beyond 15° and hold it. After about 10 seconds the LED flashes red and the buzzer beeps.
3. Return the sensor to its calibrated position. The alert stops once the tilt is below 12°.
4. Try the button: tap changes the mode, hold 2 to 6 seconds calibrates. All gestures are described in the [User Guide](USER_GUIDE.md).

## 4. Values you can change

All of them are constants near the top of `ErgoSense_MQTT.ino`: the default limit and delay for each mode, the 3° recovery margin, the pause length, the RGB brightness balance, the device name and the pins. See [../firmware/README.md](../firmware/README.md).

## 5. Troubleshooting for builders

| Problem | Likely cause | What to do |
|---|---|---|
| `config.h: No such file or directory` when compiling | `config.h` was not created | Copy `config.example.h` to `config.h` in the same folder. |
| Serial monitor says `MPU6050 communication error` | Sensor wiring | Check 3.3 V, GND, SDA on pin 32 and SCL on pin 33. The I2C address is 0x68. |
| Upload fails | Board not in upload mode | Hold BOOT while the IDE shows "Connecting...". Check the board selection and the USB cable. |
| Compile error about `ledcAttachChannel` | ESP32 board package too old | Install the ESP32 package version 3.x. |
| LED colors wrong or too dim | RGB wiring or balance | R on 25, G on 26, B on 27, minus on GND. Check the names printed on the module. Adjust `SCALE_R`, `SCALE_G`, `SCALE_B`. |
| LED flickers or glows when it should be off | Camera still connected | Unplug the camera ribbon. |
| No sound | Buzzer wiring | S on pin 14, minus on GND. An active buzzer ignores the pitch. |
| App stays Not connected | Broker not running, wrong address or firewall | Start Mosquitto. Use the computer's IPv4 address. Allow port 9001. |
| App says it could not load the MQTT library | No internet in the browser | Connect the computer to the internet. |
| App shows the device Offline | The ESP32 is not reaching the broker | Check `config.h`, that the Wi-Fi is 2.4 GHz and that both are on the same network. The serial monitor prints `MQTT failed, rc=...`. |
| Page opened from GitHub Pages cannot connect | A secure (https) page cannot open a `ws://` connection | Open the file locally, or serve it over plain http on your network. |

## 6. Several devices

Change `DEV` in the firmware (for example `dev02`) and the topic prefix `T` in the web app. See [MQTT_API.md](MQTT_API.md) for all topics.
