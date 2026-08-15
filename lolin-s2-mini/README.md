# LOLIN S2 Mini V1.0.0 CircuitPython LED Console

Self-contained CircuitPython 10.2.1 firmware for the LOLIN S2 Mini V1.0.0,
128x64 SSD1306 OLED, pushbutton, potentiometer, and MOSFET-driven LED strand.

## Install CircuitPython

Connect a USB-C data cable. Hold the `0` button, tap `RST`, then release `0` to
enter the ESP32-S2 ROM bootloader. On macOS, run:

```sh
cd lolin-s2-mini
make setup
make ports
make flash PORT=/dev/cu.usbmodemXXXX
```

Press `RST` after flashing. A `CIRCUITPY` drive should mount. Install the OLED
libraries and copy the application with:

```sh
make deploy
```

Override the mount when needed, for example `make deploy MOUNT=/media/$USER/CIRCUITPY`.
The firmware automatically runs `code.py` after it is copied.

The `.bin` is downloaded directly from the official CircuitPython LOLIN S2 Mini
release path and written at offset `0x0`. The firmware version can be overridden
with `make setup CP_VERSION=<version>`.

## Wiring

| Function | LOLIN S2 Mini pin |
|---|---|
| OLED SDA | IO33 |
| OLED SCL | IO35 |
| Button to GND | IO7 |
| Potentiometer wiper | IO4 |
| MOSFET gate signal | IO9 |

Connect the potentiometer outside terminals to `3V3` and `GND`. Use a
logic-level N-channel MOSFET, a 100-ohm series gate resistor, and a 10k
gate-to-GND pulldown for the strand. Join the external supply and board grounds.
Do not power an LED strand from an ESP32-S2 GPIO.

Press the button to cycle `OFF -> SOLID -> BLINK -> PULSE -> OFF`; the
potentiometer sets peak output. The OLED reports mode, peak level, and live
output. Some V1.0.0 boards have GPIO12 and GPIO13 reversed on the silkscreen;
this project does not use those pins.

## Test

Run the host-side waveform checks without connected hardware:

```sh
make test
```
