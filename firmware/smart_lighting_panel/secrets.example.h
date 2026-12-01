/*
 * Copy this file to "secrets.h" in the same folder and fill in your credentials.
 * "secrets.h" is listed in .gitignore so your tokens & Wi-Fi password are never pushed.
 *
 * Get BLYNK_* values from blynk.cloud -> Template -> Device Info (see docs/BLYNK_SETUP.md).
 */

#pragma once

#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Room Lighting Panel"
#define BLYNK_AUTH_TOKEN    "YOUR_DEVICE_AUTH_TOKEN"

// Used when WOKWI_SIM is set to false (real ESP32 hardware).
// Tip: Use your phone's 2.4 GHz hotspot for college demos (ESP32 does NOT support 5 GHz Wi-Fi).
#define WIFI_SSID           "YOUR_24GHZ_WIFI_NAME"
#define WIFI_PASS           "YOUR_WIFI_PASSWORD"
