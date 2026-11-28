# Stage 1 Wokwi Simulation — Offline Touch-to-Relay

Run your real ESP32 C++ firmware in the browser in 30 seconds — zero hardware or accounts required!

## How to Run in Wokwi
1. Open **https://wokwi.com/projects/new/esp32** in your browser.
2. In the left editor, select the **`sketch.ino`** tab, delete the default code, and paste the full contents of [`sketch.ino`](sketch.ino).
3. Click the **`diagram.json`** tab, delete the default JSON, and paste the full contents of [`diagram.json`](diagram.json).
4. Click the green **Play ▶** button!

## What to Test
- Click **Touch 1** (blue button) -> Relay 1 activates, **Light 1** (yellow LED) turns **ON**, and the Serial Monitor prints `[Channel 1] Light 1 -> ON`.
- Click **Touch 1** again -> **Light 1** turns **OFF**.
- Hold a button down -> Notice it toggles only **once** (rising-edge debounce works!).
- Toggle all 4 lights independently.

## Moving From Wokwi to Real Hardware Later
- On real hardware, replace the 4 pushbuttons with your **4× TTP223 capacitive touch sensors** (`VCC -> 3V3`, `GND -> GND`, `I/O -> GPIO 32, 33, 25, 26`).
- Flip `#define RELAY_ACTIVE_LOW false` to `true` at the top of `sketch.ino` if your 4-channel relay module is Active-LOW (most optocoupler relay modules are).
