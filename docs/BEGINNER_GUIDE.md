# Beginner's Complete Guide — Smart Room Lighting Control Panel (ID: 106)

> Written for a beginner team of 4. No prior IoT, PCB, or CAD experience assumed!

---

## 1. What Are We Actually Building?

Think of the normal plastic switchboard on your bedroom wall with 4 switches for 4 lights/fans.
We are building a **smart, modern upgrade** to that switchboard:

1. **Touch Control (Manual):** Instead of clunky mechanical flip switches, the front is a sleek **laser-cut acrylic plate** with 4 light icons. You lightly touch an icon on the plastic, and the light toggles ON/OFF — even if Wi-Fi is down.
2. **Phone Control (IoT):** Using the free **Blynk** mobile app, you can turn any of the 4 lights ON or OFF from your phone over Wi-Fi.
3. **Two-Way Sync:** If you touch Switch 1 on the wall, the button in the Blynk app immediately updates to ON. If you tap Switch 1 in the app, the wall light turns ON. They never go out of sync.
4. **Retrofit Enclosure:** All the electronics fit neatly inside a **3D-printed box** behind the acrylic faceplate so it looks like a real product you could mount on a wall (or showcase on a tabletop demo stand during evaluation).

---

## 2. What Each Part in Your Kit Does (Plain English)

| Component You Have | What It Is (Simple Analogy) | Its Job in Our Project |
| :--- | :--- | :--- |
| **ESP32 Development Board** | The **brain** (a tiny Wi-Fi computer) | Reads the 4 touch sensors, talks to the Blynk app over Wi-Fi, and tells the relays when to click ON/OFF. You program it in C++ (Arduino). |
| **4-Channel 5V Relay Module (with Optocoupler)** | 4 **electrically-controlled light switches** | The ESP32 runs on tiny 3.3V signals and cannot directly power a 230V room bulb. Each relay is a tiny mechanical switch that the ESP32 can flip safely using an *optocoupler* (a light-based safety isolator inside the module). |
| **4× TTP223 Capacitive Touch Sensors** | **Touchscreen buttons** | Tiny red/blue boards that sense your finger's capacitance — even *through* a 2–3 mm sheet of acrylic plastic! When touched, the sensor sends a `HIGH` (3.3V) signal to the ESP32. |
| **HLK-PM01 (AC-DC 5V Power Module)** | A **mini phone charger** on a chip | Wall sockets supply **230V AC**, but our ESP32 and relays need **5V DC**. The HLK-PM01 converts 230V AC down to 5V DC so the panel powers itself directly from the wall wiring (no external USB cable needed in the final build). |
| **Jumper Wires** | **Temporary test cables** | Used to connect the ESP32, touch sensors, and relay control pins while testing on a desk. *(Never use thin jumper wires for 230V AC mains!)* |

---

## 3. How the Whole System Works (Big Picture)

Think of the project as **two separate worlds** that never electrically touch each other:

1. **The Safe Low-Voltage World (3.3V & 5V DC):**
   - ESP32 + 4× TTP223 touch sensors + the *input/control side* of the relay module.
   - Completely safe to touch with your hands. You will do **90% of your development and testing here** using a normal USB cable from your laptop!
2. **The High-Voltage World (230V AC Mains):**
   - Wall AC power -> Fuse + MOV -> HLK-PM01 input + the *output screw terminals* of the 4 relays -> 4 AC LED bulbs.
   - **Dangerous when plugged in.** We only wire this at the very end, using thick insulated wire, inside the enclosed 3D-printed box, and **only turn it on after a lab instructor checks the wiring**.

### What Happens When You Touch Switch 1?
1. Your finger touches Icon 1 on the acrylic faceplate.
2. The TTP223 behind it detects your finger and sends a `HIGH` signal to `GPIO 32` on the ESP32.
3. Your C++ code on the ESP32 sees the tap, flips `lightState[0]` (e.g., `OFF -> ON`), and sets `GPIO 23` to `LOW` (activating Relay 1).
4. Relay 1 clicks shut -> Bulb 1 turns ON!
5. If Wi-Fi is connected, the ESP32 sends `1` to Blynk Virtual Pin `V0`, so the switch on your phone flips to ON too.

---

## 4. Step-by-Step Build Roadmap (From Zero to Demo Day)

Follow these stages **in order**. Do NOT jump straight to 230V AC or the 3D-printed box!

### Stage 1: Safe Desk Prototype (USB Power Only — No AC!)
**Goal:** Get all 4 touch sensors clicking all 4 relays on your desk using laptop USB power.
1. **Software Lead:** Install Arduino IDE (or PlatformIO in VS Code), install the **ESP32 board package**, and verify you can upload a simple "Blink" sketch to the ESP32.
2. **Hardware Guy:** Wire the 4× TTP223 sensors and 4-Ch Relay Module to the ESP32 using jumper wires (follow [WIRING_AND_PINOUT.md](WIRING_AND_PINOUT.md)).
   - Power TTP223 from ESP32 `3V3`.
   - Power Relay Module from ESP32 `5V`/`VIN` (while powered via laptop USB).
   - Leave the blue AC screw terminals on the relay module **empty** for now! (The relay module has built-in indicator LEDs and makes an audible *click* so you can see & hear it working.)
3. **Software Lead:** Upload the touch-to-relay code. Test tapping each TTP223 — each tap should cleanly toggle its matching relay ON and OFF.

### Stage 2: Add Blynk Phone App Control
**Goal:** Control all 4 relays from a smartphone and see real-time sync when touching the sensors.
1. **Member 4 (Blynk UI):** Create a free account at [blynk.cloud](https://blynk.cloud):
   - Create a Template: **Smart Lighting Panel**.
   - Add 4 Datastreams: `V0` (Light 1), `V1` (Light 2), `V2` (Light 3), `V3` (Light 4) — Integer, Min `0`, Max `1`.
   - Design the Mobile App Dashboard with 4 Switch widgets linked to `V0`–`V3`.
   - Copy the `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, and `BLYNK_AUTH_TOKEN` and give them to the Software Lead.
2. **Software Lead:** Add the Blynk library to the ESP32 code, add Wi-Fi + Blynk sync (non-blocking so touch still works if Wi-Fi is turned off!).
3. **Test together:**
   - Tap a TTP223 -> Relay clicks AND phone app updates.
   - Tap the phone app -> Relay clicks.
   - Turn off Wi-Fi hotspot -> Touching TTP223 still toggles the relays immediately!

### Stage 3: Enclosure & Laser-Cut Faceplate (Parallel with Stage 2!)
**Goal:** Build the physical switch panel so it looks clean and professional.
1. **Test touch through acrylic FIRST:** Hold a scrap piece of 2 mm or 3 mm acrylic against a TTP223 sensor while it's running. Verify it triggers reliably before cutting the final plate!
2. **Member 3 (CAD & Fabrication):**
   - Measure the exact length × width × height of the ESP32, 4-Ch relay module, and HLK-PM01 with a ruler/vernier caliper.
   - **Faceplate (Laser Cut):** Design a flat rectangle (e.g., standard Indian 4M/6M switch plate size like `145 mm × 90 mm`, or custom `160 mm × 100 mm`) in Inkscape / CorelDraw / Illustrator (export as `.svg` or `.dxf`) with:
     - 4 engraved light/bulb icons spaced evenly (at least 25–30 mm apart so fingers don't accidentally trigger two sensors).
     - 4 corner mounting holes (3.2 mm diameter for M3 screws).
   - **Mounting Box (3D Printed):** Design a hollow box in **Tinkercad** (super easy for beginners!) or **Fusion 360** that matches the faceplate size, with:
     - Depth of ~45–55 mm so the relay module + ESP32 fit comfortably.
     - Corner screw posts matching the faceplate holes.
     - A thin internal divider wall keeping the 230V AC side separated from the ESP32/touch side.
     - A slot/hole at the back for the AC power cord and bulb wires.
   - Print the box and laser-cut the acrylic at your college IDEA Lab!

### Stage 4: Clean Wiring, Power Supply & PCB/Perfboard
**Goal:** Replace loose jumper wires with reliable soldered connections and test the HLK-PM01 power supply.
1. **Hardware Guy:**
   - Instead of loose jumper wires (which pop out inside a box), solder female pin headers onto a **perfboard** (or design a simple carrier PCB in EasyEDA/KiCad if your lab requires a custom PCB).
   - Add the **critical safety & stability parts** (see [BOM.md](BOM.md)):
     - `500 mA–1 A` slow-blow fuse + `10D471K` MOV on the HLK-PM01 AC input.
     - `470 µF–1000 µF (10V+)` electrolytic capacitor + `100 nF` ceramic capacitor on the 5V output rail so the ESP32 doesn't reboot when all 4 relays turn ON at once.
2. **Bench Stress Test:**
   - Have the **lab instructor** check the HLK-PM01 AC wiring first.
   - Power the ESP32 + 4 relays from the HLK-PM01 (no bulbs connected yet).
   - Turn **all 4 relays ON at the same time** via Blynk and rapidly toggle them. Confirm the ESP32 stays connected and doesn't reset!

### Stage 5: Final Assembly & Demo Rig
**Goal:** Put everything in the box and wire up demo bulbs for the final presentation.
1. **Mount TTP223 sensors** flush against the back of the acrylic plate behind the 4 icons (double-sided tape or hot glue around the edges — *not* over the metal touch pad!).
2. **Mount the electronics** inside the 3D-printed box.
3. **Demo Rig (Hardware Guy + Faculty Check):**
   - Wire 2–4 small AC LED bulbs (with bulb holders) on a wooden/acrylic demo board through the relay `COM` and `NO` terminals (always switch the **Live** wire, never Neutral!).
   - Have a lab instructor inspect every wire before plugging into the wall.
4. **Member 4 (Testing & Report):** Record a demo video (touch control + phone control + Wi-Fi off fallback), take clear photos of the inside and outside, and finalize the IDEA Lab project report & presentation slides.

---

## 5. Common Beginner Mistakes (Avoid These!)

1. **Jumping straight to 230V AC:** Always prove the software and touch sensors work on safe 5V USB power first.
2. **Leaving an air gap between TTP223 and acrylic:** Capacitive touch sensors need to sit **flat and touching** the back of the acrylic sheet. Even a 2 mm air gap kills sensitivity.
3. **Using wrong ESP32 pins:** Avoid `GPIO 0, 2, 12, 15` for relays — they can prevent the ESP32 from booting or cause relays to chatter wildly on startup. Stick to our pinout in [WIRING_AND_PINOUT.md](WIRING_AND_PINOUT.md).
4. **Blocking Wi-Fi code:** If you use `Blynk.begin()` carelessly and the college Wi-Fi drops during your viva/demo, your manual touch buttons will **freeze**! We will write non-blocking Wi-Fi code so manual touch *always* works.
5. **Forgetting the bulk capacitor on HLK-PM01:** HLK-PM01 maxes out at 600 mA. Without a 470 µF–1000 µF capacitor on the 5V rail, turning on all 4 relays + Wi-Fi can cause random ESP32 reboots.
6. **Using jumper wires for 230V AC:** Thin breadboard jumper wires melt and are a fire/shock hazard at 230V AC. Always use proper 18 AWG / 1.0 mm² insulated wire and screw terminals for AC.
