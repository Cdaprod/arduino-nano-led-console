# WT32-SC01 LED Strand Console

Self-contained firmware for the original WT32-SC01 ESP32 board and its built-in
3.5-inch 480x320 ST7796 display. External controls adjust a MOSFET-driven analog
LED strand while the built-in display reports the selected test and live output.
An ESPUI control panel provides the same mode selection and an optional web PWM
level from a phone or computer connected directly to the board.

This project targets the original **WT32-SC01**, not the pin-incompatible
WT32-SC01 Plus.

## Controls and wiring

Press the button to cycle `OFF -> SOLID -> BLINK -> PULSE -> OFF`. Turn the
potentiometer to set peak PWM brightness.

## ESPUI control panel

After boot, connect to the open Wi-Fi access point `WT32-SC01-Tester` and browse
to `http://192.168.4.1`. Select a test mode from ESPUI. Enable **Use web level**
to drive peak PWM from the web slider; turn it off to return level control to
the physical potentiometer. The live status label reports mode, peak, output,
and the active input source.

| Function | WT32-SC01 pin |
|---|---|
| Button to GND | IO32 |
| Potentiometer wiper | IO34 |
| MOSFET gate signal | IO26 |

Connect the potentiometer outside terminals to `3V3` and `GND`. Connect IO26
through 100 ohms to a logic-level N-channel MOSFET gate and add a 10k
gate-to-GND pulldown. Join the strand supply ground to board ground. Never power
an LED strand directly from an ESP32 GPIO.

The project configures the built-in display bus as MISO 12, MOSI 13, SCLK 14,
CS 15, DC 21, reset 22, and backlight 23.

## Build, test, and flash

Run commands from this directory:

```sh
cd wt32-sc01
make test
make build
make flash PORT=/dev/cu.usbserial-XXXX
```

Use `make ports` to locate the serial adapter. If automatic flashing fails,
hold `BOOT`, tap `EN`, release `BOOT`, and repeat the flash command.
