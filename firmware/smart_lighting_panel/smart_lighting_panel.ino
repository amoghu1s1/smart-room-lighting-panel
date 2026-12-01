/*
 * Smart Room Lighting Control Panel (Project ID: 106)
 * Stage 2 / Production Firmware: Capacitive Touch + Relays + Non-Blocking Blynk IoT
 *
 * Features:
 *   - 4x Touch-to-Relay channels with 50 ms debounce (GPIO 32,33,25,26 -> GPIO 23,22,21,19)
 *   - Long-press Touch 1 (2 seconds) turns ALL lights OFF (short tap toggles Light 1)
 *   - Two-way Blynk IoT sync (V0-V3 individual lights, V4 Master All On/Off)
 *   - Room Scenes (V5: 0=All Off, 1=Study [L1+L2], 2=Relax [L3], 3=Full Bright [All 4])
 *   - Live On-Time & Estimated Energy Tracker (V6: cumulative Wh assuming BULB_WATTS per light)
 *   - Offline-first non-blocking Wi-Fi & Blynk reconnect (ESP32 local state wins on reconnect)
 *   - Onboard Status LED on GPIO 2 (blinking = offline/connecting, solid = connected to Blynk)
 *   - Serial Monitor CLI at 115200 baud (1-4, on, off, scene 0-3, status, help)
 *
 * Setup:
 *   1. Copy secrets.example.h -> secrets.h and fill in your Blynk & Wi-Fi credentials.
 *   2. Set WOKWI_SIM to true for Wokwi simulation, or false for real ESP32 hardware.
 */

// ============================================================================
// Mode Toggle (Change to false when flashing real ESP32 hardware!)
// ============================================================================
#define WOKWI_SIM true

// Send Blynk connection logs to Serial Monitor (helpful for debugging)
#define BLYNK_PRINT Serial

// Load BLYNK_TEMPLATE_ID, BLYNK_TEMPLATE_NAME, BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS
// IMPORTANT: Must appear BEFORE #include <BlynkSimpleEsp32.h>
#if defined(__has_include)
  #if __has_include("secrets.h")
    #include "secrets.h"
  #else
    #error "Missing secrets.h! Copy secrets.example.h to secrets.h and add your Blynk & Wi-Fi credentials."
  #endif
#else
  #include "secrets.h"
#endif

#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

// ============================================================================
// Hardware & Timing Configuration
// ============================================================================
#if WOKWI_SIM
  // Wokwi's wokwi-relay-module is Active-HIGH and uses Wokwi-GUEST open Wi-Fi
  constexpr bool RELAY_ACTIVE_LOW = false;
  #define ACTIVE_WIFI_SSID "Wokwi-GUEST"
  #define ACTIVE_WIFI_PASS ""
#else
  // Most physical 4-channel optocoupler relay modules are Active-LOW (LOW = ON).
  // Set to false only if your specific hardware relay turns ON with HIGH.
  constexpr bool RELAY_ACTIVE_LOW = true;
  #define ACTIVE_WIFI_SSID WIFI_SSID
  #define ACTIVE_WIFI_PASS WIFI_PASS
#endif

constexpr uint8_t NUM_CHANNELS = 4;
constexpr uint8_t NUM_SCENES   = 4;

// Pinout matches docs/WIRING_AND_PINOUT.md
const uint8_t TOUCH_PINS[NUM_CHANNELS] = {32, 33, 25, 26};
const uint8_t RELAY_PINS[NUM_CHANNELS] = {23, 22, 21, 19};
constexpr uint8_t STATUS_LED_PIN       = 2;

// Timing constants (milliseconds)
constexpr unsigned long DEBOUNCE_MS             = 50;
constexpr unsigned long LONG_PRESS_MS           = 2000;
constexpr unsigned long WIFI_RETRY_INTERVAL_MS  = 15000;
constexpr unsigned long BLYNK_RETRY_INTERVAL_MS = 5000;
constexpr unsigned long ENERGY_PUSH_INTERVAL_MS = 5000;
constexpr unsigned long LED_BLINK_INTERVAL_MS   = 500;

// Assumed wattage per light for software-only energy estimation (e.g., 9W LED bulb)
constexpr float BULB_WATTS = 9.0f;

// Room Scenes (V5): 0=All Off, 1=Study, 2=Relax, 3=Full Bright
const char* SCENE_NAMES[NUM_SCENES] = {"All Off", "Study", "Relax", "Full Bright"};
const bool SCENE_STATES[NUM_SCENES][NUM_CHANNELS] = {
  {false, false, false, false}, // 0: All Off
  {true,  true,  false, false}, // 1: Study (Light 1 + Light 2)
  {false, false, true,  false}, // 2: Relax (Light 3)
  {true,  true,  true,  true}   // 3: Full Bright (All 4)
};

// ============================================================================
// Runtime State
// ============================================================================
bool lightState[NUM_CHANNELS]       = {false, false, false, false};
bool lastRawReading[NUM_CHANNELS]   = {false, false, false, false};
bool stableTouchState[NUM_CHANNELS] = {false, false, false, false};
unsigned long lastDebounceTime[NUM_CHANNELS] = {0, 0, 0, 0};

// Long-press tracking for Touch 1 (Channel 0)
unsigned long touch1PressStartMs = 0;
bool touch1LongPressHandled      = false;

// Per-channel ON-time tracking (safe across long runs)
unsigned long channelOnStartMs[NUM_CHANNELS] = {0, 0, 0, 0};
uint64_t accumulatedOnMs[NUM_CHANNELS]       = {0, 0, 0, 0};

// Connectivity & periodic timers
bool blynkEnabled               = false;
bool wasBlynkConnected          = false;
unsigned long lastWifiRetryMs   = 0;
unsigned long lastBlynkRetryMs  = 0;
unsigned long lastEnergyPushMs  = 0;
unsigned long lastLedToggleMs   = 0;
bool statusLedState             = false;
double lastPushedEnergyWh       = -1.0;

// Non-blocking Serial CLI line buffer
constexpr size_t SERIAL_BUF_SIZE = 48;
char serialBuf[SERIAL_BUF_SIZE];
size_t serialIdx = 0;

// ============================================================================
// Energy & Timing Helpers
// ============================================================================
uint64_t getChannelOnMs(uint8_t ch, unsigned long now) {
  uint64_t total = accumulatedOnMs[ch];
  if (lightState[ch]) {
    total += (uint64_t)(now - channelOnStartMs[ch]);
  }
  return total;
}

double computeTotalEnergyWh(unsigned long now) {
  uint64_t totalMs = 0;
  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    totalMs += getChannelOnMs(i, now);
  }
  double rawWh = ((double)totalMs / 3600000.0) * (double)BULB_WATTS;
  return round(rawWh * 1000.0) / 1000.0;
}

// ============================================================================
// Relay, Scene & Blynk Sync Helpers
// ============================================================================
bool areAllLightsOn() {
  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    if (!lightState[i]) {
      return false;
    }
  }
  return true;
}

int8_t detectMatchingScene() {
  for (uint8_t s = 0; s < NUM_SCENES; s++) {
    bool matches = true;
    for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++) {
      if (lightState[ch] != SCENE_STATES[s][ch]) {
        matches = false;
        break;
      }
    }
    if (matches) {
      return (int8_t)s;
    }
  }
  return -1;
}

bool isBlynkReady() {
  return blynkEnabled && WiFi.status() == WL_CONNECTED && Blynk.connected();
}

void pushDerivedStatesToBlynk() {
  if (!isBlynkReady()) {
    return;
  }
  Blynk.virtualWrite(V4, areAllLightsOn() ? 1 : 0);
  int8_t scene = detectMatchingScene();
  if (scene >= 0) {
    Blynk.virtualWrite(V5, scene);
  }
}

void syncAllToBlynk(unsigned long now) {
  if (!isBlynkReady()) {
    return;
  }
  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    Blynk.virtualWrite(V0 + i, lightState[i] ? 1 : 0);
  }
  pushDerivedStatesToBlynk();

  double energyWh = computeTotalEnergyWh(now);
  Blynk.virtualWrite(V6, energyWh);
  lastPushedEnergyWh = energyWh;
  lastEnergyPushMs = now;
}

void driveRelayPin(uint8_t ch, bool on) {
  uint8_t pinLevel = RELAY_ACTIVE_LOW ? (on ? LOW : HIGH) : (on ? HIGH : LOW);
  digitalWrite(RELAY_PINS[ch], pinLevel);
}

bool setLightInternal(uint8_t ch, bool on, unsigned long now, const char* source) {
  if (ch >= NUM_CHANNELS || lightState[ch] == on) {
    return false;
  }

  // Finalize or start ON-time interval before flipping state
  if (lightState[ch]) {
    accumulatedOnMs[ch] += (uint64_t)(now - channelOnStartMs[ch]);
  } else {
    channelOnStartMs[ch] = now;
  }

  lightState[ch] = on;
  driveRelayPin(ch, on);

  Serial.print("[");
  Serial.print(source);
  Serial.print("] Light ");
  Serial.print(ch + 1);
  Serial.println(on ? " -> ON" : " -> OFF");

  return true;
}

void setSingleLight(uint8_t ch, bool on, bool pushToBlynk, const char* source) {
  unsigned long now = millis();
  if (!setLightInternal(ch, on, now, source)) {
    return;
  }
  if (pushToBlynk && isBlynkReady()) {
    Blynk.virtualWrite(V0 + ch, on ? 1 : 0);
    pushDerivedStatesToBlynk();
  }
}

bool applyChannelTargets(const bool targets[NUM_CHANNELS], bool pushToBlynk, const char* source) {
  unsigned long now = millis();
  bool anyChanged = false;
  bool blynkUp = pushToBlynk && isBlynkReady();

  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    if (setLightInternal(i, targets[i], now, source)) {
      anyChanged = true;
      if (blynkUp) {
        Blynk.virtualWrite(V0 + i, targets[i] ? 1 : 0);
      }
    }
  }
  return anyChanged;
}

void setAllLights(bool on, bool pushToBlynk, const char* source) {
  const bool targets[NUM_CHANNELS] = {on, on, on, on};
  if (applyChannelTargets(targets, pushToBlynk, source) && pushToBlynk) {
    pushDerivedStatesToBlynk();
  }
}

void applyScene(uint8_t sceneId, bool pushToBlynk, const char* source) {
  if (sceneId >= NUM_SCENES) {
    return;
  }
  Serial.print("[");
  Serial.print(source);
  Serial.print("] Scene -> ");
  Serial.println(SCENE_NAMES[sceneId]);

  applyChannelTargets(SCENE_STATES[sceneId], pushToBlynk, source);

  if (pushToBlynk && isBlynkReady()) {
    Blynk.virtualWrite(V4, areAllLightsOn() ? 1 : 0);
    Blynk.virtualWrite(V5, sceneId);
  }
}

// ============================================================================
// Blynk Callbacks
// ============================================================================
BLYNK_CONNECTED() {
  Serial.println("[Blynk] Connected! Pushing ESP32 local state -> Blynk Cloud.");
  syncAllToBlynk(millis());
}

void handleBlynkChannel(uint8_t ch, bool on) {
  setSingleLight(ch, on, true, "Blynk");
}

BLYNK_WRITE(V0) { handleBlynkChannel(0, param.asInt() != 0); }
BLYNK_WRITE(V1) { handleBlynkChannel(1, param.asInt() != 0); }
BLYNK_WRITE(V2) { handleBlynkChannel(2, param.asInt() != 0); }
BLYNK_WRITE(V3) { handleBlynkChannel(3, param.asInt() != 0); }

BLYNK_WRITE(V4) {
  bool target = (param.asInt() != 0);
  setAllLights(target, true, "Blynk Master");
}

BLYNK_WRITE(V5) {
  int sceneId = param.asInt();
  if (sceneId >= 0 && sceneId < NUM_SCENES) {
    applyScene((uint8_t)sceneId, true, "Blynk Scene");
  }
}

// ============================================================================
// Touch Input Polling (Non-Blocking Debounce + Touch 1 Long-Press All Off)
// ============================================================================
void pollTouchInputs(unsigned long now) {
  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    bool reading = (digitalRead(TOUCH_PINS[i]) == HIGH);

    if (reading != lastRawReading[i]) {
      lastDebounceTime[i] = now;
      lastRawReading[i] = reading;
    }

    if ((now - lastDebounceTime[i]) >= DEBOUNCE_MS) {
      if (reading != stableTouchState[i]) {
        stableTouchState[i] = reading;

        if (i == 0) {
          // Touch 1: short tap (<2s) toggles Light 1 on release;
          // holding >=2s triggers All Lights OFF.
          if (reading) {
            touch1PressStartMs = now;
            touch1LongPressHandled = false;
          } else if (!touch1LongPressHandled) {
            setSingleLight(0, !lightState[0], true, "Touch 1");
          }
        } else if (reading) {
          // Touch 2..4: toggle immediately on rising edge
          const char* labels[NUM_CHANNELS] = {"Touch 1", "Touch 2", "Touch 3", "Touch 4"};
          setSingleLight(i, !lightState[i], true, labels[i]);
        }
      }
    }
  }

  // Trigger All Off immediately once Touch 1 crosses LONG_PRESS_MS
  if (stableTouchState[0] && !touch1LongPressHandled &&
      (now - touch1PressStartMs) >= LONG_PRESS_MS) {
    touch1LongPressHandled = true;
    Serial.println("[Touch 1 Long Press] All Lights -> OFF");
    setAllLights(false, true, "Long Press");
  }
}

// ============================================================================
// Non-Blocking Connectivity, Energy Push & Status LED
// ============================================================================
bool hasConfiguredBlynkToken() {
  size_t len = strlen(BLYNK_AUTH_TOKEN);
  return (len > 0 && strncmp(BLYNK_AUTH_TOKEN, "YOUR_", 5) != 0);
}

void beginWifiConnection() {
  if (strlen(ACTIVE_WIFI_PASS) > 0) {
    WiFi.begin(ACTIVE_WIFI_SSID, ACTIVE_WIFI_PASS);
  } else {
    WiFi.begin(ACTIVE_WIFI_SSID);
  }
}

void initNetworking() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);

  Serial.print("[WiFi] Connecting to ");
  Serial.println(ACTIVE_WIFI_SSID);
  beginWifiConnection();
  lastWifiRetryMs = millis();

  if (hasConfiguredBlynkToken()) {
    Blynk.config(BLYNK_AUTH_TOKEN);
    blynkEnabled = true;
    Serial.println("[Blynk] Token configured. Touch control is active while connecting.");
  } else {
    blynkEnabled = false;
    Serial.println("[Blynk] Disabled: replace placeholder BLYNK_AUTH_TOKEN in secrets.h.");
  }
}

void serviceNetworking(unsigned long now) {
  wl_status_t wifiStatus = WiFi.status();

  if (wifiStatus != WL_CONNECTED) {
    wasBlynkConnected = false;
    if ((now - lastWifiRetryMs) >= WIFI_RETRY_INTERVAL_MS) {
      lastWifiRetryMs = now;
      Serial.println("[WiFi] Reconnecting in background...");
      WiFi.disconnect(false);
      beginWifiConnection();
    }
    return;
  }

  if (!blynkEnabled) {
    return;
  }

  if (Blynk.connected()) {
    wasBlynkConnected = true;
    Blynk.run();

    if ((now - lastEnergyPushMs) >= ENERGY_PUSH_INTERVAL_MS) {
      lastEnergyPushMs = now;
      double energyWh = computeTotalEnergyWh(now);
      if (fabs(energyWh - lastPushedEnergyWh) >= 0.001) {
        Blynk.virtualWrite(V6, energyWh);
        lastPushedEnergyWh = energyWh;
      }
    }
  } else {
    if (wasBlynkConnected) {
      wasBlynkConnected = false;
      Serial.println("[Blynk] Connection lost. Manual touch remains active.");
    }
    if ((now - lastBlynkRetryMs) >= BLYNK_RETRY_INTERVAL_MS) {
      lastBlynkRetryMs = now;
      Blynk.connect(1000);
    }
  }
}

void updateStatusLed(unsigned long now) {
  if (isBlynkReady()) {
    if (!statusLedState) {
      statusLedState = true;
      digitalWrite(STATUS_LED_PIN, HIGH);
    }
    return;
  }

  if ((now - lastLedToggleMs) >= LED_BLINK_INTERVAL_MS) {
    lastLedToggleMs = now;
    statusLedState = !statusLedState;
    digitalWrite(STATUS_LED_PIN, statusLedState ? HIGH : LOW);
  }
}

// ============================================================================
// Serial Monitor CLI
// ============================================================================
void printHelp() {
  Serial.println("\n--- Serial Commands ---");
  Serial.println("  1..4       : Toggle Light 1..4");
  Serial.println("  on / off   : Turn all lights ON / OFF");
  Serial.println("  scene 0..3 : 0=All Off, 1=Study, 2=Relax, 3=Full Bright");
  Serial.println("  status     : Show Wi-Fi, Blynk, relays & energy stats");
  Serial.println("  help       : Show this command list\n");
}

void printStatus() {
  unsigned long now = millis();
  Serial.println("\n=== Panel Status ===");
  Serial.print("Mode   : ");
  Serial.println(WOKWI_SIM ? "WOKWI_SIM (Active-HIGH relays)" : "REAL HARDWARE (Active-LOW relays)");

  Serial.print("Wi-Fi  : ");
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Connected (IP: ");
    Serial.print(WiFi.localIP());
    Serial.println(")");
  } else {
    Serial.println("Disconnected");
  }

  Serial.print("Blynk  : ");
  if (!blynkEnabled) {
    Serial.println("Disabled (placeholder token)");
  } else {
    Serial.println(Blynk.connected() ? "Connected" : "Offline / Retrying");
  }

  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    unsigned long secs = (unsigned long)(getChannelOnMs(i, now) / 1000ULL);
    Serial.print("  Light ");
    Serial.print(i + 1);
    Serial.print(" : ");
    Serial.print(lightState[i] ? "ON " : "OFF");
    Serial.print(" (On-time: ");
    Serial.print(secs);
    Serial.println(" s)");
  }

  int8_t scene = detectMatchingScene();
  Serial.print("Scene  : ");
  Serial.println(scene >= 0 ? SCENE_NAMES[scene] : "Custom");

  Serial.print("Energy : ");
  Serial.print(computeTotalEnergyWh(now), 3);
  Serial.print(" Wh (assuming ");
  Serial.print(BULB_WATTS, 0);
  Serial.println("W per bulb)\n");
}

void handleSerialCommand(char* cmd) {
  // Trim leading whitespace
  while (*cmd && isspace((unsigned char)*cmd)) {
    cmd++;
  }
  // Trim trailing whitespace
  size_t len = strlen(cmd);
  while (len > 0 && isspace((unsigned char)cmd[len - 1])) {
    cmd[--len] = '\0';
  }
  if (len == 0) {
    return;
  }

  // Lowercase in place
  for (size_t i = 0; i < len; i++) {
    cmd[i] = (char)tolower((unsigned char)cmd[i]);
  }

  if (len == 1 && cmd[0] >= '1' && cmd[0] <= '4') {
    uint8_t ch = (uint8_t)(cmd[0] - '1');
    setSingleLight(ch, !lightState[ch], true, "Serial");
  } else if (strcmp(cmd, "on") == 0) {
    setAllLights(true, true, "Serial");
  } else if (strcmp(cmd, "off") == 0) {
    setAllLights(false, true, "Serial");
  } else if (strncmp(cmd, "scene ", 6) == 0 && len == 7 && cmd[6] >= '0' && cmd[6] <= '3') {
    applyScene((uint8_t)(cmd[6] - '0'), true, "Serial");
  } else if (strcmp(cmd, "status") == 0) {
    printStatus();
  } else if (strcmp(cmd, "help") == 0 || strcmp(cmd, "?") == 0) {
    printHelp();
  } else {
    Serial.print("[Serial] Unknown command: '");
    Serial.print(cmd);
    Serial.println("'. Type 'help' for commands.");
  }
}

void pollSerialCli() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\r' || c == '\n') {
      if (serialIdx > 0) {
        serialBuf[serialIdx] = '\0';
        handleSerialCommand(serialBuf);
        serialIdx = 0;
      }
    } else if (serialIdx < SERIAL_BUF_SIZE - 1) {
      serialBuf[serialIdx++] = c;
    }
  }
}

// ============================================================================
// Setup & Main Loop
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== Smart Room Lighting Control Panel (Project 106) ===");

  // Initialize relay outputs to OFF *before* pinMode(OUTPUT) to avoid boot flicker
  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    driveRelayPin(i, false);
    pinMode(RELAY_PINS[i], OUTPUT);
    pinMode(TOUCH_PINS[i], INPUT_PULLDOWN);
  }

  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);

  initNetworking();
  printHelp();
  Serial.println("Ready! Touch pads work immediately, even while offline.");
}

void loop() {
  unsigned long now = millis();
  pollTouchInputs(now);
  pollSerialCli();
  serviceNetworking(now);
  updateStatusLed(now);
}
