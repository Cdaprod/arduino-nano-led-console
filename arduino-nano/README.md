# Arduino Nano Breadboard LED Console

Firmware for a classic ATmega328P Arduino Nano with:

- 1-inch 128x64 SSD1306 I2C OLED
- Momentary pushbutton that cycles through OFF, SOLID, BLINK, and PULSE tests
- 10k potentiometer that adjusts each test's peak PWM brightness
- Live test mode, peak brightness percentage, and instantaneous output display

## Using the tester

Turn the potentiometer fully down before connecting a strand. Press the button
to advance through `OFF -> SOLID -> BLINK -> PULSE -> OFF`. The brightness shown
at the upper-right is the peak output selected by the potentiometer. The bar
shows the instantaneous output, so it moves during BLINK and PULSE tests.

BLINK uses a 1-second cycle with a 50% duty cycle. PULSE fades up and down over
2 seconds. Pattern timing is non-blocking, so the button and display remain
responsive.

## Wiring

### SSD1306 OLED (four-pin I2C version)

| OLED | Arduino Nano |
|---|---|
| GND | GND |
| VCC | 5V, or 3.3V if required by the module |
| SCL | A5 |
| SDA | A4 |

The firmware uses I2C address `0x3C`. If your module is `0x3D`, change
`kOledAddress` in `src/main.cpp`.

### Pushbutton

Connect one side to `D2` and the other side to `GND`. No external resistor is
needed because the firmware enables the Nano's internal pull-up resistor.

### Potentiometer

For a normal 10k linear potentiometer:

| Potentiometer terminal | Arduino Nano |
|---|---|
| One outside terminal | 5V |
| Center/wiper | A0 |
| Other outside terminal | GND |

If the control turns in the opposite direction from what you want, exchange
the two outside connections. Do not move the center/wiper connection.

### Ordinary test LED

Connect `D9 -> 220-330 ohm resistor -> LED anode (+)`, then connect the LED
cathode (-) to `GND`.

## Important: flexible filament or high-current LED

Do not power a filament LED directly from `D9`. D9 should drive the gate of a
logic-level N-channel MOSFET, and the external LED supply must share ground with
the Nano. The LED also needs the current-limiting method required by its rated
voltage and current.

Basic low-side MOSFET arrangement:

- Nano `D9` -> 100-ohm resistor -> MOSFET gate
- 10k resistor from gate to GND
- MOSFET source -> GND
- MOSFET drain -> LED negative
- LED positive -> correctly limited positive supply
- External supply GND -> Nano GND

## Build and flash

Install PlatformIO, connect the Nano by USB, change into this device directory,
and run:

```sh
cd arduino-nano
make ports
make flash PORT=/dev/cu.usbserial-XXXX
```

Run the host-side pattern checks with:

```sh
make test
```

If the upload reports an `avrdude`/`stk500` synchronization failure, try the
old Nano bootloader environment:

```sh
make flash ENV=nanoatmega328 PORT=/dev/cu.usbserial-XXXX
```

The Makefile contains real tab-indented recipes, so it does not depend on a
custom recipe prefix.
