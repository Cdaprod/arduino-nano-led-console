#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

namespace Pins {
constexpr uint8_t kButton = 2;
constexpr uint8_t kLedPwm = 9;
constexpr uint8_t kPotentiometer = A0;
}  // namespace Pins

namespace Timing {
constexpr uint16_t kDebounceMs = 35;
constexpr uint16_t kDisplayPeriodMs = 80;
}  // namespace Timing

constexpr uint8_t kOledAddress = 0x3C;

// One-page buffer preserves most of the Nano's 2 KB SRAM for application state.
U8G2_SSD1306_128X64_NONAME_1_HW_I2C oled(
    U8G2_R0,
    U8X8_PIN_NONE);

bool ledEnabled = false;
bool stableButtonState = HIGH;
bool lastButtonReading = HIGH;
uint32_t lastButtonChangeMs = 0;
uint32_t lastDisplayMs = 0;
uint16_t filteredPot = 0;
uint8_t pwmValue = 0;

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
    ledEnabled = !ledEnabled;
  }
}

void updateBrightness() {
  const uint16_t rawPot = analogRead(Pins::kPotentiometer);

  // Integer exponential smoothing: 75% previous value, 25% new sample.
  filteredPot = static_cast<uint16_t>((filteredPot * 3UL + rawPot) / 4UL);
  pwmValue = static_cast<uint8_t>(map(filteredPot, 0, 1023, 0, 255));

  analogWrite(Pins::kLedPwm, ledEnabled ? pwmValue : 0);
}

void drawDisplayPage() {
  const uint8_t percent = static_cast<uint8_t>(map(pwmValue, 0, 255, 0, 100));
  const uint8_t barWidth = static_cast<uint8_t>(map(pwmValue, 0, 255, 0, 112));
  char percentText[8];
  snprintf(percentText, sizeof(percentText), "%3u%%", percent);

  oled.setFont(u8g2_font_6x12_tf);
  oled.drawStr(0, 11, "NANO LED CONTROL");
  oled.drawHLine(0, 14, 128);

  oled.setFont(u8g2_font_9x18B_tf);
  oled.drawStr(0, 34, ledEnabled ? "LED ON" : "LED OFF");

  oled.setFont(u8g2_font_6x12_tf);
  oled.drawStr(96, 33, percentText);

  oled.drawFrame(7, 43, 114, 12);
  if (ledEnabled && barWidth > 0) {
    oled.drawBox(8, 44, barWidth, 10);
  }

  oled.drawStr(1, 63, "BTN toggle | POT level");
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
  analogWrite(Pins::kLedPwm, 0);

  Serial.begin(115200);
  Wire.begin();
  oled.setI2CAddress(kOledAddress << 1);
  oled.begin();

  filteredPot = analogRead(Pins::kPotentiometer);
  drawDisplay();

  Serial.println(F("Nano LED console ready"));
  Serial.println(F("D2=button, D9=PWM, A0=pot, A4/A5=I2C OLED"));
}

void loop() {
  const uint32_t now = millis();

  updateButton(now);
  updateBrightness();

  if ((now - lastDisplayMs) >= Timing::kDisplayPeriodMs) {
    lastDisplayMs = now;
    drawDisplay();
  }
}
