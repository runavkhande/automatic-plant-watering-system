/*
  Automatic Plant Watering System - starter sketch
  Reconstructed from the supplied wiring diagram because the presentation
  files did not contain source code. Verify sensor polarity and relay trigger
  level on the actual hardware before connecting the pump.
*/

const byte MOISTURE_DO_PIN = 6;  // Comparator output from soil sensor module
const byte RELAY_PIN = 3;        // Relay module input

// Adjust these after testing your modules:
const byte DRY_STATE = HIGH;       // Sensor output level when soil is dry
const byte RELAY_ON_STATE = LOW;   // Many relay boards are active LOW

const unsigned long MAX_PUMP_RUN_MS = 30000UL;
const unsigned long SAMPLE_INTERVAL_MS = 250UL;
const byte REQUIRED_STABLE_SAMPLES = 4;

bool pumpRunning = false;
unsigned long pumpStartedAt = 0;
unsigned long lastSampleAt = 0;
bool candidateSoilIsDry = false;
bool sensorStateInitialized = false;
byte stableSampleCount = 0;

void setPump(bool on) {
  digitalWrite(RELAY_PIN, on ? RELAY_ON_STATE : !RELAY_ON_STATE);
  pumpRunning = on;
  if (on) pumpStartedAt = millis();
  Serial.println(on ? "Pump ON" : "Pump OFF");
}

void setup() {
  Serial.begin(9600);
  pinMode(MOISTURE_DO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);
  Serial.println("Automatic plant watering system ready");
  Serial.println("Calibrate the sensor module and confirm DRY_STATE before use.");
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSampleAt >= SAMPLE_INTERVAL_MS) {
    lastSampleAt = now;
    const byte moistureState = digitalRead(MOISTURE_DO_PIN);
    const bool rawSoilIsDry = (moistureState == DRY_STATE);

    if (!sensorStateInitialized || rawSoilIsDry != candidateSoilIsDry) {
      candidateSoilIsDry = rawSoilIsDry;
      stableSampleCount = 1;
      sensorStateInitialized = true;
    } else if (stableSampleCount < REQUIRED_STABLE_SAMPLES) {
      ++stableSampleCount;
    }

    Serial.print("Sensor DO: ");
    Serial.print(moistureState == HIGH ? "HIGH" : "LOW");
    Serial.print(" | Soil: ");
    if (stableSampleCount < REQUIRED_STABLE_SAMPLES) {
      Serial.println("sensor settling");
      if (pumpRunning) setPump(false);
    } else {
      Serial.println(candidateSoilIsDry ? "DRY" : "WET / above threshold");

      if (candidateSoilIsDry && !pumpRunning) setPump(true);
      if (!candidateSoilIsDry && pumpRunning) setPump(false);
    }
  }

  // Fail-safe: stop the pump if the sensor never changes state.
  if (pumpRunning && now - pumpStartedAt >= MAX_PUMP_RUN_MS) {
    setPump(false);
    Serial.println("Maximum pump run time reached; check soil and sensor.");
  }
}

