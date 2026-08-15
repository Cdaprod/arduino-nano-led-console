# LED Strand Tester Firmware

Each supported board is an independent PlatformIO project. Change into the
device directory before building, testing, or flashing; generated project files
remain inside that device directory.

| Device | Project directory |
|---|---|
| Arduino Nano ATmega328P | [`arduino-nano/`](arduino-nano/) |
| LOLIN S2 Mini v1.0.0 (CircuitPython) | [`lolin-s2-mini/`](lolin-s2-mini/) |
| WT32-SC01 | [`wt32-sc01/`](wt32-sc01/) |

```sh
cd arduino-nano
make test
make build

cd ../lolin-s2-mini
make test
make setup

cd ../wt32-sc01
make test
make build
```

See each device README for its pinout and flash command. Do not run `make` from
the repository root; the lack of a root Makefile prevents accidentally building
or flashing the wrong target.
