# Mounts, assembly and fit

[Overview](README.md) · [Changed STEP parts](cad/) · [Print meshes](print/) · [CAD manifest](CAD-manifest.csv)

![Both mounts in the actual stern, bow up, LTE reference whips hidden](views/installed.png)

## What to print

Use millimetres at 100% scale. Orient the large flat underside on the bed where possible. The design uses Y as the vertical axis. Inspect bridging and supports inside the lower carrier, trial-fit screws in matching scrap, and remove any support residue from the tapered feet. Nominal printed pilot diameters are 1.7 mm for M2 and 2.5 mm for M3. Verify after printing.

| Mesh | Copies | Width × length × height, mm |
|---|---:|---:|
| [04 power carrier](print/04-Power-carrier.stl) | 1 | 59.3 × 100 × 83.9 |
| [04 gateway deck](print/04-Gateway-deck.stl) | 1 | 59.3 × 100 × 13 |
| [05 controller deck](print/05-Controller-deck.stl) | 1 | 48 × 126 × 29 |
| [05 GPS clamp](print/05-GPS-clamp-x2.stl) | 2 | 10.85 × 13.8 × 3 each |

The clamp STEP contains the pair. The STL contains one clamp. Rotate the second print 180° in the mounting plane. Reuse the v1 battery cradle, both end stops and four modem sleeves if they fit. The part exports are in component coordinates. For assembly placement, the 05 controller deck has a +6 mm X offset in the Fusion occurrence. The assembled STEP exports in the local bundle already apply placement.

![Orange carriers with the electronics removed and the two M9N clamps visible](views/empty.png)

## Hull interface

Fusion groups 01–03 were made visible for inspection and hidden during the edits. The new left lower carrier copies the original solid below the former XL4015 station. Only the two obsolete pilots and the four new bosses/pilots change that carrier. The right battery cradle was left intact. Both tapered seats drop vertically along negative Y. The sharpest fit risk is print error in the small nominal gap.

| Hull coordinates, mm | Left 04 | Right 05 |
|---|---|---|
| Mouth outline X | 33 to 92.3 | -92 to -44 |
| Mouth outline Z | 56 to 156 | 31 to 159 |
| Floor Y / corner radius at mouth | 26.5 / 5.5 | 29.5 / 2 |
| Retention hole centres (X, Z) | (55, 79.5), (75.5, 126.5) | (-68.5, 64), (-68.5, 136) |

Both pockets are 2.7 mm deep. The foot narrows 0.6 mm per edge toward its sole. The plan gap is 0.18 mm per side. The 3.4 mm base holes align with the 2.5 mm hull pilots, 5 mm deep. Use the actual seated thickness to choose each retention screw. Check access before stacking electronics. Do not drive through the hull or let a fastener touch the pack. Try both empty parts first. Stop if they rock, bind or need force.

## 04 · Power, LTE and Wi-Fi

![Two installed Pololu modules below the IBT-2, steering at left and logic at right](views/paired.png)

1. With the bow up as shown, the outer board on the left is F2 steering. The board nearer the central motor is F3 logic. Both solder rows point aft. Label both harnesses before covering them. The two boards sit on 3.6 mm pillars at X 76.8 and 48.5 mm board centres, Z 79.5 mm. Each uses the vendor diagonal hole offsets of ±6.731 and ∓8.001 mm from centre and two M2 × 6 screws.
2. Keep the three original M3 × 6 screws for the IBT-2. Leave its terminal and heat sink accessible. The old XL4015 screws are gone. Route the control leads separately from the twisted motor pair. Cover any exposed solder. The opening under the lower pair is intentional.
3. Fit F4 and the buffer with two M2 × 6 screws each. The upper deck now has one regulator footprint and smooth wire openings. On the buffer’s 8 × 12 isolated pads, keep the v1 layout. From the component side with notch up, place DIP pin 1 at column 3, row 3. The other pin row is column 6. Clearance holes are at (2, 2) and (7, 11). Trim tails below the 3 mm stand-off height and insulate the screw heads.
4. Seat the HAT below the Pi. Connect SIM, MAIN and AUX first. Check the 58 × 23 mm pattern, nominal 8 mm sleeves and spring contacts before tightening four M2 × 18 screws. Test USB enumeration. Use four M3 × 12 screws for the deck. The tall LTE antenna bodies are layout references only.

## 05 · Heltec and Micro M9N

1. Use a dummy 106 × 34 × 32 mm pack for the first fit. Check the real wrap and lead exit before using both original end stops. Fasten the deck to the cradle with four M3 × 12 screws **before** fitting the socket carrier. To reach these screws later, remove the socket carrier first.
2. Cut a 1.6 mm isolated-pad FR4 board with 16 columns and 24 rows on 2.54 mm pitch. Nominal outline is 40.64 × 60.96 mm. With the component side up and the bow at the top, number columns from the left and rows from the top, starting at 1. Drill about 2.36 mm clearance at (2, 2), (15, 2), (2, 23), (15, 23). This makes a 33.02 × 53.34 mm centre pattern. Clear copper and keep screw heads away from live pads.
3. Solder two 18-way female headers on columns 4 and 13, rows 4–21. Their centres are 22.86 mm apart. Fit matching straight male headers under the Heltec. Use four M2 × 6 screws in the deck’s 8 mm pillars. Check underside pins, lead exits and spacing with the actual 8.5 mm sockets. Provide strain relief and verify retention under vibration. Avoid pressure on the display.
4. Insert the Heltec screen up with USB-C toward the bow. Attach its matched antenna with power disconnected. Secure the cable independently, keeping the radiating section away from the GPS, Pi, motor and LTE whips. The [Heltec drawing](https://resource.heltec.cn/download/WiFi_LoRa_32_V3/datasheet/HTIT-WB32LA_V3.2.pdf) and [STEP reference](https://resource.heltec.cn/download/3D/WiFi%20LoRa%2032%20V3(1).STEP) informed a simplified fit model. The STEP carries a different internal revision label, so verify header pitch, projection and cable access on the purchased V3.2.
5. Keep the cased M9N patch up and the JST-GH outlet aft. The new open saddle keeps the original height and has 0.4 mm nominal end and side gaps. Position one toe clamp on each case edge with an M3 × 10 screw. Check for rotation and rubbing. Tighten by hand without bending the case or covering the patch. The old GPS bridge, USB tunnel, ESP32 holes, RP1 pocket, side groove, pilots and keeper are absent.

![Open GPS saddle and exposed plug with two short edge clamps](views/GPS.png)

## Evidence and limits

- The full pre-edit model showed 275 bodies plus six sketches and three construction planes. Final Fusion model has 299 solid bodies. No warning or error was reported in either new timeline group. The old suppressed layout stays suppressed.
- Screened 41,510 body pairs involving 04 or 05, including hidden components. Compared different occurrences plus internal pairs for the new card, controller and clamps. With at least 0.0005 mm bounding-box overlap per axis, 546 pairs went to solid intersection. **Zero overlaps above 0.0001 mm³ and zero failed booleans.** This excludes internal detail of unchanged vendor assemblies and the existing bow/placeholder issue in [v1](../v1/MECHANICAL.md).
- The two feet contact their seat floors. At each lift of 0.2, 2, 4, 7, 12, 18, 25, 35, 50, 70, 95 and 115 mm, each base cleared the stern. Full rounded plan envelopes above Y 29.2 and 32.2 also cleared the stern. Above Y 56 the minimum envelope gaps were 1.7 mm left and 2.0 mm right. This checks the stern opening with detachable antennas and cables out of the path.
- Minimum modelled distances include 10.52 mm between lower boards, 16.13 mm from each to the upper deck, 1.68 mm from F4 to the HAT and 16.52 mm between Heltec and GPS. A 14 × 11 × 28.47 mm USB-C service box pointing forward cleared modeled solids. Try the real plug and bends.
- All four binary STL meshes had positive signed volume and opposite, paired triangle edges with vertices rounded to 0.000001 mm. Real print tolerances, lead bend radii, RF separation, switch and fuse placement, cooling, water ingress, screw engagement and shock retention still need hardware tests.
