# v1 · Assembly and fit

[Overview](README.md) · [Parts and screw totals](BOM.md) · [Wiring guide](Wiring-and-setup.pdf)

![Both tray assemblies removed from the hull, communications on the left and controller on the right](views/Both-trays.png)

## Find the design

- Fusion document **USV_Platform_V3**. Group **04 Left electronics** carries the power hardware and gateway. Group **05 Right electronics** carries the battery, controller, radio and GPS.
- Groups 01, 02 and 03 hold the hull and interlock, module placeholders, and propulsion and steering. Show them to check context. The two antenna references can be hidden in the working view. Named views 09 to 11 adjust the viewing angle.
- The last relevant history group is **V3 20 | Flat communications deck, no optical assembly**. Intermediate features include superseded geometry. Inspect the end of the timeline.
- Fusion reported a local save with no pending changes while offline. Cloud synchronization was unconfirmed. The editable design and print files are separate from this public documentation. Match a local copy with [the file manifest](CAD-manifest.csv). The hashes identify a particular export, so re-exporting can produce different bytes.

## 04 · Power and communications

![Side view of the Pi above the blue modem, both Pololu boards and the buffer on the flat deck](views/Pi-ports.png)

1. Disconnect the battery. Attach the IBT-2 with three M3 × 6 screws and the XL4015 with two M3 × 6. Label the lower wires before covering them. Check clearance to the heatsink and motor terminals.
2. On the flat upper tray, use two M2 × 6 screws for each Pololu board and two for the buffer board. Keep plated pads clear of screw heads. Only the printed pilots should take a thread.
3. Fit the SIM, MAIN and AUX leads before stacking. Place the HAT below the Pi with its spring pins up. Check that the Pi’s underside 5 V, ground and USB data pads meet the intended pins. Keep its USB data port free. Verify actual Zero 2 W compatibility and USB detection before final tightening.
4. The mounting pattern is 58 × 23 mm. Four M2 × 18 screws pass through the boards and sleeves. The model assumes an 8 mm gap and about 7 mm of engagement in 8.5 mm deep plastic pilots. Check supplied spacers, compression and actual screw length. Stop if the PCB bows or a screw bottoms out.
5. Fit the upper tray using four M3 × 12 screws. Verify that both boards and the PWR IN plug can be serviced. Use the measured cable path, including bend clearance.

### Buffer board

Use isolated pads and read from the **component side**, with the chip notch at the top. The 8-column by 12-row grid has 2.54 mm pitch. Number from 1 at the top left. Open clearance holes near 2.25 mm at (column 2, row 2) and (7, 11). Pin 1 goes at (3, 3). Pins 1 to 7 run down column 3. Pins 14 to 8 run down column 6. The solder-side view is mirrored. Trim tails to less than 3 mm below the board and verify that nothing touches the tray or screws.

## 05 · Control and battery

| End stops on the pack | Receiver keeper and exposed pads |
|---|---|
| ![Two printed stops over the battery ends](views/Battery-stops.png) | ![The receiver held under a small keeper](views/RP1-keeper.png) |

1. Check the wrapped pack against the 106 × 34 × 32 mm reference. Allow for the lead exit. Modelled gaps are 0.45 mm on each side, 0.6 mm at each end and 0.9 mm above. Keep the pack disconnected. Never force, pierce or squeeze the cells.
2. Place a stop at each end, taller walls facing out. Keep leads clear of the tray and fasteners. The controller tray holds the stops in place with four M3 × 12 screws.
3. Secure the ESP32 opposite its USB connector with two M2 × 6 screws. Use two more M2 × 6 for the RP1 keeper. Confirm access to the serial pads and U.FL socket. Try the actual USB plug through the tunnel.
4. Face the M9N patch skyward under its frame, held with two M3 × 10 screws. Keep metal clear above the patch. Verify fix quality with the complete cover fitted.

## Antenna layout

![Full boat with schematic LTE antenna positions and the two forward placeholders](views/Full-USV.png)

The two tall references are **170 mm LTE whips**. The simplified SMA centres are 85 mm apart in the model. This is a layout dimension only. Confirm the panel thickness, nut access, thread, sealing washer, hinge clearance and actual cable reach before drilling. The default 100 mm pigtail can leave little slack on the longer run. Support each connector at the enclosure so the tiny HAT socket sees no pull.

The RP1 uses **one 2.4 GHz T dipole** on its own lead. Keep the radiating section straight, clear of metal and separated from the Pi, motor and LTE leads. Match the orientation to the handset antenna during tests. A dry non-metallic cover is possible if range tests pass. Neither the Pi’s Wi-Fi antenna nor the M9N patch needs a separate deck jack. No sealed antenna mount has been designed or tested.

## Print references

Use millimetres at 100% scale. Print one of each tray and keeper, two stops and four sleeves if the supplied hardware does not fit. Check the sleeves first. Test nominal Ø1.7 mm M2 and Ø2.5 mm M3 pilots in matching scrap material. Turn small button-head screws by hand and stop if the plastic splits. The pilot sizes apply to printed plastic only.

| Print reference | Qty | Envelope in mm |
|---|---:|---|
| 04 flat upper tray | 1 | 59.3 × 100 × 13 |
| 04 sleeve | 4 | Ø4.9 × 8, check height |
| 05 controller tray | 1 | 48 × 126 × 29 |
| 05 battery stop | 2 | 38 × 41.8 × 22 |
| 05 RP1 keeper | 1 | 15.5 × 22 × 2.3 |

## Evidence and limits

The saved snapshot had **275 solid bodies**. The static check considered 33,673 pairs in different occurrences involving group 04 or 05. It tested 465 candidate overlaps as solids and found zero intersections above 0.0001 mm³. The bounding-box screen required at least 0.0005 mm of overlap on each axis. No comparison errors were recorded. The five exported print meshes passed the closed-mesh check.

| Selected surfaces | Recorded gap |
|---|---:|
| Left upper tray to left module placeholder | 26.3 mm |
| Left upper tray to bow | 16.0 mm |
| Battery cradle to motor mount | 16.0 mm |
| RP1 keeper to stern | 8.5 mm |
| RP1 T reference to stern | 2.4 mm |

The two existing forward placeholders each intersect the bow by 14.4 mm³. They were outside this change and remain untouched. Check this independently before making the survey module.

The [logic](https://www.pololu.com/product/2858/resources) and [gateway](https://www.pololu.com/product/2851/resources) boards use vendor STEP geometry. The [Pi drawing](https://datasheets.raspberrypi.com/rpizero2/raspberry-pi-zero-2-w-mechanical-drawing.pdf) and [modem drawing](https://www.waveshare.net/photo/accBoard/SIM7600G-H-4G-HAT-B/SIM7600G-H-4G-HAT-B-details-size.jpg) informed simplified models. Earlier references represent retained components. The buffer, socket positions, antenna shapes and spring travel are approximate. Solid checks exclude wire bends, fuse holders, switch, distribution, water seals, thread formation, tolerances, vibration, heat and moving clearances.
