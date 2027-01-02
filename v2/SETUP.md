# First power and diagnostic

[Wiring PDF](Wiring-and-setup.pdf) · [Wire checklist](Wiring.csv) · [Bench sketch](USV_Bench/) · [Test log](Test-log.csv)

Work dry with an experienced adult, an accessible disconnect and a current-limited bench supply. Use the bench supply **in place of** the battery. Never feed a connected pack from it. Keep the propeller off, F1 out, and both motor and servo unplugged for the whole procedure. Power down and disconnect before changing a wire, fuse or board.

## 1. Make the controller safe to test

- Fit the band-matched LoRa antenna before power. Remove the Heltec from the socket card. Leave the onboard battery connector empty. Use only USB-C for programming.
- Keep `USV_Bench.ino` and `Frames.h` in one folder named `USV_Bench`. In Arduino IDE use the Espressif ESP32 package and select **Heltec WiFi LoRa 32(V3)**. Choose the USB serial port and upload. Disconnect USB before installing the board in the carrier.
- The sketch built with **esp32:esp32 3.3.11** for `esp32:esp32:heltec_wifi_lora_32_V3`. It sets GPIO4/5/6/7 low and never starts motor PWM, servo pulses, Wi-Fi or LoRa. A successful build does not prove the levels present during boot. Check those separately. The pull-downs on the buffer inputs are required.

## 2. Check each rail

1. Confirm the bench supply settings with a supervisor. Check polarity, terminal labels, insulated wiring, branch fuses and absence of a short before applying power. Use the project pack’s **measured** maximum for the later full-input test. About 18 V is an estimate.
2. Disconnect the loads. Fit the master fuse and one regulator branch fuse at a time. The meter’s black lead goes in COM and red lead in V. Select DC volts. Measure from GND to VOUT. An unloaded 4.8–5.2 V is expected. Switch off and unplug before proceeding. Never place a meter in current mode across a power source.
3. Leave F2 out after testing it. Power F3 with the Pi signal harness disconnected. Confirm M9N VCC at its plug and verify 3.3 V logic on the data lines. At the Heltec the GPS blue TX wire goes to GPIO47 on J2, physical pin 13. Use GPIO48 on J2, physical pin 14 for GPS RX if needed. The sketch receives at 115200 baud, 8N1. It sends no GPS configuration.
4. Slow flashes of the white user LED mean no recent valid frames. A steady light means a checksum-valid NMEA sentence or UBX packet arrived in the last three seconds. Fast flashes mean I2C initialization failed. A data stream can exist indoors with no position fix. Test for an actual fix separately outdoors.
5. Test F4 by itself before connecting SDA and SCL. Check HAT contact alignment, modem supply current, stable Pi voltage, ground continuity and USB detection. Never supply the Pi through two power inputs. Measure rail dips under modem bursts later.

## 3. Read four bytes from the Pi

Use [Raspberry Pi Imager](https://www.raspberrypi.com/software/) to prepare Raspberry Pi OS Lite with a username and secure access. In a terminal run `sudo raspi-config` and enable I2C under Interface Options. Install the test program while the Pi has internet access.

```sh
sudo apt update
sudo apt install i2c-tools
```

Shut down the Pi. Disconnect power. The [Pi header](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html) has 3.3 V pull-ups. Have the supervisor verify that neither board is powered through the other’s data pins during power-up, loss of either fuse or shutdown. Use a powered-off protected I2C isolator if needed. Keep wires short and avoid 5 V pull-ups. Use no external JTAG adapter on GPIO41/42 during this test.

| Pi physical pin | Heltec V3.2 | Function |
|---|---|---|
| 3 | J3 pin 8, GPIO41 | SDA |
| 5 | J3 pin 7, GPIO42 | SCL |
| 9 | J3 pin 1, GND | Shared reference |

Power F3 and F4 together. With the Pi as bus controller at 100 kHz, run the following [read](https://manpages.debian.org/testing/i2c-tools/i2ctransfer.8.en.html) twice.

```sh
sudo i2ctransfer -y 1 r4@0x32
```

Expected response format is `0x55 0x32 <counter> <recent>`. The third byte increments on each request and wraps after 255. The fourth byte is 1 when GPS frames are recent or 0 otherwise. If the device fails to reply, check power, the selected board, the I2C service and wiring with power removed. If the last byte stays zero, check the GPS plug, baud rate and crossed TX/RX. Treat a stale or malformed response as a failed test. This diagnostic has no control packet handler.

## 4. Verify link hardware separately

- **LTE.** With power removed, fit the SIM and the correctly matched [MAIN and AUX leads](https://www.waveshare.com/product/accessories/adapters-cables-antennas/antennas/4g-3g-2g-lpwa-external-antenna.htm). Leave GNSS unused. Check actual B-board socket type and cable reach before ordering. Run `lsusb` after boot. Follow the [modem guide](https://www.waveshare.com/wiki/SIM7600G-H_4G_HAT_%28B%29) for the detected USB mode. Enter the carrier’s APN, meaning its mobile network access point name. Test outbound connectivity with Wi-Fi disabled. Keep future control traffic private and authenticated.
- **Nearby Wi-Fi.** Set the WLAN country, then use a [password-protected Pi access point](https://www.raspberrypi.com/documentation/computers/configuration.html) on 2.4 GHz. Join from a laptop with LTE disabled. Check the Pi address using `ip -br address` and test local access. Record throughput and interruptions under load.
- **LoRa.** The bench sketch leaves RF transmission off. A second compatible shore radio, authorized operating profile and matching firmware are outstanding. See [radio constraints](DECISIONS.md). Test with the Pi powered down only after isolating the I2C bus safely. Measure packet age, loss, worst-case latency and coexistence with all other links. Never assume control transfers automatically.

## 5. Before any motion

Confirm the exact MG90S accepts the measured supply and signal levels. Test it separately with a rated servo tester, horn disconnected first, then restricted travel and a limited load. Stop on binding, chatter, heat or supply droop. Check rudder demand before relying on it. Verify the 775 winding and the actual [IBT-2 header](https://mechanics.ju.se/Mechatronics/BTS7960.html). Keep F1 out until a safe controller and an independent cutoff are available.

Motion software must start disarmed, accept one authenticated source at a time, reject duplicate or stale packets, and implement a local deadline independent of Pi or radio delays. Verify that timeout or reset drops both PWM signals and both enables. Require neutral and an explicit rearm after any loss. Check a safe steering state and verify a physical cutoff under supervision. Perform unpowered leak tests with dummy electronics before considering a tethered water test. Do not publish credentials, SIM details or location logs.
