# v1 · Electronics bill of materials

**One boat and one shore station.** Use the total quantity column to check what you have. Subtract parts included in kits and hardware already fitted. No purchase or live stock check is recorded. [Open the spreadsheet](BOM.csv) for searchable Chinese terms and supplier URLs.

**Before ordering** — Confirm the B variant of the modem, the real steering servo and motor ratings, and the pack label. Keep the original parts where a model number is unknown. The links on generic rows explain the specification. Confirm it against the item you have.

**N05 connector check** — In the Antenna block of Waveshare’s [HAT (B) V1 drawing](https://www.waveshare.net/w/upload/f/fe/SIM7600X_4G_HAT_%28B%29.pdf) and [V2 drawing](https://www.waveshare.net/w/upload/3/38/SIM7600X_4G_HAT_%28B%29_V2.pdf), Main1, DIV1 (AUX) and GNSS1 all use `BWIPX-4-001E`. The [connector maker’s datasheet](https://datasheet.lcsc.com/datasheet/pdf/56a40c26f6a46062c6deba5b5cb89639.pdf?productCode=C784401) identifies it as IPEX-4. The [Waveshare chart](https://www.waveshare.com/product/accessories/adapters-cables-antennas/antennas/4g-3g-2g-lpwa-external-antenna.htm) pairs IPEX-1 with the standard HAT and IPEX-4 with HAT (B). The earlier 15 cm IPEX-1 advice does not apply to these two B drawings. If the actual board or supplier says otherwise, hold N05 until the seller confirms the socket part number for that revision. Never force a plug.

Keep = reuse the installed part. Fit = check the total including kit contents. Size = select only after electrical measurements. Taobao links are searches. Match suffix, photos, connector and dimensions before paying.

## Network and antennas
| ID | Qty | Action | Exact part or requirement | What to check |
|---|---:|---|---|---|
| N01 | 1 | Add | [Raspberry Pi Zero 2 W](https://www.raspberrypi.com/products/raspberry-pi-zero-2-w/)<br>[Taobao](https://s.taobao.com/search?q=%E6%A0%91%E8%8E%93%E6%B4%BE+Zero+2+W+%E6%97%A0%E6%8E%92%E9%92%88) | Bare 40-hole footprint, 65 × 30 mm. Runs the network service and the 2.4 GHz hotspot. |
| N02 | 1 | Add | [Waveshare SIM7600G-H 4G HAT (B) #19485](https://www.waveshare.net/shop/SIM7600G-H-4G-HAT-B.htm)<br>[Taobao](https://s.taobao.com/search?q=%E5%BE%AE%E9%9B%AA+SIM7600G-H+4G+HAT+B+19485) | 65 × 32 mm USB hub version with Zero spring contacts, MAIN, AUX and GNSS. Confirm B suffix, socket type and carrier bands. |
| N03 | 1 | Select | [Hong Kong modem data SIM](https://www.hkcsl.com/en/performance-target-hkt) | Check SIM size on the B board. Obtain a registered plan that permits LTE modems, its APN and adequate upload allowance. csl/HKT is a candidate only. |
| N04 | 2 | Fit | [Waveshare #21121 LTE whip](https://www.waveshare.com/product/accessories/adapters-cables-antennas/antennas/4g-3g-2g-lpwa-external-antenna.htm)<br>[Taobao](https://s.taobao.com/search?q=%E5%BE%AE%E9%9B%AA+21121+4G+%E9%AB%98%E5%A2%9E%E7%9B%8A%E5%A4%A9%E7%BA%BF+SMA+%E5%86%85%E9%92%88) | 170 mm, 50 Ω, standard SMA inner pin, 698-960 and 1710-2690 MHz. One for MAIN, one for AUX. A bundled GPS antenna cannot replace either one. |
| N05 | 2 | Verify | [Waveshare #21120 SMA female to IPEX-4 (MHF4)](https://www.waveshare.com/sma-to-ipex-cable.htm)<br>[Taobao](https://s.taobao.com/search?q=%E5%BE%AE%E9%9B%AA+21120+SMA+%E6%AF%8D%E5%A4%B4+%E8%BD%AC+IPEX4+MHF4+10cm) | B V1/V2 sockets BWIPX-4-001E. Select IPEX4 10 cm per whip if revision and reach match. Measure both routes plus slack. If short, use the same ends on a longer 50 Ω lead. |
| N06 | 1 | Add | [SanDisk High Endurance 32 GB SDSQQNR-032G-GN6IA](https://www.sandisk.com/en-gb/products/memory-cards/microsd-cards/sandisk-high-endurance-uhs-i-microsd)<br>[Taobao](https://s.taobao.com/search?q=%E9%97%AA%E8%BF%AA+%E9%AB%98%E8%80%90%E4%B9%85+32G+SDSQQNR-032G) | microSD for Raspberry Pi OS Lite. Buy through a verified seller. |
| N07 | 1 | Fit | [Short micro-USB Type B male power lead](https://www.raspberrypi.com/products/raspberry-pi-zero-2-w/)<br>[Taobao](https://s.taobao.com/search?q=Micro+USB+B+%E5%85%AC%E5%A4%B4+%E7%BA%AF%E9%93%9C+%E7%9F%AD+%E4%BE%9B%E7%94%B5%E7%BA%BF) | Goes to Pi PWR IN. Verify actual current rating, polarity and voltage drop under load. |

## Control and position
| ID | Qty | Action | Exact part or requirement | What to check |
|---|---:|---|---|---|
| C01 | 1 | Keep | [ESP32-WROOM-32, 30-pin development board](https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32_datasheet_en.pdf)<br>[Taobao](https://s.taobao.com/search?q=ESP32+WROOM+32+%E5%BC%80%E5%8F%91%E6%9D%BF+30%E9%92%88+Micro+USB) | Existing micro-USB board, 28 × 54.5 mm, 22 × 48 mm mounting pitch. Check pin labels and the 5 V input. Link covers the module only. |
| C02 | 1 | Keep | [Holybro Micro M9N #12046](https://holybro.com/products/micro-m9n-gps?variant=42981481414845)<br>[Taobao](https://s.taobao.com/search?q=Holybro+Micro+M9N+12046+%E5%B8%A6%E5%A4%96%E5%A3%B3+IST8310) | With case, IST8310, 34 × 28 × 11 mm. Retain 6-pin JST-GH harness and built-in patch. Check variant on box. |
| C03 | 1 | Keep | [RadioMaster RP1 V2 ExpressLRS 2.4 GHz](https://radiomasterrc.com/products/rp1-expresslrs-2-4ghz-nano-receiver)<br>[Taobao](https://s.taobao.com/search?q=RadioMaster+RP1+V2+2.4G+ELRS+%E6%8E%A5%E6%94%B6%E6%9C%BA) | 13 × 11 × 3 mm. Serial CRSF receiver. Match regional settings and major firmware version to handset. |
| C04 | 1 | Kit | [RadioMaster 65 mm U.FL 2.4 GHz T antenna](https://radiomasterrc.com/products/ufl-2-4ghz-t-antenna-65mm-95mm-for-elrs-receivers)<br>[Taobao](https://s.taobao.com/search?q=RadioMaster+RP1+UFL+2.4G+T+%E5%A4%A9%E7%BA%BF+65mm) | Included with RP1 V2. Connect to its U.FL only. Verify lead reach and mounting clearance on the actual part. |
| U1 | 1 | Add | [Texas Instruments SN74AHCT125N](https://www.ti.com/product/SN74AHCT125/part-details/SN74AHCT125N)<br>[Taobao](https://s.taobao.com/search?q=SN74AHCT125N+DIP14+%E7%9B%B4%E6%8F%92) | Through-hole PDIP-14, 5 V supply, TTL-compatible inputs. Look for AHCT and the N package suffix. |
| U2 | 1 | Make | [Isolated-pad FR4 perfboard](https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf#page=4)<br>[Taobao](https://s.taobao.com/search?q=2.54mm+FR4+%E7%8B%AC%E7%AB%8B%E7%84%8A%E7%9B%98+%E6%B4%9E%E6%B4%9E%E6%9D%BF+1.6) | 2.54 mm pitch, 8 × 12 pads, 20.32 × 30.48 × 1.6 mm. Isolated holes require soldered links. |
| U3 | 4 | Add | [10 kΩ resistors](https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf#page=4)<br>[Taobao](https://s.taobao.com/search?q=10K+1%2F8W+%E7%9B%B4%E6%8F%92+%E7%94%B5%E9%98%BB) | Axial through-hole, 1/8 W or larger. One input pulldown on each of pins 2, 5, 9 and 12. |
| U4 | 2 | Fit | [100 nF ceramic capacitors](https://www.pololu.com/docs/0j15/9)<br>[Taobao](https://s.taobao.com/search?q=104+100nF+50V+%E9%99%B6%E7%93%B7%E7%94%B5%E5%AE%B9+%E7%9B%B4%E6%8F%92) | Nonpolar 0.1 µF, code 104, ≥50 V. One at U1 and one at the motor if absent. Verify motor transient rating. |

## Battery, power and motion
| ID | Qty | Action | Exact part or requirement | What to check |
|---|---:|---|---|---|
| P01 | 1 | Keep | Existing pack, about 18 V nominal | CAD envelope 106 × 34 × 32 mm. Check chemistry, exact model, full voltage, capacity, protection, current rating, connector and charger. No replacement specified. |
| P02 | 1 | Keep | [IBT-2 dual BTS7960 module](https://mechanics.ju.se/Mechatronics/BTS7960.html)<br>[Taobao](https://s.taobao.com/search?q=IBT-2+BTS7960+%E5%8F%8C%E9%A9%B1%E5%8A%A8+%E7%94%B5%E6%9C%BA%E6%A8%A1%E5%9D%97) | Existing motor bridge, approximately 50 × 50 mm board with underside heat sink. Match the control header, hole pattern and ratings. |
| P03 | 1 | Keep | [XL4015 adjustable step-down board](https://www.xlsemi.com/datasheet/XL4015-EN.pdf)<br>[Taobao](https://s.taobao.com/search?q=XL4015+%E5%8F%AF%E8%B0%83+%E9%99%8D%E5%8E%8B%E6%A8%A1%E5%9D%97+54+23) | Existing 54 × 23 mm servo supply. Link describes the chip. Verify board thermal capacity and set output to the servo specification. |
| P04 | 1 | Keep | [Pololu D24V22F5 #2858](https://www.pololu.com/product/2858)<br>[Taobao](https://s.taobao.com/search?q=Pololu+D24V22F5+2858) | 5 V logic board, 2.5 A typical rating. Check available current at actual pack voltage and temperature. |
| P05 | 1 | Add | [Pololu D24V50F5 #2851](https://www.pololu.com/product/2851)<br>[Taobao](https://s.taobao.com/search?q=Pololu+D24V50F5+2851) | Separate 5 V Pi and modem supply, 5 A typical rating. The HAT spring contact has its own 2 A limit. |
| P06 | 1 | Keep | Existing 775 brushed DC motor | 775 is a frame size. Verify winding, voltage, current under load and stall data before fitting the drive fuse. |
| P07 | 1 | Keep | [Existing steering servo](https://www.pololu.com/blog/16/electrical-characteristics-of-servos-and-introduction-to-the-servo-control-interface) | Record the model, allowed supply, peak or stall current, control pulse limits, 5 V signal tolerance and connector order. Link explains selection only. |

## Power distribution and installation
| ID | Qty | Action | Exact part or requirement | What to check |
|---|---:|---|---|---|
| F0 | 1 | Size | [Main DC fuse and insulated holder](https://www.bluesea.com/support/articles/95/Choosing_Circuit_Protection)<br>[Taobao](https://s.taobao.com/search?q=%E7%9B%B4%E6%B5%81+%E9%98%B2%E6%B0%B4+%E4%B8%BB%E4%BF%9D%E9%99%A9%E4%B8%9D%E5%BA%A7) | Close to pack positive. Check full voltage, fault interrupt rating, wire and connector limits. |
| F1-F4 | 4 | Size | [Individual DC branch fuses and holders](https://www.bluesea.com/support/articles/95/Choosing_Circuit_Protection)<br>[Taobao](https://s.taobao.com/search?q=%E7%9B%B4%E6%B5%81+4%E8%B7%AF+%E4%BF%9D%E9%99%A9%E4%B8%9D%E7%9B%92+%E5%B8%A6%E7%9B%96) | One per feed. Size each separately with its wire, load and startup current. Use insulated distribution. |
| S1 | 1 | Size | [Manual DC battery disconnect](https://www.bluesea.com/support/articles/95/Choosing_Circuit_Protection)<br>[Taobao](https://s.taobao.com/search?q=%E7%9B%B4%E6%B5%81+%E7%94%B5%E7%93%B6+%E6%96%AD%E7%94%B5%E5%BC%80%E5%85%B3) | Accessible master cutoff after F0. Verify rated DC switching voltage, current and protection coordination. |
| J1 | 1 | Size | [Covered positive distribution and negative bus](https://www.bluesea.com/support/articles/95/Choosing_Circuit_Protection)<br>[Taobao](https://s.taobao.com/search?q=%E7%9B%B4%E6%B5%81+%E6%B1%87%E6%B5%81%E6%8E%92+%E5%B8%A6%E7%9B%96+%E6%AD%A3%E8%B4%9F%E6%9E%81) | One distribution set. Allow separate returns to pack negative. A suitable fused block may include these parts. |
| J2 | 1 | Size | [Wire and connector set](https://www.bluesea.com/support/articles/95/Choosing_Circuit_Protection)<br>[Taobao](https://s.taobao.com/search?q=%E5%A4%9A%E8%82%A1%E9%93%9C%E7%BA%BF+%E7%AB%AF%E5%AD%90+%E8%BF%9E%E6%8E%A5%E5%99%A8+%E7%83%AD%E7%BC%A9%E7%AE%A1) | Rated stranded copper, keyed insulated connectors, correctly crimped lugs, short signal wires and heat shrink. Measure runs before cutting. |
| J3 | 1 | Fit | Splash protection and strain relief set<br>[Taobao](https://s.taobao.com/search?q=%E9%98%B2%E6%B0%B4+%E7%A9%BF%E7%BA%BF%E6%8E%A5%E5%A4%B4+%E5%BA%94%E5%8A%9B%E6%B6%88%E9%99%A4) | Dry cover, sealed entries, cable supports and antenna retention sized to measured routes. Hardware and sealing design are open. |

## Trays and fasteners
| ID | Qty | Action | Exact part or requirement | What to check |
|---|---:|---|---|---|
| H1 | 10 | Fit | M2 × 6 mm button head<br>[Taobao](https://s.taobao.com/search?q=M2x6+%E5%9C%86%E5%A4%B4+%E5%86%85%E5%85%AD%E8%A7%92+%E8%9E%BA%E4%B8%9D) | Four for the two Pololu boards, two each for the buffer board, ESP32 and RP1 keeper. |
| H2 | 4 | Fit | M2 × 18 mm button head<br>[Taobao](https://s.taobao.com/search?q=M2x18+%E5%9C%86%E5%A4%B4+%E5%86%85%E5%85%AD%E8%A7%92+%E8%9E%BA%E4%B8%9D) | Through Pi, sleeves and modem into printed posts. Check stack height and thread engagement. |
| H3 | 5 | Fit | M3 × 6 mm button head<br>[Taobao](https://s.taobao.com/search?q=M3x6+%E5%9C%86%E5%A4%B4+%E5%86%85%E5%85%AD%E8%A7%92+%E8%9E%BA%E4%B8%9D) | Three at IBT-2 and two at XL4015. |
| H4 | 2 | Fit | M3 × 10 mm button head<br>[Taobao](https://s.taobao.com/search?q=M3x10+%E5%9C%86%E5%A4%B4+%E5%86%85%E5%85%AD%E8%A7%92+%E8%9E%BA%E4%B8%9D) | GNSS retaining frame. |
| H5 | 8 | Fit | M3 × 12 mm button head<br>[Taobao](https://s.taobao.com/search?q=M3x12+%E5%9C%86%E5%A4%B4+%E5%86%85%E5%85%AD%E8%A7%92+%E8%9E%BA%E4%B8%9D) | Four for each tray. |
| H6 | 4 | Fit | [Clearance sleeves, nominal 8 mm](https://www.waveshare.net/photo/accBoard/SIM7600G-H-4G-HAT-B/SIM7600G-H-4G-HAT-B-details-size.jpg)<br>[Taobao](https://s.taobao.com/search?q=M2+%E5%B0%BC%E9%BE%99+%E9%9A%94%E7%A6%BB%E6%9F%B1+%E7%9B%B4%E9%80%9A+8mm) | Model uses 4.9 mm outside diameter, 2.32 mm bore. Check the actual spring height before printing or ordering. |
| T1 | 1 | Print | 04 flat upper tray | 59.3 × 100 × 13 mm envelope. Reuse lower carrier. |
| T2 | 1 | Print | 05 controller tray | 48 × 126 × 29 mm envelope. Reuse cradle and GNSS retainer. |
| T3 | 2 | Print | 05 battery stops | Print two copies. Never compress the pack. |
| T4 | 1 | Print | 05 RP1 keeper | Small screw-down retainer. Leave the pads and antenna socket free. |

## Shore support
| ID | Qty | Action | Exact part or requirement | What to check |
|---|---:|---|---|---|
| G1 | 1 | Select | [RadioMaster Pocket M2 ELRS 2.4 GHz](https://radiomasterrc.com/products/pocket-radio-controller-m2)<br>[Taobao](https://s.taobao.com/search?q=RadioMaster+Pocket+ELRS+2.4G+Mode+2+%E9%81%A5%E6%8E%A7%E5%99%A8) | Select the internal ELRS version, Mode 2. Confirm local compliance and match firmware. No handset purchase recorded. |
| G2 | 2 | Fit | [18650 cells for Pocket](https://radiomasterrc.com/products/pocket-radio-controller-m2)<br>[Taobao](https://s.taobao.com/search?q=RadioMaster+Pocket+18650+%E7%94%B5%E6%B1%A0) | Matched pair of the handset-approved type, from a reputable source. Check polarity, charging and inclusion. |
| G3 | 1 | Provide | [Wi-Fi laptop and microSD reader](https://www.raspberrypi.com/software/) | Provision the Pi and run the future operator view. LTE remote operation needs internet on shore. |

## What is outside this list
The hull, motor mount, rudder linkage and environmental payload are outside this electronics record. No camera or associated hardware is required. Bench tools include a multimeter, a current-limited supply, insulated hand tools and soldering equipment. Ask a qualified supervisor to check the high-current circuit.
[Assembly notes](MECHANICAL.md) · [Wiring guide](Wiring-and-setup.pdf) · [Connection checklist](Wiring.csv) · [Back to v1](README.md)
