# v1 · Bench setup and verification

[Illustrated guide](Wiring-and-setup.pdf) · [Wire by wire](Wiring.csv) · [Record results](Test-log.csv) · [Parts](BOM.md)

**Starting condition** — Dry bench, motor secured, propeller removed, pack and USB unplugged, main switch off, all fuses out. The exact battery, servo and motor ratings are unknown. This is a wiring and software plan. There is no working control program or automatic handover in v1.

## 1. Identify the hardware before powering it

Use the [assembly notes](MECHANICAL.md) and compare every printed label with the [BOM](BOM.csv). Record actual models, board revisions, measurements and any differences. Ask a qualified supervisor to review high-current work.

| Check | Required evidence before connecting a load |
|---|---|
| Battery | Chemistry, compatible charger, protection and current limits, maximum charged voltage, polarity and wrapped size |
| 775 motor and bridge | Motor voltage range, operating and stall data, current limit and cooling of the actual IBT-2 board. A chip headline rating does not size the system. |
| Steering | Servo voltage range, peak or stall current, connector order, allowable pulse range, 5 V control input compatibility and mechanical endpoints |
| Protection | Wire size, length and insulation, connector ratings, main and branch fuse ratings, DC switch and fault interrupt capacity. Account for inrush and the smallest conductor on each run, including converter outputs. |
| Logic and gateway | Correct ESP32 5 V input, current available from each converter at full pack voltage, wire drop at peak load and thermal margin in the enclosure |

See [Blue Sea circuit protection](https://www.bluesea.com/support/articles/95/Choosing_Circuit_Protection), [Pololu servo current](https://www.pololu.com/blog/16/electrical-characteristics-of-servos-and-introduction-to-the-servo-control-interface) and [motor noise guidance](https://www.pololu.com/docs/0J15/9). Do not deliberately jam the motor or servo to estimate current.

## 2. Work through the checklist

Use the **Checked** column on a working copy of [Wiring.csv](Wiring.csv). Wire IDs refer to checklist rows. They include passive parts and intentional open connections. Read the board labels before using any pin number.

| IDs | Work | Verification |
|---|---|---|
| W01–W12 | Unpowered distribution harness | Pack positive → F0 close to pack → S1 cutoff → four fused feeds. F1 motor, F2 steering, F3 logic, F4 network. Each load has its own return to common negative. |
| W13–W23 | Logic supply | D24V22F5 VOUT feeds only the logic loads. IBT-2 VCC is logic 5 V. IBT-2 B+ is the motor branch. Leave regulator EN and PG open. |
| W24–W26 | Gateway | D24V50F5 feeds Pi PWR IN through a rated lead. No second power source. The modem has a separate 2 A limit on its 5 V spring contact. |
| W27–W30 | SIM and antennas | Power off before fitting. One LTE whip on MAIN, one on AUX. Leave GNSS vacant. Fit the supplied T antenna to the RP1. |
| W31–W38 | Data | TX to RX for each serial pair. Join like names for the I²C bus. Use 3.3 V signal levels. |
| W39–W56 | Buffer U1 | Check every resistor and the 100 nF capacitor. Pin 8 has continuity to both enable inputs and no hard connection to the 5 V rail. |
| W57–W62 | Actuators | Leave servo unplugged until voltage and signal are confirmed. Keep F1 out. Fit a nonpolar motor capacitor if absent. Leave R_IS and L_IS open. |

**Before plugging in the boards**, check polarity, common ground, intended continuity and absence of shorts. The regulator positive outputs must remain separate. Under supervision, use a current-limited supply within the input ratings. Test each converter with loads disconnected. Measure across its output and ground using the meter on DC volts. Never put a meter in current mode across a supply. Set the XL4015 to the actual servo rating. Switch off between changes.

Add logic loads gradually. Verify 4.7–5.2 V at the M9N and 5 V nominal on both regulated rails under load. Disconnect external power and attached signal paths before USB programming if the board could be back-powered. Measure before reconnecting. Do not assume the Pi can be powered off safely while its I²C wires remain connected. If either unpowered board is being energised through a signal line, stop and fix that before a Pi-off trial.

## 3. Configure the interfaces

| Path | Physical connection | Proposed software setting |
|---|---|---|
| [Micro M9N](https://docs.holybro.com/gps-and-rtk-system/m8n-m9n-m10-gps/micro-m10-m9n-gps/pinout) → ESP32 | TX blue → GPIO16, RX white ← GPIO17. Insulate yellow and green individually. | UART2 at 115200, 8 data bits, no parity, 1 stop bit. Check the actual receiver configuration. Read fix validity, age and accuracy. |
| [RP1 V2](https://www.expresslrs.org/quick-start/receivers/wiring-up/) ↔ ESP32 | TX → GPIO18, RX ← GPIO19 | Remap UART1 in firmware. Use full-duplex CRSF at [420000 baud](https://www.expresslrs.org/quick-start/webui/), 8N1. |
| Pi ↔ ESP32 | Physical 3 (SDA) ↔ GPIO21, 5 (SCL) ↔ GPIO22, 9 (GND) ↔ GND | Pi controller, ESP32 target, 7-bit address `0x32` at 100 kHz. Both endpoints need the same message format. Use short wires and no 5 V pull-ups. |
| ESP32 → [U1](https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf) | 25 → 2/3 → RPWM, 26 → 5/6 → LPWM, 27 → 9/8 → both enables, 33 → 12/11 → servo | Each pair is input/output. Hold bridge enable low at boot. Command one PWM direction at a time. Disable and wait for a stop before reversing. |

`GPIO` means the numbered signal label. A Pi header number counts the physical holes. `TX` sends, `RX` receives. `SDA` carries data and `SCL` carries the clock. `PWM` uses timed pulses. The steering pulse range must come from the actual servo. Check the [Pi header](https://pip-assets.raspberrypi.com/categories/584-raspberry-pi-zero-2-w/documents/RP-008360-DS-1-raspberry-pi-zero-2-w-reduced-schematics.pdf) and [ESP32 I²C notes](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/i2c.html).

## 4. Bring up the three links separately

### A. Handset and RP1

1. Use the 2.4 GHz ELRS version of the Pocket. Confirm a compatible regional configuration and [matching ExpressLRS major versions](https://www.expresslrs.org/quick-start/receivers/firmware-version/). Verify local equipment and operating conditions before transmitting.
2. With the RP1 antenna connected, power the receiver from the logic rail. Follow the [ExpressLRS setup](https://www.expresslrs.org/quick-start/pre-1stflight/) for the actual firmware. Use one private binding phrase on both ends. Check that the receiver connects. A paired receiver alone cannot steer the boat.
3. After installing the controller software, verify live stick values with drive power removed. Check the GPS outside with a clear sky view. Discover telemetry sensors on the handset and confirm the timestamp or displayed position actually changes. A 50 Hz setting with 1:4 telemetry is a trial point if supported. Measure [return bandwidth](https://www.expresslrs.org/info/telem-bandwidth/) and data age.

### B. Nearby Wi-Fi

1. Write Raspberry Pi OS Lite with [Raspberry Pi Imager](https://www.raspberrypi.com/software/). Set a unique user account, Wi-Fi country HK and a hostname you recognise. Use a local console for wireless changes so a lost connection does not lock you out.
2. Use `sudo raspi-config` to enable I²C. Confirm the bus is available. From the Pi console check `nmcli device status`. On Raspberry Pi OS using NetworkManager, `sudo nmtui` opens the menu for editing connections. Select a Wi-Fi access point profile, a unique name and a strong WPA2 or stronger password. Activate it on the Pi’s Wi-Fi interface. Follow the [Pi configuration guide](https://www.raspberrypi.com/documentation/computers/configuration.html) for your OS release.
3. Test without mobile service. Join the hotspot from shore and use `ip -br address` on the Pi to find its local Wi-Fi address. Confirm a local connection from the laptop. Internet access is unnecessary for this test. Check that the hotspot does not unintentionally share a paid data plan.

### C. LTE in Hong Kong

1. Check [OFCA bands](https://www.ofca.gov.hk/en/consumer_focus/guide/general/frequency/index.html) and [SIM registration](https://www.ofca.gov.hk/simreg/en/). [csl/HKT](https://www.hkcsl.com/en/performance-target-hkt/) advertises LTE at 1800 and 2600 MHz. Confirm that the chosen data plan allows modem use and obtain its APN. No carrier or plan is committed.
2. With power off, insert the SIM and seat the antenna leads. Boot from the Pi supply only. Look for the USB hub and modem with `lsusb`. If missing, shut down and inspect spring alignment, Zero 2 W USB host operation and voltage drop. See [Waveshare’s USB instructions](https://www.waveshare.com/wiki/SIM7600G-H_4G_HAT_%28B%29). Set the operator APN using the procedure for the modem’s USB mode.
3. Confirm outbound data through LTE with Wi-Fi disconnected. Use a managed private connection such as [Tailscale](https://tailscale.com/docs/install/linux) between the Pi and the shore laptop. Authorise only intended peers. Bring the laptop online through a different network. Verify private reachability. Keep control services off the public internet.
4. Use a synthetic 1.5 Mb/s upload to simulate a future payload. This is about 0.68 GB per hour before overhead. A sustained 3 Mb/s uplink is a planning target with margin. Measure loss, command delay and data age under load. No range or stream quality is guaranteed.

Check the [Hong Kong 2.4 GHz equipment specification](https://www.ofca.gov.hk/filemanager/ofca/en/content_401/hkca1039.pdf) and applicable authorisations for the actual radio, antenna, settings and test site. An available firmware power setting alone does not establish permission.

## 5. Software and acceptance work still open

- **ESP32** — Decode valid CRSF commands and fresh UBX position reports. Return selected GPS and speed frames to the handset. Report full coordinates, time, accuracy, link state and active source to the Pi. Keep radio processing independent of Pi and bus timeouts.
- **Pi and operator** — Define a versioned packet format with units, timestamps and sequence numbers. Implement a private operator view and authenticated control. Poll the ESP32 and handle missing or stale replies. Configure and verify telemetry output on both endpoints.
- **Control authority** — Boot disarmed, accept only one active command source, prioritise a deliberate stop, reject stale or repeated commands and enforce a local watchdog. Choose and document a command timeout based on actual stopping needs before testing. A lost or invalid source must drop both enables and both PWM outputs. Restoring a link must require neutral and deliberate rearming.
- **Supervised tests** — Record [V01 through V16](Test-log.csv) in order. Verify the actual pin levels during resets and outages before fitting F1. Repeat loaded Wi-Fi tests with the handset active. Monitor heat, supply dips and GPS dropouts. Conduct an unpowered leak check with dummy contents before any calm-water tether test. Plan safe recovery.

Keep passwords, binding phrases, SIM identifiers, private keys and precise location traces outside this public repository. Record only sanitised test results.
