# LOLIN S2 Mini v1.0.0 LED Strand Console

Self-contained firmware for a LOLIN S2 Mini v1.0.0 with a 128x64 SSD1306
I2C OLED, pushbutton, potentiometer, and MOSFET-driven analog LED strand.

## Controls

Press the button to cycle `OFF -> SOLID -> BLINK -> PULSE -> OFF`. The
potentiometer sets peak PWM brightness. The OLED shows the active mode and peak
percentage; its bar follows the instantaneous BLINK or PULSE output.

## Wiring

| Function | LOLIN S2 Mini pin |
|---|---|
| OLED SDA | IO33 |
| OLED SCL | IO35 |
| Button to GND | IO7 |
| Potentiometer wiper | IO4 |
| MOSFET gate signal | IO9 |

Connect the potentiometer outside terminals to `3V3` and `GND`. Connect a
logic-level N-channel MOSFET gate through 100 ohms to IO9, add a 10k gate-to-GND
pulldown, and join the strand supply ground to board ground. Do not power a
strand from an ESP32-S2 GPIO. The configured OLED address is `0x3C`.

## Build, test, and flash

Run all commands from this directory:

```sh
cd lolin-s2-mini
make test
make build
make flash PORT=/dev/cu.usbmodem-XXXX
```

Use `make ports` to find the serial port. Hold `0`, tap `RST`, and release `0`
if the board must be placed into its ROM bootloader before flashing.
