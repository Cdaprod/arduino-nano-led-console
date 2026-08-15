"""Pure LED waveform helpers shared by CircuitPython and host tests."""

PATTERNS = ("OFF", "SOLID", "BLINK", "PULSE")
BLINK_PERIOD_MS = 1000
PULSE_PERIOD_MS = 2000


def next_pattern(pattern):
    """Return the next test name, wrapping back to OFF."""
    return PATTERNS[(PATTERNS.index(pattern) + 1) % len(PATTERNS)]


def pattern_output(pattern, level, elapsed_ms):
    """Return an 8-bit instantaneous output for a test and elapsed time."""
    if pattern == "SOLID":
        return level
    if pattern == "BLINK":
        return level if elapsed_ms % BLINK_PERIOD_MS < BLINK_PERIOD_MS // 2 else 0
    if pattern == "PULSE":
        position = elapsed_ms % PULSE_PERIOD_MS
        ramp = position if position < PULSE_PERIOD_MS // 2 else PULSE_PERIOD_MS - position
        return level * ramp * 2 // PULSE_PERIOD_MS
    return 0
