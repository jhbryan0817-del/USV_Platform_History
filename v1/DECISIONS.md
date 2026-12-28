# v1 · Changes and engineering decisions

**Scope** — Flood-response USV, base platform electronics, first history snapshot. The design file was already named `USV_Platform_V3`. Its V3 timeline numbers are independent of this repository’s v1, v2, … sequence. Hong Kong is the initial test area.

The platform has to remain controllable as network conditions change and provide position and time for future payload data. The survey payload, camera, hull, interlocks, propulsion hardware and steering linkage are outside this electronics revision.

## Changes from the incoming Fusion assembly

| Area | Starting point | Recorded v1 state | Why |
|---|---|---|---|
| 04 lower | IBT-2 and XL4015 in the lower carrier | Both stay in place | Preserve the motor wiring interface and adjustable servo voltage. The actual servo specifications still need checking. |
| 04 upper | A 5 V logic regulator and RP1 occupied this space | Flat deck holds two Pololu boards, a four-channel buffer and a Pi over a USB modem | Keep the communication stack compact, retain access to the power connector and separate the networking supply from the controller supply. |
| 05 tray | ESP32 and Micro M9N over the battery | Add an RP1 seat, removable keeper and cable access. Retain the ESP32, GPS and its frame | Put the direct radio next to the controller. Leave the receiver pads and antenna socket accessible for service. |
| 05 cradle | Existing pack and cradle | The tray captures two lift-out end stops | Limit pack movement without a strap or a screw through the cells. Actual wrapped dimensions determine fit. |
| Optical hardware | An intermediate design explored a forward camera | The final deck has no camera, upright, ribbon or four associated screws | Video describes a future bandwidth requirement. There is no imaging payload in v1. |

## Communications

1. **LTE where available.** The [Pi Zero 2 W](https://www.raspberrypi.com/products/raspberry-pi-zero-2-w/) hosts the network application. The [Waveshare SIM7600G-H 4G HAT (B)](https://www.waveshare.com/sim7600g-h-4g-hat-b.htm) adds multi-band LTE Cat 4 using USB spring contacts. This combination can carry larger payloads than the direct radio. The B board fits the small deck. The regional SIM, modem approval, uplink and latency need site tests.
2. **Nearby without a carrier.** A shore laptop can join a private 2.4 GHz hotspot on the Pi. This reuses the onboard Wi-Fi for high-rate local traffic. It depends on the Pi remaining powered. LTE loss alone does not move the operator onto this link.
3. **Direct radio.** The [RP1 V2](https://radiomasterrc.com/products/rp1-expresslrs-2-4ghz-nano-receiver) connects directly to an ESP32 serial port. A compatible ExpressLRS handset can command the boat without internet. Return data is limited to essentials such as position, speed and link quality. The controller must produce the GPS telemetry. Range and coexistence with nearby 2.4 GHz Wi-Fi remain unmeasured.
4. **Independent position source.** Keep the [cased Holybro Micro M9N](https://holybro.com/products/micro-m9n-gps). Its specified 1.5 m CEP is a median horizontal error statistic under supplier conditions. Keeping the same receiver preserves the reference accuracy and avoids losing GPS when the Pi reboots. Leave the HAT GNSS socket empty. The M9N compass leads are unused.

## Control and power

- The ESP32 owns motor and steering outputs. The Pi requests changes. A local controller can hold the motor disabled during a network boot or outage. This depends on software, valid electrical levels and verified behaviour when one supply is off.
- The pack feeds four separately fused branches. The motor driver takes pack voltage. The adjustable XL4015 supplies the servo. The [D24V22F5](https://www.pololu.com/product/2858) supplies logic and the [D24V50F5](https://www.pololu.com/product/2851) supplies the Pi and modem. Separate outputs reduce coupling from servo surges and modem activity. A common battery and ground remain shared failure paths.
- The [SN74AHCT125N](https://www.ti.com/product/SN74AHCT125/part-details/SN74AHCT125N) accepts 3.3 V logic with a 5 V supply. Four non-inverting channels drive RPWM, LPWM, the shared bridge enable and the servo signal. One 10 kΩ resistor per input holds the requested state low during controller reset. Confirm 5 V signal compatibility on the servo. The buffer does not regulate power or detect stale commands.
- M2 and M3 screws pass freely through board holes and form threads in the smaller plastic pilots. Removable trays expose the lower assemblies for service. Antenna positions are layout references. Cable strain relief, seals and mounting details are still open.

## Documentation correction

The earlier bench sheet specified an IPEX-1 lead for the modem. **Order IPEX-4 (MHF4) to SMA female** for the documented HAT (B) and external SMA antennas. Waveshare distinguishes the B model in its [antenna application examples](https://www.waveshare.com/product/accessories/adapters-cables-antennas/antennas/4g-3g-2g-lpwa-external-antenna.htm). Its [IPEX-4 lead](https://www.waveshare.com/sma-to-ipex-cable.htm) is about 100 mm. Verify both routes, slack and the actual connector revision before buying. The RP1 has its own U.FL connection. This correction affects procurement instructions only.

## Limits of this record

This is a CAD and wiring baseline. No radio range, runtime, thermal limit, waterproof rating or failover behaviour has been demonstrated. Hardware changes discussed after this baseline belong to a later revision only if adopted.
