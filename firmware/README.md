# Firmware (`firmware/`)

ESP32 firmware for the **Smart Room Lighting Control Panel** (Arduino IDE / `.ino` + `secrets.h`).

## Sketches

| Folder | Purpose | Status |
| :--- | :--- | :--- |
| **[`smart_lighting_panel/`](smart_lighting_panel/)** | **Main unified firmware** — Touch + Relays + Long-Press All Off + Blynk IoT two-way sync (`V0`–`V6`), Scenes, Energy Tracker & Serial CLI (`#define WOKWI_SIM` switches between Wokwi and real hardware) | Ready |
| **[`wokwi_stage1/`](wokwi_stage1/)** | **Offline Stage 1 backup** — Touch-to-relay simulation with zero Wi-Fi/Blynk dependencies | Verified in Wokwi |

## Implemented Features (`smart_lighting_panel`)
- 4× TTP223 capacitive touch inputs with `50 ms` debounce + Touch 1 long-press (`2 s`) **All Lights OFF** gesture
- Safe boot initialization (all lights start OFF before `pinMode(..., OUTPUT)` to avoid boot flicker)
- Two-way sync with **Blynk IoT** (`V0`–`V3` lights, `V4` Master All On/Off, `V5` Room Scenes, `V6` Estimated Energy Wh)
- Non-blocking Wi-Fi & Blynk reconnection (**ESP32 local state wins** on reconnect; manual touch works immediately offline)
- Onboard `GPIO 2` Wi-Fi/Blynk status LED + `115200` baud Serial Monitor test CLI

## Setup
- Follow **[docs/BLYNK_SETUP.md](../docs/BLYNK_SETUP.md)** and **[smart_lighting_panel/README.md](smart_lighting_panel/README.md)**.
- Keep Wi-Fi credentials and `BLYNK_AUTH_TOKEN` in a gitignored `secrets.h` file (copy from `secrets.example.h`).
