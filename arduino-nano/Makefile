PIO ?= pio
ENV ?= nanoatmega328new
PORT ?=

.DEFAULT_GOAL := help

.PHONY: help ports clean build test upload flash monitor

help:
	@echo "Arduino Nano LED Console"
	@echo
	@echo "  make ports                         List serial devices"
	@echo "  make build                         Compile firmware"
	@echo "  make clean                         Remove build artifacts"
	@echo "  make test                          Run host-side pattern tests"
	@echo "  make upload                        Upload existing/current build"
	@echo "  make flash                         Clean, build, and upload"
	@echo "  make monitor                       Open serial monitor"
	@echo
	@echo "Optional overrides:"
	@echo "  make flash PORT=/dev/cu.usbserial-XXXX"
	@echo "  make flash ENV=nanoatmega328       # old bootloader"

ports:
	$(PIO) device list

clean:
	$(PIO) run -e $(ENV) --target clean

build:
	$(PIO) run -e $(ENV)

test:
	@mkdir -p .pio/test
	$(CXX) -std=c++11 -Wall -Wextra -Werror test/test_patterns.cpp -o .pio/test/test_patterns
	.pio/test/test_patterns

upload:
	$(PIO) run -e $(ENV) --target upload $(if $(PORT),--upload-port $(PORT),)

flash: clean build upload

monitor:
	$(PIO) device monitor --baud 115200 $(if $(PORT),--port $(PORT),)
