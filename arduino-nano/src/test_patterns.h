#pragma once

#include <stdint.h>

enum class TestPattern : uint8_t {
  kOff,
  kSolid,
  kBlink,
  kPulse,
  kCount,
};

constexpr uint16_t kBlinkPeriodMs = 1000;
constexpr uint16_t kPulsePeriodMs = 2000;

inline TestPattern nextPattern(TestPattern pattern) {
  const uint8_t next = (static_cast<uint8_t>(pattern) + 1U) %
                       static_cast<uint8_t>(TestPattern::kCount);
  return static_cast<TestPattern>(next);
}

inline const char* patternName(TestPattern pattern) {
  switch (pattern) {
    case TestPattern::kOff:
      return "OFF";
    case TestPattern::kSolid:
      return "SOLID";
    case TestPattern::kBlink:
      return "BLINK";
    case TestPattern::kPulse:
      return "PULSE";
    default:
      return "UNKNOWN";
  }
}

inline uint8_t patternOutput(TestPattern pattern, uint8_t level,
                             uint32_t elapsedMs) {
  switch (pattern) {
    case TestPattern::kSolid:
      return level;
    case TestPattern::kBlink:
      return (elapsedMs % kBlinkPeriodMs) < (kBlinkPeriodMs / 2U) ? level : 0;
    case TestPattern::kPulse: {
      const uint16_t position = elapsedMs % kPulsePeriodMs;
      const uint16_t ramp = position < (kPulsePeriodMs / 2U)
                                ? position
                                : kPulsePeriodMs - position;
      return static_cast<uint8_t>((static_cast<uint32_t>(level) * ramp * 2U) /
                                  kPulsePeriodMs);
    }
    case TestPattern::kOff:
    default:
      return 0;
  }
}
