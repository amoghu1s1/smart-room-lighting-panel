# Hardware Integration & Assembly Guide (Project 106)

> **Audience:** Software Lead + Hardware Engineer + CAD/Fabrication teammate.
> **Goal:** Take our verified ESP32 firmware ([smart_lighting_panel.ino](../firmware/smart_lighting_panel/smart_lighting_panel.ino)) and assemble it step-by-step with the physical ESP32, 4-channel relay module, 4× TTP223 touch sensors, HLK-PM01 power supply, 3D-printed box, acrylic faceplate, and 230V AC demo bulbs — **safely and with zero guesswork**.

> [!TIP]
> **Keep the 3D Assembly Reference open while wiring!**
> Open **[sim/index.html](../sim/index.html)** in Chrome/Firefox, click **`Inside Wiring`**, and use the **`230V AC`**, **`5V / 3.3V Rail`**, and **`ESP32 GPIOs`** toggles to trace every exact connection in 3D while assembling on your desk.

---

## Golden Rule: Follow Phases 1 → 6 in Strict Order

> [!CAUTION]
> **230V AC mains can be fatal.**
> - **Phases 1, 2, and 3 use ONLY safe 5V USB power from a laptop** — do NOT connect the HLK-PM01 or 230V AC yet.
> - **Never plug in 230V AC while USB is connected to your laptop** unless you have physically disconnected the HLK-PM01 `5V` wire from ESP32 `VIN`.
> - **Mandatory Faculty Sign-Off** is required before powering **Phase 4** (HLK-PM01 live test) and **Phase 6** (230V AC demo bulbs).

---

## Tools & Parts Checklist Before Starting

- **Electronics:** ESP32 DevKit, 4-Channel 5V Optocoupler Relay Module, 4× TTP223 Touch Sensors, HLK-PM01 (5V 600 mA), `500 mA–1 A` slow-blow fuse + holder, `10D471K` MOV, `470 µF–1000 µF (10V/16V)` electrolytic cap, `100 nF` ceramic cap, perfboard (`~48 × 86 mm`), 2-pin/3-pin 10A screw terminals, `18 AWG` (`1.0 mm²`) insulated AC wire, `22 AWG` hookup/jumper wire, heat-shrink tubing.
- **Mechanical:** 3D-printed enclosure (`160 × 110 × 50 mm`, `3 mm` walls, HV/LV yellow/PLA divider wall, two `12 mm` bottom cable grommets), `2–3 mm` laser-cut acrylic faceplate, M3 screws, brass heat-set inserts (or M3 nuts), `4 mm` M3 standoffs.
- **Tools:** Digital multimeter (continuity + DC voltage), soldering iron + solder, wire stripper, M3 hex/Philips driver, double-sided tape or hot-glue gun, USB **data** cable (not charge-only).

---

## Master Pinout & Wiring Summary

Matches [WIRING_AND_PINOUT.md](WIRING_AND_PINOUT.md) and [smart_lighting_panel.ino](../firmware/smart_lighting_panel/smart_lighting_panel.ino):

| Channel | Light Name | TTP223 Sensor (`I/O`) | ESP32 Input | ESP32 Output | Relay Module | Blynk Pin |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| **1** | Light 1 (Desk Lamp) | Touch 1 *(Hold 2s = All Off)* | `GPIO 32` | `GPIO 23` | `IN1` (Relay 1) | `V0` |
| **2** | Light 2 (Study Pendant) | Touch 2 | `GPIO 33` | `GPIO 22` | `IN2` (Relay 2) | `V1` |
| **3** | Light 3 (Wall Cove) | Touch 3 | `GPIO 25` | `GPIO 21` | `IN3` (Relay 3) | `V2` |
| **4** | Light 4 (Main Bulb) | Touch 4 | `GPIO 26` | `GPIO 19` | `IN4` (Relay 4) | `V3` |
| **Status** | Wi-Fi / Blynk LED | — | — | `GPIO 2` *(onboard)* | — | Blink=Offline, Solid=OK |

**Power Rails:**
- **5V Rail (`+Vo` from HLK-PM01 + `470 µF` + `100 nF`):** → ESP32 `VIN` (`5V`) **and** Relay Module `VCC` (with `JD-VCC`/`VCC` jumper installed).
- **3.3V Rail (from ESP32 `3V3` pin — NEVER `5V`!):** → `VCC` of all 4× `TTP223` sensors.
- **Common Ground (`-Vo`):** → ESP32 `GND` + Relay Module `GND` + all 4× `TTP223` `GND`.

---

## Phase 1: Flash & Verify the ESP32 Alone (Laptop USB Only)

Do this **before wiring a single component** so you know the code, Wi-Fi, and Blynk app work cleanly.

1. Complete [BLYNK_SETUP.md](BLYNK_SETUP.md) to create datastreams `V0`–`V6` and get your `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, and `BLYNK_AUTH_TOKEN`.
2. In `firmware/smart_lighting_panel/`:
   - Copy `secrets.example.h` → `secrets.h` (already gitignored).
   - Paste your Blynk credentials and your **2.4 GHz** phone hotspot SSID & password *(ESP32 cannot connect to 5 GHz Wi-Fi!)*.
3. Open `firmware/smart_lighting_panel/smart_lighting_panel.ino` in Arduino IDE and change line 23:
   ```cpp
   #define WOKWI_SIM false
   ```
4. Select **Tools → Board → ESP32 Dev Module**, choose your USB serial port, and click **Upload**.
5. Open **Serial Monitor** at `115200` baud (line ending: **Newline**).

### Phase 1 Pass Criteria
- [ ] Serial Monitor prints `=== Smart Room Lighting Control Panel (Project 106) ===` and `[Blynk] Connected!`.
- [ ] Onboard blue LED (`GPIO 2`) blinks during Wi-Fi connect, then turns **solid ON**.
- [ ] Typing `status` prints Wi-Fi IP, `Blynk : Connected`, and all 4 lights `OFF`.
- [ ] Toggling `V0`–`V5` in your phone's Blynk app prints `[Blynk] Light X -> ON/OFF` in Serial Monitor.

---

## Phase 2: Wire & Test the 4-Channel 5V Relay Module (USB Only, No AC!)

Unplug USB before connecting jumper wires. Leave the green AC screw terminals completely **empty**.

### Connections
| ESP32 Pin | Relay Module Pin | Wire Color (Recommended) |
| :--- | :--- | :--- |
| `5V` / `VIN` | `VCC` *(keep `JD-VCC`–`VCC` yellow jumper ON)* | Red |
| `GND` | `GND` | Black |
| `GPIO 23` | `IN1` | Green |
| `GPIO 22` | `IN2` | Green |
| `GPIO 21` | `IN3` | Green |
| `GPIO 19` | `IN4` | Green |

### Bench Verification (Active-LOW Check)
Plug USB back in and test via Serial Monitor + Blynk app:
1. **Boot Flicker Check:** Immediately on power-up, all 4 relays must remain **OFF** (no channel LEDs lit, no startup click).
2. **Individual Toggle:** Type `1`, `2`, `3`, `4` in Serial Monitor — each relay should audibly *click* and light up its matching green channel LED (`CH1`–`CH4`).
3. **App Control:** Tap `Study` (`V5 = 1`) in Blynk → Relays 1 & 2 click ON; tap `Off` (`V5 = 0`) → both click OFF.

> [!IMPORTANT]
> **Are your relays working backwards** (all 4 ON at boot, turning OFF when commanded ON)?
> Your specific module is **Active-HIGH** instead of Active-LOW. Open `smart_lighting_panel.ino` (line 59), change `constexpr bool RELAY_ACTIVE_LOW = true;` to `false`, and re-upload.

### Phase 2 Pass Criteria
- [ ] Zero relays click or glow at boot.
- [ ] All 4 relays click ON/OFF accurately from both Serial Monitor and Blynk app.

---

## Phase 3: Wire & Test the 4× TTP223 Touch Sensors (Through Acrylic!)

Unplug USB before wiring the touch sensors.

### Pre-Check on Every TTP223 Board
- Inspect the tiny **`A`** and **`B`** solder jumper pads on the back of each TTP223 module:
  - **Both `A` and `B` MUST be OPEN (unsoldered).** This keeps the sensor in **Momentary Active-HIGH mode**, which is required so ESP32 owns the toggle state and stays in sync with Blynk.

### Connections
| ESP32 Pin | TTP223 Pin | Notes |
| :--- | :--- | :--- |
| `3V3` *(NOT 5V!)* | `VCC` (all 4 sensors) | Keeps touch output at safe 3.3V logic for ESP32 |
| `GND` | `GND` (all 4 sensors) | Common ground |
| `GPIO 32` | TTP223 #1 `I/O` | Short tap = Light 1; **Hold 2s = All Off** |
| `GPIO 33` | TTP223 #2 `I/O` | Light 2 |
| `GPIO 25` | TTP223 #3 `I/O` | Light 3 |
| `GPIO 26` | TTP223 #4 `I/O` | Light 4 |

### Bench & Acrylic Tests
Plug USB back in and run all 4 tests:
1. **Two-Way Sync:** Tap each TTP223 pad → matching relay clicks AND the Blynk phone switch flips within ~0.3s.
2. **2-Second Long-Press Gesture:** Turn 2–3 lights ON, then press and **hold Touch 1 for 2 seconds** → all relays click OFF at the 2-second mark, and releasing your finger does NOT toggle Light 1 back on.
3. **Offline Manual Fallback + ESP32-Wins Reconnect:**
   - Turn **OFF** your phone Wi-Fi hotspot.
   - Wait until `GPIO 2` blue LED starts blinking.
   - Tap Touch 2 and Touch 3 → Relays 2 & 3 toggle **immediately** with zero lag!
   - Turn your hotspot back **ON** → `GPIO 2` turns solid → Blynk app updates automatically to show Lights 2 & 3 ON (ESP32 local state wins).
4. **Through-Acrylic Sensitivity Test (DO THIS BEFORE FINAL LASER CUT!):**
   - Press one TTP223 **flat and flush** against the back of a scrap piece of your `2 mm` or `3 mm` acrylic (no air gap!).
   - Tap the front of the acrylic 10 times and test a 2-second hold.
   - *If unreliable through `3 mm` acrylic:* check for air gaps or switch to `2 mm` acrylic.

### Phase 3 Pass Criteria
- [ ] All 4 touch pads trigger cleanly through the acrylic sheet with zero false double-toggles.
- [ ] Touch 1 long-press turns all lights OFF cleanly.
- [ ] Offline manual control and reconnect sync both pass.

---

## Phase 4: Build & Stress-Test the HLK-PM01 Power Perfboard

This replaces the laptop USB cable so the panel powers itself from 230V AC. Build this on a `~48 × 86 mm` perfboard sized to fit the **left HV compartment** of your `160 × 110 × 50 mm` box (check `sim/index.html` → `Inside Wiring` → `230V AC` + `5V / 3.3V Rail`).

### Perfboard Circuit Order (Follow Strictly!)
1. **Bottom of perfboard (230V AC High-Voltage Side):**
   - Solder a **2-pin 10A screw terminal** (`L` = Brown, `N` = Blue).
   - Wire **`L` (Live)** **in series** through the **`500 mA–1 A` slow-blow fuse** (fuse holder).
   - Solder the **`10D471K` MOV** **across** Fused `L` and `N` **after the fuse** (so if a surge shorts the MOV, the fuse blows safely!).
   - Connect Fused `L` and `N` to the **`AC1` / `AC2`** pins at the bottom of the **`HLK-PM01`**.
2. **Top of perfboard (5V DC Low-Voltage Side — maximum distance from AC pins!):**
   - Solder the **`470 µF–1000 µF` (10V or 16V) electrolytic capacitor** directly across `HLK-PM01 +Vo` and `-Vo`.
     - **Double-check polarity!** The white/silver stripe (`-` leg) MUST go to `-Vo` (`GND`). Reversing an electrolytic capacitor will destroy it!
   - Solder the **`100 nF` ceramic capacitor** in parallel right next to it across `+Vo` and `-Vo`.
   - Attach thick red (`+5V`) and black (`GND`) output leads (or a 2-pin connector) that will route over the top divider notch to the ESP32 `VIN` and Relay `VCC`.
3. **Insulate the underside of the perfboard:** Trim all sharp solder leads flush, verify wide physical spacing (≥ 4–5 mm) between AC copper tracks and DC tracks, and cover exposed AC solder joints with heat-shrink / insulating tape or standoffs on non-conductive PLA.

### Mandatory Cold Multimeter Checks (UNPLUGGED!)
Before plugging into a wall socket, set your multimeter to **Continuity / Resistance (`Ω`)**:
- [ ] Between AC `L` and AC `N` at the screw terminal: **NOT shorted** (high resistance / OL).
- [ ] Across Fuse clips: **Continuity (`~0 Ω`)** confirming good fuse.
- [ ] Between DC `+Vo` and `-Vo`: **NOT shorted** (multimeter may briefly beep as the `470 µF` cap charges, then climbs to high resistance).
- [ ] Between AC side (`L`/`N`) and DC side (`+Vo`/`-Vo`): **Open circuit (`OL`)** — total galvanic isolation!

### Faculty Check #1 & Live 5V Bench Test (ESP32 Disconnected!)
1. Have your **IDEA Lab instructor inspect the perfboard** and AC input plug cord.
2. Plug in briefly and measure DC voltage across `+Vo` and `-Vo` with multimeter:
   - **Must read `4.85 V – 5.20 V DC`.**
3. Unplug and wait 5 seconds for the capacitor to discharge.

### 4-Relay + Wi-Fi Brownout Stress Test (Critical!)
Because the HLK-PM01 is rated for `600 mA` max and 4 relays (`~280 mA`) + ESP32 Wi-Fi TX peaks (`~250–300 mA`) sit near that limit:
1. **Unplug the laptop USB cable from the ESP32.**
2. Connect HLK-PM01 `+Vo` (`5V`) → ESP32 `VIN` + Relay `VCC`, and `-Vo` (`GND`) → ESP32 `GND` + Relay `GND`.
3. Power the HLK-PM01 (with NO AC bulbs connected to the relays yet!).
4. Wait for `GPIO 2` LED to go solid ON (Blynk connected).
5. Tap **Master All (`V4`)** or **`Full Bright` (`V5 = 3`)** so **all 4 relays energize simultaneously**, and rapidly toggle `V4` ON/OFF 5 times.

### Phase 4 Pass Criteria
- [ ] Multimeter reads `4.85–5.20 V DC` unloaded and stays above `~4.6 V` with all 4 relays ON.
- [ ] ESP32 stays connected to Blynk (`GPIO 2` stays solid ON) with **zero brownout reboots** when all 4 relays switch ON together.
- *(If ESP32 reboots when switching all 4 relays ON: add a second `470 µF` capacitor directly at ESP32 `VIN`/`GND`, or swap the HLK-PM01 for a 5V 1A `HLK-5M05`.)*

---

## Phase 5: Mechanical Assembly Inside the 3D-Printed Box (`160 × 110 × 50 mm`)

Follow the exact mechanical layout shown in **[sim/index.html](../sim/index.html)** (`Exploded` and `Inside Wiring` views):

1. **Prepare the 3D-Printed Enclosure (`160 × 110 × 50 mm`, `3 mm` walls):**
   - Press/melt 4× M3 brass heat-set inserts (or seat M3 nuts) into the 4 corner faceplate bosses.
   - Insert rubber grommets (or smooth-filed strain reliefs) into the two `12 mm` bottom cable entry holes (Left = AC Mains In, Right = Switched Load Bulbs Out).
2. **Mount Boards on `4 mm` M3 Standoffs (Zero Floating Loose Boards!):**
   - **Left HV Compartment** (isolated by the internal divider wall): screw down the **HLK-PM01 perfboard** with AC terminals facing the bottom-left grommet and `5V` caps at the top.
   - **Top-Right LV Compartment:** mount the **ESP32** with its **gold Wi-Fi antenna facing the far-right outer wall** (maximum distance from 230V AC) and its **Micro-USB port accessible toward the center/left** for future firmware updates.
   - **Bottom-Right Compartment:** mount the **4-Channel Relay Module** with its **12 green AC screw terminals facing the bottom-right grommet** and its **6-pin control header (`GND, IN1–IN4, VCC`) facing UP toward the ESP32**.
3. **Permanent Low-Voltage Wiring:**
   - Replace flimsy prototype jumpers with snug female-header harnesses (or soldered `22 AWG` wires) routed neatly along the walls:
     - `5V` (Red) & `GND` (Black) cross **ONLY through the top divider notch**.
     - `GPIO 23, 22, 21, 19` (Green) run straight down to Relay `IN1–IN4`.
     - `3V3` (Amber/Orange), `GND` (Black), and `GPIO 32, 33, 25, 26` (Cyan) form a neat flexible umbilical bundle (~8–10 cm long) with enough slack to open the acrylic faceplate like a hinged door!
4. **Mount the 4× `TTP223` Touch Modules to the Laser-Cut Acrylic Faceplate:**
   - Align each `TTP223` copper pad dead-center behind its engraved 2×2 icon on the **back** of the `2–3 mm` acrylic sheet.
   - Secure flush with **zero air gap** using thin double-sided tape or small dabs of hot glue **on the PCB edges only** (do not put thick glue blobs *between* the copper pad and the acrylic).
   - Ensure the TTP223 solder pins don't touch any metal or relay terminals when the faceplate closes.

---

## Phase 6: 230V AC Demo Bulb Rig & Final Live Sign-Off

> [!CAUTION]
> **UNPLUG the AC mains cord completely** before wiring any relay screw terminal!
> Use **`18 AWG` (`1.0 mm²`) insulated wire ONLY** for all 230V AC paths — never thin jumper wires.

### Switch Live (`L`), NEVER Neutral (`N`)!

```text
230V AC Wall Plug
 ├── LIVE (Brown) ──► [1A Fuse] ──┬──► [MOV] ──► HLK-PM01 (AC1)
 │                                │
 │                                └──► Relay 1 COM ──► Relay 2 COM ──► Relay 3 COM ──► Relay 4 COM
 │                                       │               │               │               │
 │                                     (NO)            (NO)            (NO)            (NO)
 │                                       │               │               │               │
 │                                   Bulb 1 (L)      Bulb 2 (L)      Bulb 3 (L)      Bulb 4 (L)
 │
 └── NEUTRAL (Blue) ──────────────┬──► [MOV] ──► HLK-PM01 (AC2)
                                  └──► Bulb 1 (N) ──► Bulb 2 (N) ──► Bulb 3 (N) ──► Bulb 4 (N)
                                       (Common Neutral bypasses relays completely!)
```

### Step-by-Step AC Wiring
1. Strip `~6 mm` of insulation on each `18 AWG` wire, twist strands tightly (or crimp bootlace ferrules), and verify **zero stray copper whiskers** stick out of any screw terminal.
2. **AC Live Bus (`COM`):** Connect Fused Live (Brown) to the **middle screw (`COM`)** of Relay 1, and daisy-chain cleanly across `COM` of Relays 2, 3, and 4. Tug gently on every wire to verify tight clamping.
3. **Switched Load Outputs (`NO`):** Connect 4 separate insulated wires from **`NO` (Normally Open)** of Relays 1–4 out through the bottom-right grommet to the Live terminal of Demo Bulbs 1–4.
4. **Common Neutral (`N`):** Run the Blue Neutral wire directly from the AC input terminal out through the bottom-right grommet to the Neutral terminals of Demo Bulbs 1–4.
5. **Leave `NC` empty:** Tighten down all 4 unused `NC` screws so they cannot rattle loose.
6. **Close & Screw Down the Faceplate:** Fasten the acrylic plate onto the 3D-printed box using all 4× M3 corner screws so **zero 230V conductors are touchable**.

### Mandatory Faculty Check #2 & Final Demo Sign-Off
1. Have your **IDEA Lab faculty member inspect all AC terminals, fuse, MOV, isolation barrier, and strain relief** BEFORE plugging in!
2. Plug into an extension board with a physical power switch (stand clear on first switch-on).
3. Run the complete **Demo Day Acceptance Checklist**:
   - [ ] All 4 bulbs stay **OFF** immediately on power-up (safe boot).
   - [ ] `GPIO 2` LED turns solid blue within ~5 seconds (connected to phone hotspot + Blynk).
   - [ ] Touching icons 1–4 on the acrylic faceplate toggles Bulbs 1–4 cleanly AND updates Blynk `V0`–`V3`.
   - [ ] Tapping `Study` (`V5=1`), `Relax` (`V5=2`), `Full Bright` (`V5=3`), and `Master` (`V4`) in Blynk switches the exact matching bulbs.
   - [ ] Holding **Touch 1 for 2 seconds** turns **all 4 bulbs OFF** simultaneously.
   - [ ] Switching phone hotspot **OFF** keeps manual acrylic touch 100% responsive; switching hotspot back **ON** syncs the real bulb states back up to Blynk.
   - [ ] `Est. Energy Used (V6)` ticks upward cleanly while bulbs are ON.

---

## Troubleshooting Quick-Reference

| Symptom | Most Likely Cause | Exact Fix |
| :--- | :--- | :--- |
| **ESP32 reboots when turning all 4 relays ON** | `HLK-PM01` (600 mA) voltage dip during Wi-Fi + 4 relay coils | Confirm `470–1000 µF` + `100 nF` caps are soldered securely right at `+Vo/-Vo` and close to ESP32 `VIN`; if still dipping, upgrade to `HLK-5M05` (5V 1A). |
| **Relays work backwards (all ON at boot)** | Relay module is Active-HIGH instead of Active-LOW | Set `constexpr bool RELAY_ACTIVE_LOW = false;` in `smart_lighting_panel.ino` (line 59) and re-upload. |
| **Touch works on bare PCB, fails through acrylic** | Air gap behind acrylic, acrylic > 3 mm, or glue blocking pad | Press TTP223 completely flush against acrylic; use `2 mm` acrylic if `3 mm` is sluggish; tape/glue only on PCB edges. |
| **Touch stays stuck ON or toggles twice** | TTP223 `A`/`B` solder bridge closed (Toggle mode), or powered from noisy `5V` | Ensure `A` & `B` pads are **open**; power TTP223 strictly from ESP32 **`3V3`**. |
| **ESP32 won't connect to phone hotspot** | Hotspot is set to **5 GHz** band | Change phone hotspot AP Band setting to **2.4 GHz**; verify `WIFI_SSID` / `WIFI_PASS` in `secrets.h` (case-sensitive). |
| **`GPIO 2` keeps blinking; touch works fine** | Wi-Fi connected, but Blynk token mismatch or college firewall blocks port 80 | Check `BLYNK_TEMPLATE_ID` / `BLYNK_AUTH_TOKEN` in `secrets.h`; test on mobile hotspot instead of campus Wi-Fi; check Serial Monitor logs. |
| **Cannot upload firmware over USB** | Wrong COM port, charge-only USB cable, or boot button needed | Use a data USB cable; hold the ESP32 **`BOOT`** button when Arduino IDE says `Connecting...` until upload begins. |
