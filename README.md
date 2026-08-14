# LED Strand Tester Firmware

Each supported board is an independent PlatformIO project. Change into the
device directory before building, testing, or flashing; generated project files
remain inside that device directory.

| Device | Project directory |
|---|---|
| Arduino Nano ATmega328P | [`arduino-nano/`](arduino-nano/) |
| LOLIN S2 Mini v1.0.0 | [`lolin-s2-mini/`](lolin-s2-mini/) |

```sh
cd arduino-nano
make test
make build

cd ../lolin-s2-mini
make test
make build
```

See each device README for its pinout and flash command. Do not run `make` from
the repository root; the lack of a root Makefile prevents accidentally building
or flashing the wrong target.
