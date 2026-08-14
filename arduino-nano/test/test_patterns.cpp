// Host-side pattern tests. Example: make test
#include <assert.h>
#include <stdint.h>

#include "../src/test_patterns.h"

int main() {
  assert(nextPattern(TestPattern::kOff) == TestPattern::kSolid);
  assert(nextPattern(TestPattern::kPulse) == TestPattern::kOff);
  assert(patternOutput(TestPattern::kOff, 255, 0) == 0);
  assert(patternOutput(TestPattern::kSolid, 127, 9000) == 127);

  assert(patternOutput(TestPattern::kBlink, 200, 0) == 200);
  assert(patternOutput(TestPattern::kBlink, 200, 499) == 200);
  assert(patternOutput(TestPattern::kBlink, 200, 500) == 0);
  assert(patternOutput(TestPattern::kBlink, 200, 1000) == 200);

  assert(patternOutput(TestPattern::kPulse, 200, 0) == 0);
  assert(patternOutput(TestPattern::kPulse, 200, 500) == 100);
  assert(patternOutput(TestPattern::kPulse, 200, 1000) == 200);
  assert(patternOutput(TestPattern::kPulse, 200, 1500) == 100);
  assert(patternOutput(TestPattern::kPulse, 200, 2000) == 0);
  return 0;
}
