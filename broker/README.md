# MQTT broker

ErgoSense uses [Eclipse Mosquitto](https://mosquitto.org/). `mosquitto.conf` opens two ports:

| Port | Used by |
|---|---|
| 1883 | The ESP32 (MQTT) |
| 9001 | The web app (MQTT over WebSockets) |

## Run it

```bash
mosquitto -c mosquitto.conf -v
```

On Windows, run it from the Mosquitto install folder or give the full path to `mosquitto.exe`. If Windows Firewall asks, allow ports 1883 and 9001 on the private network.

## Find your computer's address

The ESP32 and the web app need the computer's IPv4 address: `ipconfig` on Windows, `ip addr` or `ifconfig` on Linux and macOS. The computer and the ESP32 must be on the same network.

## Check that it works

```bash
mosquitto_sub -h localhost -t "ergosense/dev01/#" -v
```

When the ESP32 is connected you should see `status online` and a summary every minute.

## Security

Anonymous access is enabled, which is acceptable only on a private demo network. Do not expose these ports to the Internet.

Full setup steps and troubleshooting: [../docs/BUILD_GUIDE.md](../docs/BUILD_GUIDE.md).
