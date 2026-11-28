# Bill of Materials (BOM)

## 1. Components On Hand

| Item | Qty | Status | Notes |
| :--- | :---: | :---: | :--- |
| ESP32 Development Board | 1 | On hand | Main MCU + Wi-Fi |
| 4-Channel 5V Relay Module (with Optocoupler) | 1 | On hand | Verify Active-LOW vs Active-HIGH on bench |
| TTP223 Capacitive Touch Sensor | 4 | On hand | Power from ESP32 3.3V rail; use default Momentary mode |
| HLK-PM01 AC-DC 5V Power Module | 1 | On hand | 5V 600 mA max — see power budget note in `WIRING_AND_PINOUT.md` |
| Jumper Wires | 1 set | On hand | For prototyping only (use soldered wires / screw terminals in final build) |

---

## 2. Recommended Additional Parts (Safety, Reliability & Assembly)

| Item | Qty | Priority | Why It's Needed |
| :--- | :---: | :---: | :--- |
| Slow-blow Fuse (500 mA – 1 A) + Fuse Holder | 1 | **Critical** | Required by HLK-PM01 datasheet for AC mains safety |
| MOV / Varistor (`10D471K` or `07D471K`) | 1 | **Critical** | Protects HLK-PM01 from AC line voltage spikes |
| Electrolytic Capacitor (`470 µF` or `1000 µF`, 10V/16V) | 1–2 | **High** | Prevents ESP32 brownout when Wi-Fi + all 4 relays run off HLK-PM01 |
| Ceramic Capacitor (`100 nF`) | 2 | **High** | High-frequency noise decoupling on 5V / 3.3V rails |
| Screw Terminal Blocks (2-pin / 3-pin, 5mm pitch, 10A) | 4–6 | **High** | Safe, clean AC input & load connections |
| Perfboard / Custom PCB + Female Pin Headers | 1 | **High** | Replaces loose jumper wires inside the final enclosure |
| 18 AWG / 1.0 mm² Insulated Wire (Red/Black/Blue) | 2 m | **High** | Rated for AC mains connections (never use jumper wires for AC!) |
| Heat-shrink Tubing / Electrical Tape | 1 pack | **High** | Insulating any exposed mains solder joints |
| Acrylic Sheet (2 mm or 3 mm, A4 size) | 1 | **Fabrication** | For laser-cut wall switch faceplate |
| PLA / PETG Filament | ~100 g | **Fabrication** | For 3D-printed mounting box (PETG preferred for heat resistance) |
| M3 Screws, Standoffs & Brass Inserts (or M3 nuts) | 1 set | **Assembly** | Mounting PCB/modules inside the 3D-printed box & securing faceplate |
| 4× Low-Voltage LEDs + 220 Ω Resistors | 4 | **Testing** | Safe bench testing before connecting AC bulbs |
| 2–4× AC Bulb Holders + LED Bulbs + Mains Plug Cord | 1 rig | **Demo** | Demo rig to showcase live room lighting control |
