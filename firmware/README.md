# Firmware (`firmware/`)

ESP32 firmware for the **Smart Room Lighting Control Panel**.

## Planned Features
- 4× TTP223 capacitive touch inputs with software debouncing and edge-triggered toggle
- 4× Relay outputs (Active-LOW safe boot initialization)
- Two-way sync with **Blynk IoT** (`V0`–`V3`)
- Non-blocking Wi-Fi & Blynk reconnection (manual touch works even when offline)
- Optional NVS (`Preferences`) state persistence across power cycles

## Setup
- Toolchain: Arduino IDE or PlatformIO *(to be finalized by Firmware Engineer)*
- Keep Wi-Fi credentials and `BLYNK_AUTH_TOKEN` in a gitignored `secrets.h` file.
