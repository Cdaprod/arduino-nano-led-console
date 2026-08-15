"""LOLIN S2 Mini LED tester. Copy to CIRCUITPY as code.py with `make deploy`."""

import time

import adafruit_displayio_ssd1306
import analogio
import board
import busio
import digitalio
import displayio
import i2cdisplaybus
import pwmio
import terminalio
from adafruit_display_text import label

from patterns import next_pattern, pattern_output

BUTTON_PIN = board.IO7
PWM_PIN = board.IO9
POT_PIN = board.IO4
OLED_SDA = board.IO33
OLED_SCL = board.IO35
OLED_ADDRESS = 0x3C
DEBOUNCE_SECONDS = 0.035
DISPLAY_PERIOD_SECONDS = 0.08

button = digitalio.DigitalInOut(BUTTON_PIN)
button.switch_to_input(pull=digitalio.Pull.UP)
strand = pwmio.PWMOut(PWM_PIN, frequency=1000, duty_cycle=0)
potentiometer = analogio.AnalogIn(POT_PIN)

displayio.release_displays()
i2c = busio.I2C(OLED_SCL, OLED_SDA)
display_bus = i2cdisplaybus.I2CDisplay(i2c, device_address=OLED_ADDRESS)
display = adafruit_displayio_ssd1306.SSD1306(display_bus, width=128, height=64)
screen = displayio.Group()
title = label.Label(terminalio.FONT, text="LED STRAND TESTER", x=0, y=6)
mode_text = label.Label(terminalio.FONT, text="OFF", scale=2, x=0, y=28)
level_text = label.Label(terminalio.FONT, text="  0%", x=96, y=28)
output_text = label.Label(terminalio.FONT, text="OUT   0%", x=0, y=52)
screen.append(title)
screen.append(mode_text)
screen.append(level_text)
screen.append(output_text)
display.root_group = screen

active_pattern = "OFF"
pattern_started = time.monotonic()
last_reading = True
stable_button = True
last_change = pattern_started
last_display = 0.0
filtered_pot = potentiometer.value

while True:
    now = time.monotonic()
    reading = button.value
    if reading != last_reading:
        last_reading = reading
        last_change = now
    if now - last_change >= DEBOUNCE_SECONDS and reading != stable_button:
        stable_button = reading
        if not stable_button:
            active_pattern = next_pattern(active_pattern)
            pattern_started = now

    filtered_pot = (filtered_pot * 3 + potentiometer.value) // 4
    peak_level = filtered_pot * 255 // 65535
    elapsed_ms = int((now - pattern_started) * 1000)
    output_level = pattern_output(active_pattern, peak_level, elapsed_ms)
    strand.duty_cycle = output_level * 257

    if now - last_display >= DISPLAY_PERIOD_SECONDS:
        last_display = now
        mode_text.text = active_pattern
        level_text.text = "{:3d}%".format(peak_level * 100 // 255)
        output_text.text = "OUT {:3d}%".format(output_level * 100 // 255)
