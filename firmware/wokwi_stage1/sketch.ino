/*
 * Smart Room Lighting Control Panel (Project ID: 106)
 * Stage 1: Offline Touch-to-Relay Control (Wokwi Simulation & Real Hardware)
 *
 * Pinout matches docs/WIRING_AND_PINOUT.md:
 *   Touch Inputs (TTP223 / Pushbuttons): GPIO 32, 33, 25, 26
 *   Relay Outputs (4-Channel Relay):     GPIO 23, 22, 21, 19
 */

#include <Arduino.h>

// ============================================================================
// Configuration
// ============================================================================

// Wokwi's wokwi-relay-module is Active-HIGH (set false in Wokwi).
// Most physical 4-channel optocoupler relay modules are Active-LOW (set true on real hardware).
#define RELAY_ACTIVE_LOW false

constexpr uint8_t NUM_CHANNELS = 4;
constexpr unsigned long DEBOUNCE_MS = 50;

const uint8_t TOUCH_PINS[NUM_CHANNELS] = {32, 33, 25, 26};
const uint8_t RELAY_PINS[NUM_CHANNELS] = {23, 22, 21, 19};

// ============================================================================
// State Tracking
// ============================================================================

bool lightState[NUM_CHANNELS]       = {false, false, false, false};
bool lastRawReading[NUM_CHANNELS]   = {false, false, false, false};
bool stableTouchState[NUM_CHANNELS] = {false, false, false, false};
unsigned long lastDebounceTime[NUM_CHANNELS] = {0, 0, 0, 0};

// ============================================================================
// Helper Functions
// ============================================================================

void applyRelay(uint8_t ch, bool on) {
  lightState[ch] = on;
  uint8_t pinLevel = RELAY_ACTIVE_LOW ? (on ? LOW : HIGH) : (on ? HIGH : LOW);
  digitalWrite(RELAY_PINS[ch], pinLevel);

  Serial.print("[Channel ");
  Serial.print(ch + 1);
  Serial.print("] Light ");
  Serial.print(ch + 1);
  Serial.println(on ? " -> ON" : " -> OFF");
}

void toggleLight(uint8_t ch) {
  applyRelay(ch, !lightState[ch]);
}

// ============================================================================
// Setup & Loop
// ============================================================================

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== Smart Room Lighting Control Panel (Stage 1: Offline) ===");

  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    // Initialize relay pin to OFF *before* setting OUTPUT to prevent boot flicker
    uint8_t offLevel = RELAY_ACTIVE_LOW ? HIGH : LOW;
    digitalWrite(RELAY_PINS[i], offLevel);
    pinMode(RELAY_PINS[i], OUTPUT);

    // INPUT_PULLDOWN keeps idle state LOW (matches TTP223 momentary output & Wokwi buttons)
    pinMode(TOUCH_PINS[i], INPUT_PULLDOWN);
  }

  Serial.println("Ready! Press any Touch button (1-4) to toggle its light.");
}

void loop() {
  unsigned long now = millis();

  for (uint8_t i = 0; i < NUM_CHANNELS; i++) {
    bool reading = (digitalRead(TOUCH_PINS[i]) == HIGH);

    // Reset debounce timer if raw signal changed
    if (reading != lastRawReading[i]) {
      lastDebounceTime[i] = now;
      lastRawReading[i] = reading;
    }

    // Accept state once stable for DEBOUNCE_MS
    if ((now - lastDebounceTime[i]) >= DEBOUNCE_MS) {
      if (reading != stableTouchState[i]) {
        stableTouchState[i] = reading;

        // Rising edge (finger just touched button) -> toggle light once
        if (stableTouchState[i] == true) {
          toggleLight(i);
        }
      }
    }
  }
}
