# PillOS unified dispatcher
# Usage:
#   make BOARD=bluepill            (or stm32f4_discovery|rp2040|samd21_zero|nrf52840|uno)
#   make all-ports                 (build all; requires matching toolchains)
#   make test-all                  (host tests for all ports)
#   make list
#
# This delegates to each port's preserved build system. It does NOT fake builds.

BOARD ?= bluepill

BLUEPILL_DIR   := ports/stm32f103-bluepill
F4_DIR         := ports/stm32f407-discovery
RP2040_DIR     := ports/rp2040-pico
SAMD21_DIR     := ports/samd21-zero
NRF52840_DIR   := ports/nrf52840
UNO_DIR        := ports/atmega328p-uno

ifeq ($(BOARD),bluepill)
PORT_DIR := $(BLUEPILL_DIR)
else ifeq ($(BOARD),stm32f4_discovery)
PORT_DIR := $(F4_DIR)
else ifeq ($(BOARD),rp2040)
PORT_DIR := $(RP2040_DIR)
else ifeq ($(BOARD),samd21_zero)
PORT_DIR := $(SAMD21_DIR)
else ifeq ($(BOARD),nrf52840)
PORT_DIR := $(NRF52840_DIR)
else ifeq ($(BOARD),uno)
PORT_DIR := $(UNO_DIR)
else
$(error Unknown BOARD='$(BOARD)'. Use: bluepill|stm32f4_discovery|rp2040|samd21_zero|nrf52840|uno)
endif

.PHONY: all clean test flash size list all-ports test-all

all:
	$(MAKE) -C $(PORT_DIR)

clean:
	$(MAKE) -C $(PORT_DIR) clean

test:
	$(MAKE) -C $(PORT_DIR) test

flash:
	$(MAKE) -C $(PORT_DIR) flash

size:
	$(MAKE) -C $(PORT_DIR) size

list:
	@echo "PillOS boards:"
	@echo "  bluepill           -> $(BLUEPILL_DIR)"
	@echo "  stm32f4_discovery  -> $(F4_DIR)"
	@echo "  rp2040             -> $(RP2040_DIR)"
	@echo "  samd21_zero        -> $(SAMD21_DIR)"
	@echo "  nrf52840           -> $(NRF52840_DIR)"
	@echo "  uno                -> $(UNO_DIR)"

all-ports:
	$(MAKE) -C $(BLUEPILL_DIR)
	$(MAKE) -C $(F4_DIR)
	$(MAKE) -C $(RP2040_DIR)
	$(MAKE) -C $(SAMD21_DIR)
	$(MAKE) -C $(NRF52840_DIR)
	$(MAKE) -C $(UNO_DIR)

test-all:
	$(MAKE) -C $(BLUEPILL_DIR) test
	$(MAKE) -C $(F4_DIR) test
	$(MAKE) -C $(RP2040_DIR) test
	$(MAKE) -C $(SAMD21_DIR) test
	$(MAKE) -C $(NRF52840_DIR) test
	$(MAKE) -C $(UNO_DIR) test
