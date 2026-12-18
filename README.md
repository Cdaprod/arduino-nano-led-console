<!-- cdaprod:branding:start -->
<p align="center">
  <img src="https://raw.githubusercontent.com/Cdaprod/Cdaprod/main/assets/branding/logo.svg#gh-light-mode-only" alt="Cdaprod/" width="80%">
  <img src="https://raw.githubusercontent.com/Cdaprod/Cdaprod/main/assets/branding/logo-dark.svg#gh-dark-mode-only" alt="Cdaprod/" width="80%">
</p>
<!-- cdaprod:branding:end -->

# Arduino Nano Breadboard LED Console

Firmware for a classic ATmega328P Arduino Nano with:

- 1-inch 128x64 SSD1306 I2C OLED
- Momentary pushbutton that toggles the LED on/off
- 10k potentiometer that adjusts LED PWM brightness
- Live ON/OFF and brightness display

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

Install PlatformIO, connect the Nano by USB, and run:

```sh
make ports
make flash PORT=/dev/cu.usbserial-XXXX
```

If the upload reports an `avrdude`/`stk500` synchronization failure, try the
old Nano bootloader environment:

```sh
make flash ENV=nanoatmega328 PORT=/dev/cu.usbserial-XXXX
```

The Makefile contains real tab-indented recipes, so it does not depend on a
custom recipe prefix.
