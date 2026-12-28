# USV Platform · v1

**First electronics baseline** · Hong Kong bench prototype · Design snapshot 27 December 2026

This unmanned surface vessel is intended to carry future flood-survey payloads. This snapshot covers the **platform electronics** in Fusion groups 04 and 05. The current milestone is a mechanically checked design with a proposed wiring plan. **The boat has not passed powered or on-water tests.**

[Wiring and setup PDF](Wiring-and-setup.pdf) · [Bill of materials](BOM.md) · [Decision log](DECISIONS.md) · [Assembly views](MECHANICAL.md) · [Setup and tests](SETUP.md)

![The two electronics trays in the aft compartment with the drive motor between them](views/Installed.png)

*Looking down into the aft compartment. The left tray carries the communications stack and power electronics. The right tray holds the controller, direct radio and GPS over the battery.*

## Where the project stands

| Area | Recorded v1 state |
|---|---|
| Mechanical | Flat communications deck, revised controller tray, screw-down RP1 keeper and two removable battery stops. M2/M3 screws thread into printed pilots. Static checks found no electronics clashes. [Fit limits and exceptions](MECHANICAL.md#evidence-and-limits) |
| Power | Existing roughly 18 V pack, IBT-2 bridge and XL4015 steering supply retained. Separate 5 V supplies serve the controller and Pi. Fuses, switch, wire sizes and actual servo voltage need final ratings. |
| Control | The existing ESP32 drives a four-channel 5 V buffer. Two direction signals stay separate. One enable signal drives both bridge enables. The fourth channel controls the steering servo. |
| Navigation | The cased Holybro Micro M9N stays connected to the ESP32. Position should remain available without the Pi. Verify the installation under motor and radio load. |
| Communications | LTE is primary. Wi-Fi and a direct handset link serve different off-grid needs. No carrier, SIM plan or handset purchase is confirmed. |
| Payload | No camera or environmental sensor package is installed. Future video sets an uplink test target only. |
| Readiness | No controller firmware, Pi service, operator application, automatic handover, waterproof enclosure or verified field range is included. |

## How commands and telemetry travel

| Operator path | On the boat | Intended use |
|---|---|---|
| Internet-connected laptop | LTE SIM → Waveshare SIM7600G-H 4G HAT (B) → Pi Zero 2 W → ESP32 | Primary remote control and higher-rate telemetry within coverage |
| Nearby laptop | Pi 2.4 GHz hotspot → ESP32 | High-rate local data when mobile service is unavailable |
| RadioMaster Pocket ELRS 2.4 GHz | RP1 V2 → ESP32, independently of the Pi | Direct control with small return reports such as position, speed and link quality |

The Pi and ESP32 share a short I²C connection. The receiver and GPS use separate serial ports. Each path requires software and a deliberate choice of control source. Wi-Fi and ExpressLRS share the 2.4 GHz band. Test both under load.

## Build and check

1. **Identify the parts.** Read the [41-line BOM](BOM.md) or use the [CSV with Taobao searches](BOM.csv). Quantities include retained parts and kit items. The HAT (B) connector evidence is under N05. Check actual board revision and cable reach before ordering.
2. **Check fit.** Use the [six Fusion views, clearances and print notes](MECHANICAL.md). Verify battery wrap, board spacing, screw depth, cable bends, antenna mounts and access. The [CAD manifest](CAD-manifest.csv) identifies the separate design and print exports.
3. **Wire with power off.** Start with the [six-page illustrated guide](Wiring-and-setup.pdf). Mark a copy of the [62-row checklist](Wiring.csv). Keep the propeller off and the motor branch fuse out during logic tests.
4. **Bring up the links.** Follow the [setup notes](SETUP.md) and record results in a working copy of the [test log](Test-log.csv). Only V00 has CAD evidence. Every physical test is pending.

## Handoff to the next thread

Repository **v1** corresponds to **USV_Platform_V3**, ending at timeline group **V3 20**. The two numbering systems are independent. The [decision log](DECISIONS.md) explains what changed and why. The authoritative electronics configuration for this snapshot is the final flat deck. Earlier standalone sheets contain an outdated LTE cable selection.

For the next iteration, start from this folder and compare the active design to the manifest and last timeline group. Record decisions actually adopted, carry forward unresolved measurements and capture new evidence under the next version folder. Preserve this baseline so the change is easy to trace.

**Collect these measurements first** — pack label and full voltage, servo model and current, motor ratings, actual radio and modem revisions, Pi stack height, antenna lead routes and rail voltages under simultaneous load.
