#include <Arduino.h>
#include <TFT_eSPI.h>

#include "test_patterns.h"

namespace Pins {
constexpr uint8_t kButton = 32;
constexpr uint8_t kLedPwm = 26;
constexpr uint8_t kPotentiometer = 34;
constexpr uint8_t kDisplayBacklight = 23;
}  // namespace Pins

namespace Timing {
constexpr uint16_t kDebounceMs = 35;
constexpr uint16_t kDisplayPeriodMs = 80;
}  // namespace Timing

namespace Colors {
constexpr uint16_t kBackground = TFT_BLACK;
constexpr uint16_t kAccent = TFT_CYAN;
constexpr uint16_t kOutput = TFT_GREEN;
constexpr uint16_t kText = TFT_WHITE;
constexpr uint16_t kMuted = TFT_DARKGREY;
}  // namespace Colors

TFT_eSPI display;

TestPattern activePattern = TestPattern::kOff;
bool stableButtonState = HIGH;
bool lastButtonReading = HIGH;
uint32_t lastButtonChangeMs = 0;
uint32_t lastDisplayMs = 0;
uint32_t patternStartedMs = 0;
uint16_t filteredPot = 0;
uint8_t pwmValue = 0;
uint8_t outputValue = 0;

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
  filteredPot = static_cast<uint16_t>((filteredPot * 3UL + rawPot) / 4UL);
  pwmValue = static_cast<uint8_t>(map(filteredPot, 0, 1023, 0, 255));
  outputValue = patternOutput(activePattern, pwmValue, now - patternStartedMs);
  analogWrite(Pins::kLedPwm, outputValue);
}

void drawStaticDisplay() {
  display.fillScreen(Colors::kBackground);
  display.setTextColor(Colors::kAccent, Colors::kBackground);
  display.setTextDatum(TC_DATUM);
  display.drawString("LED STRAND TESTER", 240, 24, 4);
  display.drawFastHLine(20, 68, 440, Colors::kAccent);

  display.setTextColor(Colors::kMuted, Colors::kBackground);
  display.drawString("TEST MODE", 120, 92, 2);
  display.drawString("PEAK LEVEL", 360, 92, 2);
  display.drawString("BTN: MODE", 100, 285, 2);
  display.drawString("POT: LEVEL", 380, 285, 2);
  display.drawRect(30, 220, 420, 36, Colors::kMuted);
}

void drawDisplay() {
  const uint8_t percent = static_cast<uint8_t>(map(pwmValue, 0, 255, 0, 100));
  const uint16_t barWidth =
      static_cast<uint16_t>(map(outputValue, 0, 255, 0, 416));
  char percentText[8];
  snprintf(percentText, sizeof(percentText), "%3u%%", percent);

  display.fillRect(20, 115, 440, 82, Colors::kBackground);
  display.setTextDatum(TC_DATUM);
  display.setTextColor(Colors::kText, Colors::kBackground);
  display.drawString(patternName(activePattern), 120, 125, 4);
  display.drawString(percentText, 360, 125, 4);

  display.fillRect(32, 222, 416, 32, Colors::kBackground);
  if (barWidth > 0) {
    display.fillRect(32, 222, barWidth, 32, Colors::kOutput);
  }
}

void setup() {
  pinMode(Pins::kButton, INPUT_PULLUP);
  pinMode(Pins::kLedPwm, OUTPUT);
  pinMode(Pins::kDisplayBacklight, OUTPUT);
  digitalWrite(Pins::kDisplayBacklight, HIGH);
  analogReadResolution(10);
  analogWriteResolution(Pins::kLedPwm, 8);
  analogWrite(Pins::kLedPwm, 0);

  Serial.begin(115200);
  display.init();
  display.setRotation(1);
  filteredPot = analogRead(Pins::kPotentiometer);
  drawStaticDisplay();
  drawDisplay();

  Serial.println(F("WT32-SC01 LED strand tester ready"));
  Serial.println(F("Button cycles OFF/SOLID/BLINK/PULSE; pot sets peak level"));
  Serial.println(F("IO32=button, IO26=PWM, IO34=pot, IO23=display backlight"));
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
