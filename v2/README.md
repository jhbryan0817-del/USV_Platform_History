# USV platform · v2

**Electronics mounts and first bench checks** · 2 January 2027 · Hong Kong prototype

[Wiring guide (PDF)](Wiring-and-setup.pdf) · [Bill of materials](BOM.csv) · [Wire checklist](Wiring.csv) · [Print files](print/) · [STEP parts](cad/) · [Bench sketch](USV_Bench/)

![The redesigned orange carriers, with the Pi stack on the left and socketed Heltec and M9N on the right](views/mounts.png)

The base vessel supplies navigation, communications and motion control for future interchangeable payloads. This revision changes only the electronics in Fusion groups **04** and **05**. The hull, motor, steering linkage and forward module placeholders retain their v1 geometry.

**Verified in software.** The fitted CAD model passed the interference and insertion checks described in [Assembly and fit](MECHANICAL.md). The Arduino diagnostic compiled for the selected Heltec board. **No hardware, range or on-water test is recorded.** Do not fit the propeller or motor fuse for the diagnostic.

## What changed from [v1](../v1/README.md)

| Location | v2 hardware | Purpose |
|---|---|---|
| 04 lower, outside | F2 · Pololu D24V50F5 | Dedicated 5 V trial supply for the MG90S steering servo |
| 04 lower, motor side | F3 · same Pololu | Heltec, Micro M9N, buffer and IBT-2 logic |
| 04 upper | F4 · same Pololu, Pi Zero 2 W, SIM7600G-H HAT (B), buffer | Independent network supply, LTE first and nearby Wi-Fi |
| 05 upper | Socketed Heltec WiFi LoRa 32 V3.2, cased Holybro Micro M9N | Local control hardware, direct LoRa radio and position even when the Pi restarts |
| Shore | Laptop and a separate compatible LoRa endpoint | Required for the proposed low-rate off-grid path |

The XL4015, lower-current Pololu, 30-pin ESP32, RP1 receiver, keeper and T-antenna reference leave the active design. The three regulator outputs must remain separate. The original ExpressLRS handset will not pair directly with the new board. [Read the engineering decisions and source links](DECISIONS.md).

## Build order

1. Check the pack, board revisions and printed parts against [the fit notes](MECHANICAL.md). Test the cradle with a dummy pack first.
2. Use the [illustrated wiring guide](Wiring-and-setup.pdf) and mark the [59 connections](Wiring.csv). Fit the lower boards and label their wires before closing the upper deck.
3. Open the [no-motion test](USV_Bench/USV_Bench.ino) with [Frames.h](USV_Bench/Frames.h) in the same folder. Follow [the setup steps](SETUP.md). Record actual readings in [the test log](Test-log.csv).
4. Keep motion disabled until the driver, loaded power rails, local watchdog and deliberate rearming have passed separate supervised tests. This snapshot has no remote driving application, LoRa control firmware, automatic handover or waterproofing qualification.

## Find the saved design

Fusion document **USV_Platform_V3**, cloud version **5**, follows the v1 timeline through V3 20. Groups **V3 21** and **V3 22** contain the v2 edits. The saved view focuses on 04 and 05. Turn on 01, 02 and 03 for the installed context. The LTE whip references have a separate visibility switch.

This folder includes the changed orange parts as STEP and STL. The full editable vessel and two assembled STEP exports are in the separate design bundle. [File sizes and SHA-256 digests](CAD-manifest.csv) identify those exports and the public part files.
