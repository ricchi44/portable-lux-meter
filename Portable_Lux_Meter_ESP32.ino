/*
  Portable LDR-Based Light Monitoring System
  Board: ESP32
  Sensor: LDR voltage-divider (analog output)
  Display: 16x2 I2C LCD

  IMPORTANT:
  - This starter code assumes the LDR divider output is connected to GPIO 34.
  - Assumes a 16x2 I2C LCD at address 0x27. If blank, address may be 0x3F.
  - The displayed "estimated lux" is a rough mapped estimate, NOT calibrated lux.
  - Adjust wiring/pin settings to match your actual hardware.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration (common 16x2 I2C LCD)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ESP32 ADC pin
const int LDR_PIN = 34;

// Light-status threshold for raw ADC reading (tune after checking readings)
const int BRIGHT_THRESHOLD = 1800;

// Averaging to stabilize sensor readings
const int SAMPLE_COUNT = 10;

int readSmoothedADC() {
  long total = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    total += analogRead(LDR_PIN);
    delay(5);
  }
  return total / SAMPLE_COUNT;
}

void setup() {
  Serial.begin(115200);

  // ESP32 ADC setup
  analogReadResolution(12); // 0–4095
  pinMode(LDR_PIN, INPUT);

  // LCD setup
  Wire.begin();             // Default ESP32 I2C pins: SDA=21, SCL=22
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Portable Lux");
  lcd.setCursor(0, 1);
  lcd.print("Meter Starting");
  delay(1500);
  lcd.clear();
}

void loop() {
  int raw = readSmoothedADC();

  // Rough demonstration-only mapping to a 0–1000 scale.
  // Replace with calibration based on reference lux readings.
  int estimatedLux = map(raw, 0, 4095, 0, 1000);
  estimatedLux = constrain(estimatedLux, 0, 1000);

  // Status threshold; may need reversing/tuning depending on divider wiring.
  String lightStatus = (raw >= BRIGHT_THRESHOLD) ? "BRIGHT" : "DARK";

  Serial.print("ADC: ");
  Serial.print(raw);
  Serial.print(" | Estimated lux (uncalibrated): ");
  Serial.print(estimatedLux);
  Serial.print(" | Status: ");
  Serial.println(lightStatus);

  lcd.setCursor(0, 0);
  lcd.print("ADC:");
  lcd.print(raw);
  lcd.print("       "); // clear leftover digits

  lcd.setCursor(0, 1);
  lcd.print(lightStatus);
  lcd.print(" ~");
  lcd.print(estimatedLux);
  lcd.print(" lx   "); // clear leftover characters

  delay(500);
}
