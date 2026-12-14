# Web app

`ergosense_app.html` is a single page with no build step. It connects to the Mosquitto broker over WebSockets and shows the device state, today's posture, a per-minute trend and recent events. It also sends the mode and the limit and delay settings to the device.

## Use

1. Start the broker (see [../broker/README.md](../broker/README.md)).
2. Open `ergosense_app.html` in a browser.
3. Enter the IPv4 address of the computer running the broker and press **Connect**. The address is remembered.

## Notes

- The page loads its MQTT library (`mqtt.js`) from the internet, so the browser needs internet access.
- It connects to `ws://<address>:9001`. A page served over **https** (for example GitHub Pages) cannot open a `ws://` connection, so open the file locally or serve it over plain http on your network.
- Topics use the prefix `ergosense/dev01/`. To use another device name, change it in the script (`T`) and in the firmware (`DEV`).
- Statistics are kept in the browser page only. Reloading the page resets them.
- The sliders do not read the device's current values and the device does not save them.

Full setup steps and troubleshooting: [../docs/BUILD_GUIDE.md](../docs/BUILD_GUIDE.md).
