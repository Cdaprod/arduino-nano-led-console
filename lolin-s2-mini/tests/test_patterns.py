"""Host checks for the CircuitPython-compatible waveform helpers."""

import unittest

from patterns import next_pattern, pattern_output


class PatternTests(unittest.TestCase):
    def test_sequence_wraps(self):
        self.assertEqual(next_pattern("OFF"), "SOLID")
        self.assertEqual(next_pattern("PULSE"), "OFF")

    def test_static_patterns(self):
        self.assertEqual(pattern_output("OFF", 255, 0), 0)
        self.assertEqual(pattern_output("SOLID", 127, 9000), 127)

    def test_blink_edges(self):
        self.assertEqual(pattern_output("BLINK", 200, 499), 200)
        self.assertEqual(pattern_output("BLINK", 200, 500), 0)
        self.assertEqual(pattern_output("BLINK", 200, 1000), 200)

    def test_pulse_ramp(self):
        self.assertEqual(pattern_output("PULSE", 200, 0), 0)
        self.assertEqual(pattern_output("PULSE", 200, 500), 100)
        self.assertEqual(pattern_output("PULSE", 200, 1000), 200)
        self.assertEqual(pattern_output("PULSE", 200, 1500), 100)
        self.assertEqual(pattern_output("PULSE", 200, 2000), 0)


if __name__ == "__main__":
    unittest.main()
