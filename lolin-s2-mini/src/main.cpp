#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

#include "test_patterns.h"

namespace Pins {
constexpr uint8_t kButton = 7;
constexpr uint8_t kLedPwm = 9;
constexpr uint8_t kPotentiometer = 4;
constexpr uint8_t kOledSda = 33;
constexpr uint8_t kOledScl = 35;
}  // namespace Pins

namespace Timing {
constexpr uint16_t kDebounceMs = 35;
constexpr uint16_t kDisplayPeriodMs = 80;
}  // namespace Timing

constexpr uint8_t kOledAddress = 0x3C;

// A one-page buffer keeps display updates lightweight and deterministic.
U8G2_SSD1306_128X64_NONAME_1_HW_I2C oled(
    U8G2_R0,
    U8X8_PIN_NONE);

TestPattern activePattern = TestPattern::kOff;
bool stableButtonState = HIGH;
bool lastButtonReading = HIGH;
uint32_t lastButtonChangeMs = 0;
uint32_t lastDisplayMs = 0;
uint16_t filteredPot = 0;
uint8_t pwmValue = 0;
uint8_t outputValue = 0;
uint32_t patternStartedMs = 0;

void updateButton(uint32_t now) {
  const bool reading = digitalRead(Pins::kButton);

  if (reading != lastButtonReading) {
    lastButtonChangeMs = now;
    lastButtonReading = reading;
  }

  if ((now - lastButtonChangeMs) < Timing::kDebounceMs ||
      reading == stableButtonState) {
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

void updateOutput(uint32_t now) {
  const uint16_t rawPot = analogRead(Pins::kPotentiometer);

  // Integer exponential smoothing: 75% previous value, 25% new sample.
  filteredPot = static_cast<uint16_t>((filteredPot * 3UL + rawPot) / 4UL);
  pwmValue = static_cast<uint8_t>(map(filteredPot, 0, 1023, 0, 255));

  outputValue = patternOutput(activePattern, pwmValue, now - patternStartedMs);
  analogWrite(Pins::kLedPwm, outputValue);
}

void drawDisplayPage() {
  const uint8_t percent = static_cast<uint8_t>(map(pwmValue, 0, 255, 0, 100));
  const uint8_t barWidth = static_cast<uint8_t>(map(outputValue, 0, 255, 0, 112));
  char percentText[8];
  snprintf(percentText, sizeof(percentText), "%3u%%", percent);

  oled.setFont(u8g2_font_6x12_tf);
  oled.drawStr(0, 11, "LED STRAND TESTER");
  oled.drawHLine(0, 14, 128);

  oled.setFont(u8g2_font_9x18B_tf);
  oled.drawStr(0, 34, patternName(activePattern));

  oled.setFont(u8g2_font_6x12_tf);
  oled.drawStr(96, 33, percentText);

  oled.drawFrame(7, 43, 114, 12);
  if (barWidth > 0) {
    oled.drawBox(8, 44, barWidth, 10);
  }

  oled.drawStr(1, 63, "BTN mode | POT level");
}

void drawDisplay() {
  oled.firstPage();
  do {
    drawDisplayPage();
  } while (oled.nextPage());
}

void setup() {
  pinMode(Pins::kButton, INPUT_PULLUP);
  pinMode(Pins::kLedPwm, OUTPUT);
  analogReadResolution(10);
  analogWriteResolution(Pins::kLedPwm, 8);
  analogWrite(Pins::kLedPwm, 0);

  Serial.begin(115200);
  Wire.begin(Pins::kOledSda, Pins::kOledScl);
  oled.setI2CAddress(kOledAddress << 1);
  oled.begin();

  filteredPot = analogRead(Pins::kPotentiometer);
  drawDisplay();

  Serial.println(F("LOLIN S2 Mini LED strand tester ready"));
  Serial.println(F("Button cycles OFF/SOLID/BLINK/PULSE; pot sets peak level"));
  Serial.println(F("IO7=button, IO9=PWM, IO4=pot, IO33/35=I2C OLED"));
}

void loop() {
  const uint32_t now = millis();

  updateButton(now);
  updateOutput(now);

  if ((now - lastDisplayMs) >= Timing::kDisplayPeriodMs) {
    lastDisplayMs = now;
    drawDisplay();
  }
}
