# CircuitPython 10.2.1 workflow for LOLIN S2 Mini V1.0.0.
# Example: make setup && make flash PORT=/dev/cu.usbmodemXXXX
PYTHON ?= python3
CP_VERSION ?= 10.2.1
PORT ?=
MOUNT ?=/Volumes/CIRCUITPY
VENV := .venv
FIRMWARE := circuitpython-lolin-s2-mini-$(CP_VERSION).bin
FIRMWARE_URL := https://downloads.circuitpython.org/bin/lolin_s2_mini/en_US/adafruit-circuitpython-lolin_s2_mini-en_US-$(CP_VERSION).bin

.DEFAULT_GOAL := help

.PHONY: help setup ports erase flash deploy test clean require-port

help:
	@echo "LOLIN S2 Mini CircuitPython Console"
	@echo "  make setup                         Install flashing/deploy tools"
	@echo "  make ports                         List candidate serial ports"
	@echo "  make flash PORT=/dev/cu.usbmodemX Erase and install CircuitPython"
	@echo "  make deploy MOUNT=/Volumes/CIRCUITPY  Install libraries and code.py"
	@echo "  make test                          Run host pattern tests"

setup: $(VENV)/bin/esptool $(FIRMWARE)

$(VENV)/bin/esptool:
	$(PYTHON) -m venv $(VENV)
	$(VENV)/bin/python -m pip install --upgrade pip esptool circup

$(FIRMWARE):
	curl --fail --location --output $@ $(FIRMWARE_URL)

ports:
	@find /dev -maxdepth 1 \( -name 'cu.usbmodem*' -o -name 'cu.usbserial*' -o -name 'ttyACM*' -o -name 'ttyUSB*' \) -print 2>/dev/null || true

require-port:
	@test -n "$(PORT)" || { echo "PORT is required; run make ports" >&2; exit 2; }

erase: require-port $(VENV)/bin/esptool
	$(VENV)/bin/python -m esptool --chip esp32s2 --port "$(PORT)" erase-flash

flash: require-port setup erase
	@echo "Re-enter bootloader mode now if the port disappeared after erase."
	$(VENV)/bin/python -m esptool --chip esp32s2 --port "$(PORT)" --baud 460800 write-flash 0x0 $(FIRMWARE)

deploy: $(VENV)/bin/esptool
	@test -d "$(MOUNT)" || { echo "CIRCUITPY mount not found: $(MOUNT)" >&2; exit 2; }
	$(VENV)/bin/circup --path "$(MOUNT)" install adafruit_displayio_ssd1306 adafruit_display_text
	cp code.py patterns.py "$(MOUNT)/"

test:
	$(PYTHON) -m unittest discover -s tests -v

clean:
	rm -rf $(VENV) __pycache__ tests/__pycache__ $(FIRMWARE)
