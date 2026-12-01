# Smart Room Lighting Panel — Unified Firmware (Wokwi + Real ESP32)

This folder contains the **complete ESP32 firmware** used for both:
1. **Stage 2 Wokwi Simulation** (control simulated bulbs right from your real Blynk mobile app!), and
2. **Real ESP32 Hardware** (with TTP223 touch pads, 4-channel relay module, and 2.4 GHz Wi-Fi).

Switch between them with a single line at the top of [smart_lighting_panel.ino](smart_lighting_panel.ino):
```cpp
#define WOKWI_SIM true   // true = Wokwi simulation, false = real ESP32 hardware
```

---

## Features Included
- **4× Touch-to-Relay Control:** Debounced (`50 ms`) capacitive touch / button inputs on `GPIO 32, 33, 25, 26` driving relays on `GPIO 23, 22, 21, 19`.
- **Long-Press "All Lights OFF" Gesture:** Hold **Touch 1** for **2 seconds** to switch off all 4 lights at once (a quick tap `< 2s` toggles Light 1 as usual).
- **Two-Way Blynk Sync (`V0`–`V6`):** Physical touches immediately update the app, and app taps immediately switch the relays.
- **Master All On/Off (`V4`):** One switch controls all 4 channels together.
- **Room Scenes (`V5`):** `0 = All Off`, `1 = Study (L1+L2)`, `2 = Relax (L3)`, `3 = Full Bright (All 4)`.
- **Live On-Time & Energy Estimator (`V6`):** Tracks cumulative runtime per channel and estimates total watt-hours (assumes `9W` LED bulbs by default; configurable via `BULB_WATTS`).
- **Offline-First Reliability:** Manual touch control starts working immediately at boot, even if Wi-Fi or Blynk Cloud is unreachable. When Wi-Fi reconnects, the **ESP32 pushes its true physical state** up to Blynk.
- **Onboard Status LED (`GPIO 2`):** Blinking = offline / connecting; Solid ON = connected to Blynk.
- **Serial Monitor Debug CLI (`115200` baud):** Type `1`–`4`, `on`, `off`, `scene 0`–`3`, `status`, or `help`.

---

## Option A: Run Stage 2 Simulation in Wokwi (Control from Your Phone!)

First complete [docs/BLYNK_SETUP.md](../../docs/BLYNK_SETUP.md) so you have your `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, and `BLYNK_AUTH_TOKEN`.

1. Open [wokwi.com](https://wokwi.com) -> **New Project** -> **ESP32**.
2. Keep `#define WOKWI_SIM true` in [smart_lighting_panel.ino](smart_lighting_panel.ino) and paste its contents into Wokwi's **`sketch.ino`** tab.
3. Click the **`+` (Add File)** tab dropdown -> create **`secrets.h`** -> paste [secrets.example.h](secrets.example.h) and replace the `BLYNK_*` values with your real Blynk tokens (leave `WIFI_SSID` / `WIFI_PASS` as-is — Wokwi automatically uses `Wokwi-GUEST`).
4. Replace Wokwi's **`diagram.json`** tab with [diagram.json](diagram.json).
5. Open Wokwi's **Library Manager** tab (`+`) and add **`Blynk`** (or upload `libraries.txt` if using Wokwi CLI/VS Code).
6. Click the green **Play (`▶`)** button!
   - Watch the Serial Monitor log `[WiFi] Connecting to Wokwi-GUEST` -> `[Blynk] Connected!`.
   - Open the **Blynk IoT app** on your phone and toggle switches `V0`–`V5` — the simulated yellow LEDs will switch on/off live!
   - Click the blue pushbuttons in Wokwi (hold **Touch 1** for 2 seconds to trigger All Off) and watch your phone app update in real time.

---

## Option B: Flash the Real ESP32 Hardware (Arduino IDE)

1. Install **Arduino IDE 2.x** and add ESP32 board support:
   - **File -> Preferences -> Additional Boards Manager URLs:** add `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   - **Tools -> Board -> Boards Manager:** search `esp32` by Espressif Systems and install.
2. Install the **Blynk** library:
   - **Tools -> Manage Libraries:** search `Blynk` (by Volodymyr Shymanskyy) and install.
3. Create your local `secrets.h`:
   - Copy `secrets.example.h` to `secrets.h` in `firmware/smart_lighting_panel/`.
   - Fill in `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, `BLYNK_AUTH_TOKEN`, `WIFI_SSID`, and `WIFI_PASS`.
   - *(Tip: Use a **2.4 GHz** phone hotspot for college demos — ESP32 does not connect to 5 GHz Wi-Fi.)*
4. Open `firmware/smart_lighting_panel/smart_lighting_panel.ino` in Arduino IDE and change line 23 to:
   ```cpp
   #define WOKWI_SIM false
   ```
   *(This automatically switches to Active-LOW relays and reads `WIFI_SSID` / `WIFI_PASS` from `secrets.h`.)*
5. Select **Tools -> Board -> ESP32 Dev Module**, pick your USB `Port`, and click **Upload**.
6. Open **Tools -> Serial Monitor** at `115200` baud (with **Newline** or **Both NL & CR** line ending) to test CLI commands (`status`, `1`, `scene 1`, etc.).
