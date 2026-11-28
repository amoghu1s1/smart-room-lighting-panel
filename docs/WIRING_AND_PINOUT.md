# Wiring, Pinout & Safety Guide

## 1. Recommended ESP32 GPIO Pinout

Avoid ESP32 strapping pins (`GPIO0`, `GPIO2`, `GPIO12`, `GPIO15`) for relay outputs so relays do not chatter or prevent booting during power-up.

| Channel | Load | TTP223 Touch Input (`INPUT`) | Relay Output (`OUTPUT`) | Blynk Virtual Pin |
| :---: | :--- | :---: | :---: | :---: |
| **1** | Light 1 | `GPIO 32` | `GPIO 23` | `V0` |
| **2** | Light 2 | `GPIO 33` | `GPIO 22` | `V1` |
| **3** | Light 3 | `GPIO 25` | `GPIO 21` | `V2` |
| **4** | Light 4 | `GPIO 26` | `GPIO 19` | `V3` |

*(Optional Status LED: `GPIO 2` onboard LED for Wi-Fi status.)*

### Power Wiring
- **HLK-PM01 `+Vo` (5V)** -> Bulk capacitor (`470 µF – 1000 µF, 10V+` + `100 nF` ceramic) -> **ESP32 `VIN` / `5V`** AND **Relay Module `VCC` / `JD-VCC`**.
- **HLK-PM01 `-Vo` (GND)** -> Common `GND` for ESP32, Relay Module, and all 4× TTP223.
- **ESP32 `3V3`** -> `VCC` of all 4× TTP223 sensors *(keeps touch outputs at safe 3.3V logic for ESP32 GPIOs)*.

---

## 2. Important Hardware Gotchas

### A. HLK-PM01 Power Budget (Read Before Powering All 4 Relays!)
- The **HLK-PM01** is rated for **5V @ 600 mA (3W max)**.
- Approximate worst-case draw:
  - 4× 5V relays energized simultaneously: `4 × ~70 mA = ~280 mA`
  - ESP32 with Wi-Fi TX bursts: `~250–300 mA` peak
  - 4× TTP223 sensors: `< 2 mA`
  - **Total peak: ~530–580 mA** — very close to the 600 mA limit!
- **Mitigations:**
  1. Place a **470 µF–1000 µF electrolytic capacitor** + **100 nF ceramic capacitor** across the 5V rail near the ESP32 `VIN` pin to absorb Wi-Fi TX spikes.
  2. Test turning all 4 relays ON simultaneously while toggling from Blynk. If the ESP32 reboots (brownout), upgrade to a **5V 1A (HLK-5M05)** module or power relays cleanly with adequate capacitance.

### B. Active-LOW Relay Module Behavior
- Most 4-channel 5V optocoupler relay modules are **Active-LOW** (`LOW` = Relay ON, `HIGH` = Relay OFF).
- In firmware, initialize relay pins to `HIGH` **before** calling `pinMode(pin, OUTPUT)` so lights do not briefly flash ON during boot.
- Verify on the bench whether ESP32 3.3V `HIGH` cleanly turns OFF the optocoupler LED on your specific module.

### C. Capacitive Touch Through Acrylic
- Keep TTP223 pads **flat and pressed flush** against the rear of the acrylic faceplate (no air gap).
- Test with **2 mm or 3 mm acrylic** before final laser cutting. If sensitivity is too low through 3 mm acrylic, ensure no metal is near the pad or use 2 mm acrylic.

---

## 3. Mains AC Safety Checklist (Mandatory Before 230V Testing)

> [!CAUTION]
> **230V AC can be lethal.** Never work on a live circuit. Always unplug before touching any wire.

- [ ] **Develop & test firmware first on 5V USB power with low-voltage LEDs** (no AC connected).
- [ ] **Fuse:** Install a `500 mA` or `1 A` slow-blow fuse in series with the AC Live (`L`) input to the HLK-PM01.
- [ ] **Surge Protection:** Place a `10D471K` (or `07D471K`) MOV across `L` and `N` after the fuse.
- [ ] **Physical Isolation:** Keep AC tracks/wires separated from 5V/3.3V wires inside the 3D-printed enclosure (use an internal barrier wall + heat-shrink tubing on exposed solder joints).
- [ ] **Switch Live, Not Neutral:** Route the AC **Live (`L`)** wire through the relay `COM` and `NO` terminals so the light fixture is de-energized when switched OFF.
- [ ] **Faculty Sign-Off:** Have the IDEA Lab instructor inspect all AC connections before plugging into mains for the first time.
