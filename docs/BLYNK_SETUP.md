# Blynk IoT Setup Guide (Mobile App + Cloud Dashboard)

> Follow this step-by-step guide to configure **blynk.cloud** and the **Blynk IoT** mobile app for **Project 106 (Smart Room Lighting Control Panel)**.
> Our firmware uses **7 of 10** datastreams allowed on Blynk's free tier (`V0`–`V6`).

---

## Step 1: Create Your Blynk Account & Template

1. Go to [blynk.cloud](https://blynk.cloud) on your laptop and create a free account (or log in).
2. In the left sidebar, click **Developer Zone** (wrench icon) -> **My Templates** -> **+ New Template**.
3. Fill in:
   - **Name:** `Smart Room Lighting Panel`
   - **Hardware:** `ESP32`
   - **Connection Type:** `WiFi`
4. Click **Done**.

---

## Step 2: Create the 7 Datastreams (`V0`–`V6`)

Inside your new Template, open the **Datastreams** tab -> **+ New Datastream** -> **Virtual Pin**, and create these 7 datastreams **with exact Virtual Pin numbers**:

| Virtual Pin | Name | Data Type | Units | Min | Max | Default Value | Used For |
| :---: | :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **`V0`** | `Light 1` | Integer | None | `0` | `1` | `0` | Channel 1 ON/OFF switch |
| **`V1`** | `Light 2` | Integer | None | `0` | `1` | `0` | Channel 2 ON/OFF switch |
| **`V2`** | `Light 3` | Integer | None | `0` | `1` | `0` | Channel 3 ON/OFF switch |
| **`V3`** | `Light 4` | Integer | None | `0` | `1` | `0` | Channel 4 ON/OFF switch |
| **`V4`** | `Master All` | Integer | None | `0` | `1` | `0` | Turn all 4 lights ON/OFF together |
| **`V5`** | `Room Scene` | Integer | None | `0` | `3` | `0` | `0`=Off, `1`=Study, `2`=Relax, `3`=Full |
| **`V6`** | `Energy Used` | Double | None *(or custom `Wh`)* | `0` | `10000` | `0` | Live estimated watt-hours since boot |

> [!TIP]
> For `V6`, set **Decimals** (or formatting) to **`#.##`** so small live energy increments (`0.01 Wh`, `0.05 Wh`...) tick visibly upward during a short college demo!

---

## Step 3: Build the Web Dashboard (Optional, Great for Laptop Demo)

Still inside your Template, open the **Web Dashboard** tab and drag in:
1. **4× Switch widgets** -> click gear icon on each -> link to `Light 1 (V0)`, `Light 2 (V1)`, `Light 3 (V2)`, `Light 4 (V3)`.
2. **1× Switch widget** -> link to `Master All (V4)`.
3. **1× Segmented Switch** *(or Slider/Menu)* -> link to `Room Scene (V5)` with 4 options:
   - `0` -> **Off**
   - `1` -> **Study**
   - `2` -> **Relax**
   - `3` -> **Full**
4. **1× Label / Gauge widget** -> link to `Energy Used (V6)`, suffix ` Wh`.
5. Click **Save** (top right of the Template page).

---

## Step 4: Create a Device & Copy Your Credentials

1. In the left sidebar, click **Devices** (chip icon) -> **+ New Device** -> **From template**.
2. Select **`Smart Room Lighting Panel`**, give the device a name (e.g., `Room Panel 106`), and click **Create**.
3. Open **Device Info** (on the right panel) — you will see 3 lines like:
   ```cpp
   #define BLYNK_TEMPLATE_ID   "TMPLxxxxxxxxx"
   #define BLYNK_TEMPLATE_NAME "Smart Room Lighting Panel"
   #define BLYNK_AUTH_TOKEN    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
   ```
4. Copy those 3 lines into your gitignored `firmware/smart_lighting_panel/secrets.h` file (copied from [secrets.example.h](../firmware/smart_lighting_panel/secrets.example.h)) — or into the `secrets.h` tab in Wokwi.

> [!CAUTION]
> **Never commit `secrets.h` or share your `BLYNK_AUTH_TOKEN` publicly on GitHub!** Our `.gitignore` already protects `firmware/**/secrets.h`.

---

## Step 5: Set Up the Mobile App Dashboard

1. Install **Blynk IoT** on Android (Play Store) or iOS (App Store) and sign in with the **same account**.
2. Tap your device **`Room Panel 106`** -> tap the **Wrench (Developer) icon** in the top right to edit the mobile UI.
3. Add widgets from the Widget Box (`+`):
   - **4× Button widgets** (set Mode = **Switch**, link to `V0`, `V1`, `V2`, `V3`, label `Light 1`..`Light 4`).
   - **1× Button widget** (Mode = **Switch**, link to `V4`, label `All Lights`).
   - **1× Segmented Control** (link to `V5`, add 4 segments: `Off`=`0`, `Study`=`1`, `Relax`=`2`, `Full`=`3`).
   - **1× Value Display** (link to `V6`, formatting `0.00`, suffix ` Wh`, label `Est. Energy`).
4. Exit edit mode — your phone dashboard is ready!

---

## Quick Verification Checklist (Run with Wokwi or Hardware)

1. **Offline Touch Test:** Start Wokwi/ESP32 with Wi-Fi temporarily unavailable — touching switches 1–4 toggles the lights instantly (`GPIO 2` LED blinks).
2. **Blynk Connect Sync:** Once connected (`GPIO 2` LED turns solid ON), toggle Light 2 physically ON -> Blynk app `V1` flips ON automatically.
3. **Two-Way App Control:** Tap `Light 3` in the Blynk app -> Relay 3 turns ON in under 1 second.
4. **Long-Press All Off:** Hold Touch 1 for **2 seconds** -> all lights turn OFF and `V0`–`V5` reset in the app.
5. **Scenes & Energy:** Tap `Study` (`V5 = 1`) -> Lights 1 & 2 turn ON; wait ~15–20 seconds and watch `V6` (`Est. Energy`) tick up!
