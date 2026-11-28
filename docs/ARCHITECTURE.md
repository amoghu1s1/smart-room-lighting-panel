# System Architecture

## Block Diagram

```mermaid
flowchart LR
    subgraph AC["AC Mains Side (230V AC — Isolated)"]
        MAINS["230V AC Input"] --> FUSE["Fuse (1A) + MOV"]
        FUSE --> PSU["HLK-PM01\n(AC-DC 5V 600mA)"]
        MAINS --> RELAY_AC["4-Ch Relay Contacts\n(COM / NO)"]
        RELAY_AC --> LOADS["4x Room Lights\n(Demo AC/DC Loads)"]
    end

    subgraph DC["Low-Voltage Control Side (5V / 3.3V)"]
        PSU -->|"5V + Bulk Cap"| RELAY_COIL["4-Ch Relay Coils\n(Optocoupler Isolated)"]
        PSU -->|"5V (VIN)"| ESP32["ESP32 Dev Board\n(3.3V LDO onboard)"]
        ESP32 -->|"3.3V"| TOUCH["4x TTP223\nCapacitive Touch Sensors"]
        TOUCH -->|"4x Digital IN"| ESP32
        ESP32 -->|"4x GPIO OUT"| RELAY_COIL
        RELAY_COIL -.->|"Optical Isolation"| RELAY_AC
    end

    subgraph CLOUD["IoT Layer"]
        ESP32 <-->|"Wi-Fi (Non-blocking)"| BLYNK["Blynk Cloud & Mobile App\n(V0, V1, V2, V3)"]
    end
```

## Control & State Sync Logic

To ensure the panel feels like a real, reliable wall switch:

1. **Single Source of Truth (ESP32):**
   - Each of the 4 channels has a boolean state `relayState[0..3]` maintained on the ESP32.
   - TTP223 sensors are used in **default Momentary mode** (output goes `HIGH` only while touched). The ESP32 detects a rising edge (with debounce, e.g., 50–100 ms) and **toggles** `relayState[i]`.
   - *Why Momentary mode instead of hardware Toggle mode?* Because if Blynk toggles a light remotely, a hardware-toggled TTP223 would go out of sync with the actual relay state. Handling toggle in ESP32 firmware guarantees touch and app are always in sync.
2. **Two-Way Blynk Sync:**
   - **Touch triggered:** ESP32 flips `relayState[i]` -> updates relay GPIO -> calls `Blynk.virtualWrite(Vi, relayState[i])` (only if connected).
   - **App triggered:** `BLYNK_WRITE(Vi)` receives `0` or `1` -> updates `relayState[i]` -> updates relay GPIO.
   - **On Boot / Reconnect:** `BLYNK_CONNECTED()` syncs state with Blynk (`Blynk.syncAll()` or pushes current local state, depending on desired power-loss behavior).
3. **Offline-First Reliability:**
   - Wi-Fi and Blynk connection management must be **non-blocking** (do not hang in `Blynk.begin()` forever if Wi-Fi is down).
   - Manual touch control works **immediately at boot**, even with zero Wi-Fi.

## Mechanical / Retrofit Concept

- **Front Plate (Laser-Cut Acrylic, 2–3 mm):** Clean matte/gloss acrylic panel with 4 laser-engraved switch icons. TTP223 sensor pads are mounted flush behind each icon so touching the acrylic triggers the capacitive sensor with zero exposed conductive parts.
- **Rear Enclosure (3D-Printed PLA/PETG):** Sized to retrofit into/onto a standard wall switch box (or a tabletop demo stand for the college evaluation), with an internal physical wall separating the AC mains terminals from the ESP32 and touch sensors.
