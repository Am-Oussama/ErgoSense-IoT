# ErgoSense User Guide

*Version 1.1  |  For people using the device*

ErgoSense is a small posture coach. A motion sensor measures how far you lean away from the posture you call upright. If you stay leaning for too long, it warns you with a blinking red light and a beeping buzzer, so you can sit back. It can also send your posture data to a live web app on a computer. It is a reminder tool, not a medical device.

---

## 1. Your device at a glance

![Figure 1. The ErgoSense prototype.](../images/prototype_running.jpg)

*Figure 1. The ErgoSense prototype.*

| Part | What it does |
|---|---|
| Button | The only control: change mode, pause, calibrate, standby. |
| RGB LED | Shows the mode with a color, and flashes red when it is time to sit back. |
| Buzzer | Beeps for alerts and for button feedback. |
| Motion sensor | Measures the tilt of your upper body. Keep it fixed in the same orientation every time. |
| Small blue LED on the board | Lights as soon as you lean past your limit, before the alert starts. |
| USB cable | Supplies power. The prototype has no battery. |

---

## 2. Getting started

| # | Step |
|---|---|
| 1 | Plug in the USB cable. The LED shows red, green, blue and white one after another, you hear one beep, and the device calibrates itself to the posture it is in. |
| 2 | Fix the motion sensor on your upper back, between the shoulder blades. For a demo, tape works. Keep its cable slack and use the same orientation every time. |
| 3 | Sit upright in the posture you want to keep, then calibrate (below). Do this whenever you move the sensor or change your seat. |
| 4 | Work as usual. The LED blinks in the color of the current mode. If you slouch for too long, it flashes red and beeps. |

### Calibrate: tell the device what upright means

![Figure 2. What happens depending on how long you hold the button.](../images/button_timeline.png)

*Figure 2. What happens depending on how long you hold the button.*

| # | How to calibrate |
|---|---|
| 1 | Sit upright in the posture you want ErgoSense to treat as good, and keep still. |
| 2 | Press and hold the button. Do not release yet. |
| 3 | After 2 seconds you hear a short high beep. You may release now. |
| 4 | Release before 6 seconds. A green flash and a short beep confirm that the posture is saved. |
| 5 | If you keep holding until a lower beep sounds (6 seconds), releasing puts the device in standby instead. Hold 6 seconds again to wake it, then calibrate again. |
| 6 | In Silent mode there are no beeps. Hold for about 3 to 4 seconds, then watch for the green flash. |

> The saved posture is the one you are in at the moment you release the button. After calibrating, ErgoSense measures one total angle away from it, in any direction.

---

## 3. Modes

| Mode | LED | Limit | Delay | Use it when |
|---|---|---|---|---|
| Everyday | green | 15° | 10 s | A normal day. Fewer interruptions. |
| Focus | blue | 10° | 3 s | A long study or work session. Stricter and faster. |
| Silent | purple | 15° | 10 s | You want no sound: meetings, tests. It still detects and records. |

- The limit is how far you can lean from your calibrated posture before it counts as slouching. The delay is how long you must stay beyond the limit before the alert starts.
- In Silent mode there is no buzzer and no beep, and the small blue LED stays off. The RGB LED still flashes red during an alert, and the event is still recorded.
- Limits and delays can be changed from the web app. Silent uses the same values as Everyday.

---

## 4. Button controls

| Gesture | Action | What you see and hear |
|---|---|---|
| Tap (press shorter than 2 s) | Next mode: Everyday, Focus, Silent, Everyday | The RGB LED blinks 1, 2 or 3 times in the new mode's color. |
| Double tap (two taps within 0.4 s) | Pause alerts for 30 seconds. Double tap again to cancel. | Two low beeps and a slow amber blink. One higher beep when the pause ends or is cancelled. |
| Hold 2 to 6 s, then release | Calibrate | High beep at 2 s. Green flash and a short beep on release. |
| Hold more than 6 s, then release | Standby, or wake up from standby | Lower beep at 6 s. In standby all LEDs are off. A longer beep on wake-up. |

- A single tap takes effect after about half a second, because the device waits to see whether a second tap follows.
- In Silent mode none of the beeps are played, including the ones during a hold.
- In standby there are no alerts, but a tap still changes the mode, so avoid pressing the button while in standby.

---

## 5. Lights and sounds

| RGB LED | Meaning |
|---|---|
| **green** | Blinking about once per second: Everyday mode, all good |
| **blue** | Blinking: Focus mode, all good |
| **purple** | Blinking: Silent mode, all good |
| **red** | Fast blinking: alert. You stayed beyond the limit for the whole delay. |
| **amber** | Slow blinking: alerts are paused |
| **green** | One short flash: calibration saved |
| **off** | Standby. Also the dark part of each blink. |

| Sound | Meaning |
|---|---|
| Short beeps, 0.15 s every 0.6 s | Alert. Stops when you sit back within 3° under the limit. |
| One beep when plugged in | Ready. Calibration is done. |
| High beep while holding the button (2 s) | You can release now to calibrate. |
| Lower beep while holding the button (6 s) | Releasing now means standby. |
| Short beep after releasing | Calibration saved. |
| Two low beeps, then one higher beep | Pause started, then pause ended or cancelled. |
| One longer beep | Woke up from standby. |

---

## 6. How an alert works

![Figure 3. Everyday mode with the default limit and delay.](../images/alert_timeline.png)

*Figure 3. Everyday mode with the default limit and delay.*

- The sensor is read 50 times per second and smoothed, then compared with your calibrated posture.
- When you pass the limit, a timer starts. If you sit back before the delay ends, nothing happens, so short movements are ignored.
- If you stay beyond the limit for the whole delay, the alert starts: red fast blink and beeps.
- The alert stops only when you are back below the limit minus 3°. This margin stops the alert from flickering when you sit right at the limit.
- Pause and standby switch detection off and end any running alert.

---

## 7. The web app (optional)

The web app shows your posture on a computer while you work. Ask whoever set up your device for the address of the computer that runs it (an IPv4 address), type it in the app and press Connect.

| Part | What it shows or does |
|---|---|
| Right now | Device online or offline, current mode, and Active, Paused or Standby. |
| Today | A ring with the share of active time at or under your limit, the number of alerts, the longest slouch and the last event. |
| Trend | The last 60 minutes: good posture percentage (green) and average tilt (amber), one point per minute. |
| Settings | Mode buttons, and sliders for the Everyday and Focus limit and delay. A slider sends its value when you release it. |
| Recent events | The last eight events with the time. |

- The numbers count from the moment the page was opened. Reloading the page resets them.
- Settings changed in the app are lost when the device is unplugged. It returns to its default values.
- The sliders start at the default values and do not show the device's current values.
- The page needs an internet connection to open.

---

## 8. Troubleshooting

| Problem | Likely cause | What to do |
|---|---|---|
| Red alert right after plugging in | It was switched on while you were slouching | Sit upright and calibrate again. |
| Never alerts | Paused (amber), standby (LED off), calibrated while slouching, or the limit is high | Check the LED. Sit upright and calibrate. Lower the limit or the delay in the app. |
| Too many alerts | Limit too strict, or the sensor moved | Switch to Everyday, raise the limit, fix the sensor firmly, then calibrate. |
| No sound | Silent mode (purple) | Tap to change mode. If there is still no sound, the buzzer wiring needs checking. |
| Hold did not calibrate | Released after the lower beep, or in Silent mode without beeps | Release between the two beeps, or hold 3 to 4 seconds in Silent mode. Wait for the green flash. |
| Everything is dark | Standby, or no power | Check the USB cable, then hold the button for more than 6 seconds. |
| App says Not connected, or the device Offline | The computer or the device network is not ready | Ask whoever set up the device. The steps are in BUILD_GUIDE.md in the GitHub repository. |

Wiring or setup problems (colors wrong, upload failing, sensor errors) are covered in BUILD_GUIDE.md and HARDWARE_AND_WIRING.md in the docs folder of the GitHub repository.

---

## 9. Good to know

- ErgoSense is not a medical device. It does not diagnose or treat pain, and no benefit for pain has been shown.
- It measures the tilt of the sensor only. It cannot measure your neck or head, and it gives one total angle, not forward versus sideways lean.
- Your data goes only to the computer on your own network that runs the broker. Use it on a private network.
- Remove the sensor if its tape irritates your skin.

---

## Quick reference

| Button | Action |
|---|---|
| Tap | Next mode (1, 2 or 3 blinks) |
| Double tap | Pause 30 s, or cancel the pause |
| Hold 2 to 6 s, release | Calibrate: sit upright and keep still |
| Hold over 6 s, release | Standby, or wake up |

| LED | Meaning |
|---|---|
| **green** | Everyday  15°, 10 s |
| **blue** | Focus  10°, 3 s |
| **purple** | Silent  15°, 10 s, no sound |
| **red** | Alert: sit back |
| **amber** | Paused |
| **off** | Standby |

