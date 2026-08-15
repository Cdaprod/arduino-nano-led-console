#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

#include "test_patterns.h"

namespace Pins {
constexpr uint8_t kButton = 2;
constexpr uint8_t kLedPwm = 9;
constexpr uint8_t kPotentiometer = A0;
}  // namespace Pins

namespace Timing {
constexpr uint16_t kDebounceMs = 35;
constexpr uint16_t kDisplayPeriodMs = 80;
constexpr uint16_t kStartupMessageMs = 1200;
}  // namespace Timing

constexpr uint8_t kOledAddress = 0x3C;

// Narrow 0.91" OLED:
// - SSD1306-compatible
// - 128x32
// - hardware I2C
// - page-buffered to conserve Nano SRAM
U8G2_SSD1306_128X32_UNIVISION_1_HW_I2C oled(
    U8G2_R0,
    U8X8_PIN_NONE);

TestPattern activePattern = TestPattern::kOff;

bool stableButtonState = HIGH;
bool lastButtonReading = HIGH;

uint32_t lastButtonChangeMs = 0;
uint32_t lastDisplayMs = 0;
uint32_t patternStartedMs = 0;

uint16_t filteredPot = 0;

uint8_t pwmValue = 0;
uint8_t outputValue = 0;

bool oledDetected = false;

// ---------------------------------------------------------
// I2C
// ---------------------------------------------------------

bool probeI2C(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

void scanI2C() {
  Serial.println(F("I2C scan:"));

  uint8_t found = 0;

  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    const uint8_t error = Wire.endTransmission();

    if (error == 0) {
      Serial.print(F("  Found device at 0x"));

      if (address < 0x10) {
        Serial.print('0');
      }

      Serial.println(address, HEX);
      ++found;
    }
  }

  if (found == 0) {
    Serial.println(F("  No I2C devices found"));
  }

  Serial.println();
}

// ---------------------------------------------------------
// Button
// ---------------------------------------------------------

void updateButton(uint32_t now) {
  const bool reading = digitalRead(Pins::kButton);

  if (reading != lastButtonReading) {
    lastButtonChangeMs = now;
    lastButtonReading = reading;
  }

  if ((now - lastButtonChangeMs) < Timing::kDebounceMs) {
    return;
  }

  if (reading == stableButtonState) {
    return;
  }

  stableButtonState = reading;

  if (stableButtonState == LOW) {
    activePattern = nextPattern(activePattern);
    patternStartedMs = now;

    Serial.print(F("Test pattern: "));
    Serial.println(patternName(activePattern));
  }
}

// ---------------------------------------------------------
// Potentiometer + PWM output
// ---------------------------------------------------------

void updateOutput(uint32_t now) {
  const uint16_t rawPot = analogRead(Pins::kPotentiometer);

  // Integer exponential smoothing:
  // 75% previous value
  // 25% new sample
  filteredPot =
      static_cast<uint16_t>(
          (filteredPot * 3UL + rawPot) / 4UL);

  pwmValue =
      static_cast<uint8_t>(
          map(filteredPot, 0, 1023, 0, 255));

  outputValue =
      patternOutput(
          activePattern,
          pwmValue,
          now - patternStartedMs);

  analogWrite(Pins::kLedPwm, outputValue);
}

// ---------------------------------------------------------
// OLED UI
// ---------------------------------------------------------

void drawStartupPage() {
  oled.setFont(u8g2_font_6x12_tf);

  oled.drawStr(0, 11, "LED TESTER");

  oled.setFont(u8g2_font_5x7_tf);
  oled.drawStr(0, 22, "OLED 128x32");

  oled.drawStr(
      0,
      31,
      oledDetected ? "I2C 0x3C OK" : "I2C NOT FOUND");
}

void drawStartup() {
  if (!oledDetected) {
    return;
  }

  oled.firstPage();

  do {
    drawStartupPage();
  } while (oled.nextPage());
}

void drawDisplayPage() {
  const uint8_t percent =
      static_cast<uint8_t>(
          map(pwmValue, 0, 255, 0, 100));

  const uint8_t barWidth =
      static_cast<uint8_t>(
          map(outputValue, 0, 255, 0, 124));

  char percentText[8];

  snprintf(
      percentText,
      sizeof(percentText),
      "%3u%%",
      percent);

  // -------------------------
  // Top status row
  // -------------------------

  oled.setFont(u8g2_font_5x7_tf);

  oled.drawStr(0, 7, "LED TEST");

  oled.drawStr(98, 7, percentText);

  oled.drawHLine(0, 9, 128);

  // -------------------------
  // Active pattern
  // -------------------------

  oled.setFont(u8g2_font_7x13B_tf);

  oled.drawStr(
      0,
      22,
      patternName(activePattern));

  // -------------------------
  // Output intensity bar
  // -------------------------

  oled.drawFrame(
      1,
      25,
      126,
      7);

  if (barWidth > 0) {
    oled.drawBox(
        2,
        26,
        barWidth,
        5);
  }
}

void drawDisplay() {
  if (!oledDetected) {
    return;
  }

  oled.firstPage();

  do {
    drawDisplayPage();
  } while (oled.nextPage());
}

// ---------------------------------------------------------
// Serial diagnostics
// ---------------------------------------------------------

void printStartupDiagnostics() {
  Serial.println();
  Serial.println(F("================================"));
  Serial.println(F("Arduino Nano LED Strand Tester"));
  Serial.println(F("================================"));

  Serial.println(F("Pins:"));
  Serial.println(F("  D2  = button"));
  Serial.println(F("  D9  = LED PWM"));
  Serial.println(F("  A0  = potentiometer"));
  Serial.println(F("  A4  = I2C SDA"));
  Serial.println(F("  A5  = I2C SCL"));

  Serial.println();

  Serial.print(F("Configured OLED address: 0x"));
  Serial.println(kOledAddress, HEX);

  Serial.print(F("OLED probe: "));

  if (oledDetected) {
    Serial.println(F("FOUND"));
  } else {
    Serial.println(F("NOT FOUND"));
  }

  Serial.println();

  Serial.println(
      F("Button: OFF -> SOLID -> BLINK -> PULSE -> OFF"));

  Serial.println(
      F("Potentiometer: controls peak PWM level"));

  Serial.println();
}

// ---------------------------------------------------------
// Setup
// ---------------------------------------------------------

void setup() {
  pinMode(
      Pins::kButton,
      INPUT_PULLUP);

  pinMode(
      Pins::kLedPwm,
      OUTPUT);

  analogWrite(
      Pins::kLedPwm,
      0);

  Serial.begin(115200);

  // Give the USB serial connection a brief moment to settle.
  delay(250);

  Wire.begin();

  // Start conservatively at standard I2C speed.
  Wire.setClock(100000UL);

  // First run a complete scan so we're not blindly assuming 0x3C.
  scanI2C();

  oledDetected =
      probeI2C(kOledAddress);

  printStartupDiagnostics();

  if (oledDetected) {
    // U8g2 expects the 8-bit form of the I2C address.
    oled.setI2CAddress(
        kOledAddress << 1);

    oled.begin();

    drawStartup();

    delay(
        Timing::kStartupMessageMs);
  } else {
    Serial.println(
        F("OLED disabled because 0x3C did not respond."));

    Serial.println(
        F("Check GND/VCC/SCL/SDA wiring or use address shown by scanner."));

    Serial.println();
  }

  filteredPot =
      analogRead(Pins::kPotentiometer);

  patternStartedMs =
      millis();

  drawDisplay();

  Serial.println(
      F("Nano LED strand tester ready"));
}

// ---------------------------------------------------------
// Main loop
// ---------------------------------------------------------

void loop() {
  const uint32_t now =
      millis();

  updateButton(now);

  updateOutput(now);

  if ((now - lastDisplayMs) >=
      Timing::kDisplayPeriodMs) {

    lastDisplayMs = now;

    drawDisplay();
  }
}