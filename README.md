# Smart Room Lighting Control Panel (Project ID: 106)

A retrofit smart wall switch panel that lets you control up to 4 room lights both **manually via capacitive touch** and **remotely via the Blynk IoT app**, with real-time two-way state sync and full offline manual fallback.

## Project Spec

| Field | Details |
| :--- | :--- |
| **Project ID** | `106` |
| **Project Title** | Smart Room Lighting Control Panel |
| **Fabrication & CAD Stack** | Laser-cut wall switch plate (acrylic), 3D-printed mounting box |
| **Electronics & Software Stack** | ESP32, 4-Channel 5V Relay Module (Optocoupler) / Relay Array PCB, 4× TTP223 Capacitive Touch Sensors, HLK-PM01 AC-DC 5V Module, Blynk IoT |
| **Key Innovation Deliverable** | Retrofit touch panel controlling home lights manually & via IoT app |

## Repository Structure

```text
idealab/
├── README.md                  # Project overview & quick links
├── docs/
│   ├── BEGINNER_GUIDE.md      # Plain-English guide & step-by-step build roadmap
│   ├── ARCHITECTURE.md        # System block diagram, state sync flow & design decisions
│   ├── WIRING_AND_PINOUT.md   # ESP32 GPIO map, power notes & AC mains safety checklist
│   ├── HARDWARE_INTEGRATION.md # Step-by-step bench bring-up, assembly & 230V demo rig guide
│   ├── BLYNK_SETUP.md         # Step-by-step Blynk Cloud & mobile app setup (V0-V6)
│   └── BOM.md                 # Components on hand + recommended additional safety/assembly parts
├── firmware/
│   ├── smart_lighting_panel/  # Unified ESP32 + Blynk IoT firmware (Wokwi Stage 2 & hardware)
│   └── wokwi_stage1/          # Offline Stage 1 touch-to-relay Wokwi backup
├── sim/
│   └── index.html             # Interactive 3D room, exploded enclosure & Blynk simulator
├── hardware/                  # Schematics, PCB layout (KiCad / EasyEDA)
└── cad/                       # Laser-cut faceplate (SVG/DXF) & 3D mounting box (STEP/STL)
```

## Documentation Index

- **[Beginner's Complete Guide](docs/BEGINNER_GUIDE.md)** — Plain-English explanation of what we're building, what each component does, and the step-by-step build roadmap.
- **[System Architecture](docs/ARCHITECTURE.md)** — Hardware/software architecture, two-way touch/app sync, and offline behavior.
- **[Wiring, Pinout & Safety](docs/WIRING_AND_PINOUT.md)** — Safe ESP32 GPIO assignments, HLK-PM01 power budget warnings, and mains AC safety rules.
- **[Hardware Integration & Assembly Guide](docs/HARDWARE_INTEGRATION.md)** — Phase-by-phase guide to wire, bench-test, enclose, and integrate the firmware with real hardware & 230V AC demo bulbs.
- **[Blynk IoT Setup Guide](docs/BLYNK_SETUP.md)** — Step-by-step guide to configure datastreams `V0`–`V6`, mobile dashboard, and `secrets.h`.
- **[Bill of Materials (BOM)](docs/BOM.md)** — What we already have vs. what else we need to procure/fabricate.
- **[Firmware Guide](firmware/smart_lighting_panel/README.md)** — Running Stage 2 in Wokwi or flashing the real ESP32 in Arduino IDE.
- **[Interactive 3D Simulator](sim/index.html)** — Open directly in any browser to test the 3D enclosure (X-Ray & Exploded views), touch faceplate, room lights, and Blynk app sync.
