# Hardware and wiring (prototype as built)

![The assembled prototype running](../images/prototype_running.jpg)

## Parts used

| Part | Role | Notes |
|---|---|---|
| Freenove ESP32-WROVER board | Main board: reads the sensor, runs the detection, connects to Wi-Fi | Powered and programmed over USB-C. Its camera is not used. |
| MPU6050 module (GY-521) | Motion sensor (3-axis accelerometer and 3-axis gyroscope) | I2C, address 0x68. Only the accelerometer is used by the firmware. |
| RGB LED module (4 pins: R, G, B and minus) | Mode and alert light | The current-limiting resistors are on the module. |
| Buzzer module (3 pins: S, middle, minus) | Sound feedback | See the note on the buzzer below. |
| Push button | The only control | Wired to ground, internal pull-up. |
| Breadboard and jumper wires | Connections | |
| USB-C cable | Power and upload | The prototype has no battery. |

![The parts before assembly](../images/components.jpg)

## Pin map

| Function | Board pin | Notes |
|---|---|---|
| MPU6050 SDA | GPIO 32 | |
| MPU6050 SCL | GPIO 33 | |
| MPU6050 VCC / GND | 3.3 V / GND | AD0 low gives address 0x68 |
| RGB LED R / G / B | GPIO 25 / 26 / 27 | Module minus pin to GND |
| Buzzer S | GPIO 14 | Module minus pin to GND |
| Button | GPIO 13 | Other leg to GND |
| On-board LED (labelled IO2) | GPIO 2 | Lights when the tilt passes the limit |

![Wiring diagram](../images/wiring_diagram.png)

![The breadboard](../images/prototype_breadboard.jpg)

## Important notes

- **Unplug the camera ribbon cable.** GPIO 25, 26 and 27 are also wired to the camera connector on this board. With the cable removed, the RGB LED pins are free.
- **Boot pins.** GPIO 12, 0 and 15 are not used because they affect how the ESP32 boots. GPIO 2 only drives the small on-board LED.
- **Pin names.** Always read the names printed next to the pins on your own modules. Pin order differs between manufacturers.
- **LED brightness.** At 3.3 V the red LED is much brighter than green and blue, so the firmware scales red down (`SCALE_R`). Change it in the sketch if your module looks different.

## About the buzzer (what changed from the original plan)

The original design used a **vibration motor** for discreet feedback on the back. The university supplied a **buzzer module**, so the prototype gives sound feedback. Detection, modes, calibration and the app work exactly the same.

The firmware plays different tones for different events (alert, calibration, pause). A passive buzzer module reproduces these tones. An active buzzer module sounds at its own fixed pitch instead.

### Switching to a vibration motor (not tested)

A motor needs more current than a GPIO pin can supply, so it needs a driver: an NPN transistor (for example 2N2222) with a 1 kΩ resistor between the GPIO pin and the base, and a flyback diode (for example 1N4001) across the motor. In the firmware, the beeps would be replaced by on and off pulses on that pin. This has not been built or tested in this project.

## Planned final hardware

The planned compact version uses a XIAO ESP32-C3 board, a LiPo battery and a small enclosure. The reasoning for the board, actuator and sensor choices is in [design/ErgoSense_Component_Choices.md](design/ErgoSense_Component_Choices.md). It is not built yet.
