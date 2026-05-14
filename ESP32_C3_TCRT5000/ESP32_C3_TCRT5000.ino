/*
  ESP32-C3 + TCRT5000 MVP

  This sketch reads a TCRT5000 reflective IR sensor module and prints
  analog/digital readings to Serial Monitor or Serial Plotter.

  Wiring defaults:
  - TCRT5000 VCC -> 3V3
  - TCRT5000 GND -> GND
  - TCRT5000 AO  -> GPIO4
  - TCRT5000 DO  -> GPIO3
*/

constexpr uint8_t ANALOG_PIN = 4;
constexpr uint8_t DIGITAL_PIN = 3;
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint16_t SAMPLE_INTERVAL_MS = 200;

// Set false if your module only has DO connected.
constexpr bool USE_ANALOG_INPUT = true;
constexpr bool USE_DIGITAL_INPUT = true;

// TCRT5000 modules vary. Tune this with Serial Plotter after testing.
constexpr int ANALOG_THRESHOLD = 1800;
constexpr bool DETECT_WHEN_ANALOG_BELOW_THRESHOLD = true;

// Many ESP32-C3 dev boards either define LED_BUILTIN or have no onboard LED.
#if defined(LED_BUILTIN)
constexpr int STATUS_LED_PIN = LED_BUILTIN;
#else
constexpr int STATUS_LED_PIN = -1;
#endif

uint32_t lastSampleAt = 0;

bool isDetectedFromAnalog(int rawValue) {
  if (DETECT_WHEN_ANALOG_BELOW_THRESHOLD) {
    return rawValue < ANALOG_THRESHOLD;
  }

  return rawValue > ANALOG_THRESHOLD;
}

void setStatusLed(bool detected) {
  if (STATUS_LED_PIN < 0) {
    return;
  }

  digitalWrite(STATUS_LED_PIN, detected ? HIGH : LOW);
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(300);

  if (USE_ANALOG_INPUT) {
    pinMode(ANALOG_PIN, INPUT);
    analogReadResolution(12);
    analogSetPinAttenuation(ANALOG_PIN, ADC_11db);
  }

  if (USE_DIGITAL_INPUT) {
    pinMode(DIGITAL_PIN, INPUT);
  }

  if (STATUS_LED_PIN >= 0) {
    pinMode(STATUS_LED_PIN, OUTPUT);
    setStatusLed(false);
  }

  Serial.println();
  Serial.println("ESP32-C3 TCRT5000 MVP started");
  Serial.println("raw,threshold,digital,detected");
}

void loop() {
  const uint32_t now = millis();
  if (now - lastSampleAt < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleAt = now;

  const int raw = USE_ANALOG_INPUT ? analogRead(ANALOG_PIN) : -1;
  const int digitalValue = USE_DIGITAL_INPUT ? digitalRead(DIGITAL_PIN) : -1;

  bool detected = false;
  if (USE_ANALOG_INPUT) {
    detected = isDetectedFromAnalog(raw);
  } else if (USE_DIGITAL_INPUT) {
    detected = digitalValue == LOW;
  }

  setStatusLed(detected);

  Serial.print(raw);
  Serial.print(',');
  Serial.print(ANALOG_THRESHOLD);
  Serial.print(',');
  Serial.print(digitalValue);
  Serial.print(',');
  Serial.println(detected ? 1 : 0);
}
