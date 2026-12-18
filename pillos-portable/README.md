# PillOS

A tiny, portable cooperative "mini-OS" for microcontroller boards (including STM32 "pill" boards).  
Goal: one small core + a thin HAL per MCU, so the same app runs on many microcontrollers.

**Status:** v0.1.0 — cooperative scheduler, portable HAL, **290 MCU ports** (291 PlatformIO board envs) + bare-metal stubs.

## Supported microcontrollers / boards

| Env (PlatformIO) | MCU | Arch | Clock | Board / notes |
|---|---|---|---:|---|
| `bluepill_f103` | STM32F103C8T6 | Cortex-M3 | 72 MHz | Blue Pill, LED PC13 (active-low) |
| `blackpill_f401` | STM32F401CCU6 | Cortex-M4F | 84 MHz | Black Pill, LED PC13 (active-low) |
| `blackpill_f411` | STM32F411CEU6 | Cortex-M4F | 100 MHz | Black Pill, LED PC13 (active-low) |
| `stm32f030` | STM32F030F4P6 | Cortex-M0 | 48 MHz | Small STM32F030 breakout, LED PA4 |
| `stm32g431` | STM32G431CBU6 | Cortex-M4F | 170 MHz | WeAct-style G431 pill |
| `stm32f407` | STM32F407VGT6 | Cortex-M4F | 168 MHz | Discovery F4 / Black F407VE, LED PD12 |
| `stm32f446` | STM32F446RET6 | Cortex-M4F | 180 MHz | Nucleo-F446RE, LED PA5 |
| `stm32f767` | STM32F767ZIT6 | Cortex-M7 | 216 MHz | Nucleo-F767ZI, LED PB0 |
| `stm32h743` | STM32H743VIT6 | Cortex-M7 | 480 MHz | WeAct/DevEBox H743, LED PE3 (active-low) |
| `stm32l053` | STM32L053R8T6 | Cortex-M0+ | 32 MHz | Nucleo-L053R8, LED PA5 |
| `stm32l432` | STM32L432KCU6 | Cortex-M4F | 80 MHz | Nucleo-L432KC, LED PB3 |
| `stm32l476` | STM32L476RG | Cortex-M4F | 80 MHz | Nucleo-L476RG (ultra-low-power), LED PA5 |
| `stm32f072` | STM32F072RBT6 | Cortex-M0 | 48 MHz | Nucleo-F072RB, LED PA5 |
| `stm32f303` | STM32F303K8T6 | Cortex-M4F | 72 MHz | Nucleo-F303K8, LED PB3 |
| `stm32g071` | STM32G071RBT6 | Cortex-M0+ | 64 MHz | Nucleo-G071RB, LED PA5 |
| `stm32wb55` | STM32WB55RG | Cortex-M4F | 64 MHz | Nucleo-WB55RG (BLE/Zigbee), LED PB5 |
| `stm32u575` | STM32U575ZIT6 | Cortex-M33 | 160 MHz | Nucleo-U575ZI-Q, LED PC7 |
| `gd32f103` | GD32F103C8T6 | Cortex-M3 | 108 MHz | GD32 Blue Pill clone, LED PC13 |
| `pico` | RP2040 | Cortex-M0+ | 133 MHz | Raspberry Pi Pico / Pico W* |
| `pico2` | RP2350 | Cortex-M33/RISC-V | 150 MHz | Raspberry Pi Pico 2 |
| `rp2040_zero` | RP2040 | Cortex-M0+ | 133 MHz | Waveshare RP2040-Zero |
| `esp8266` | ESP8266 | Xtensa L106 | 80 MHz | NodeMCU / Wemos D1 mini |
| `esp32` | ESP32 | Xtensa LX6 | 240 MHz | DevKitC / WROOM |
| `esp32s2` | ESP32-S2 | Xtensa LX7 | 240 MHz | ESP32-S2 Saola/DevKit |
| `esp32s3` | ESP32-S3 | Xtensa LX7 | 240 MHz | ESP32-S3-DevKitC-1, LED GPIO48 |
| `esp32c3` | ESP32-C3 | RISC-V | 160 MHz | DevKitM / SuperMini, LED GPIO8 |
| `esp32c6` | ESP32-C6 | RISC-V | 160 MHz | ESP32-C6-DevKitC-1 (Wi-Fi 6 / 802.15.4) |
| `esp32h2` | ESP32-H2 | RISC-V | 96 MHz | ESP32-H2-DevKitM (BLE/802.15.4) |
| `uno` | ATmega328P | AVR | 16 MHz | Arduino Uno |
| `nano` | ATmega328P | AVR | 16 MHz | Arduino Nano |
| `mega2560` | ATmega2560 | AVR | 16 MHz | Arduino Mega 2560 |
| `leonardo` | ATmega32U4 | AVR | 16 MHz | Arduino Leonardo / Pro Micro |
| `attiny85` | ATtiny85 | AVR | 8 MHz | Digispark / bare ATtiny85 |
| `samd21` | ATSAMD21G18A | Cortex-M0+ | 48 MHz | Arduino Zero / Seeed XIAO SAMD21 / MKR |
| `samd51` | ATSAMD51J19A | Cortex-M4F | 120 MHz | Feather M4 / Metro M4 |
| `arduino_due` | ATSAM3X8E | Cortex-M3 | 84 MHz | Arduino Due |
| `teensy41` | i.MX RT1062 | Cortex-M7 | 600 MHz | Teensy 4.1 |
| `nrf52832` | nRF52832 | Cortex-M4F | 64 MHz | nRF52 DK / Feather nRF52 (BLE) |
| `nrf52840` | nRF52840 | Cortex-M4F | 64 MHz | nRF52840 DK / XIAO nRF52840 / Nice!Nano |
| `nrf5340` | nRF5340 | Cortex-M33 | 128 MHz | nRF5340 DK (app core) |
| `ch32v003` | CH32V003F4P6 | RISC-V (QingKe) | 48 MHz | Ultra-low-cost WCH MCU |
| `ch32v307` | CH32V307VCT6 | RISC-V (QingKe) | 144 MHz | WCH CH32V307 eval board |
| `uno_r4_minima` | Renesas RA4M1 | Cortex-M4 | 48 MHz | Arduino UNO R4 Minima |
| msp430g2553 | MSP430G2553 | MSP430 | 16 MHz | TI LaunchPad MSP-EXP430G2 |
| stm32f042 | STM32F042K6T6 | Cortex-M0 | 48 MHz | Nucleo-F042K6 |
| stm32f091 | STM32F091RCT6 | Cortex-M0 | 48 MHz | Nucleo-F091RC |
| stm32f103c6 | STM32F103C6T6 | Cortex-M3 | 72 MHz | Blue Pill (small) |
| stm32f207 | STM32F207ZG | Cortex-M3 | 120 MHz | Nucleo-F207ZG |
| stm32f302 | STM32F302R8T6 | Cortex-M4F | 72 MHz | Nucleo-F302R8 |
| stm32f334 | STM32F334R8T6 | Cortex-M4F | 72 MHz | Nucleo-F334R8 |
| stm32f405 | STM32F405RGT6 | Cortex-M4F | 168 MHz | Generic F405RG / Feather |
| stm32f412 | STM32F412ZGT6 | Cortex-M4F | 100 MHz | Nucleo-F412ZG |
| stm32f429 | STM32F429ZIT6 | Cortex-M4F | 180 MHz | Nucleo-F429ZI |
| stm32f746 | STM32F746ZGT6 | Cortex-M7 | 216 MHz | Nucleo-F746ZG |
| stm32g030 | STM32G030F6P6 | Cortex-M0+ | 64 MHz | Generic G030 |
| stm32g0b1 | STM32G0B1RET6 | Cortex-M0+ | 64 MHz | Nucleo-G0B1RE |
| stm32g474 | STM32G474RET6 | Cortex-M4F | 170 MHz | Nucleo-G474RE |
| stm32h503 | STM32H503RBT6 | Cortex-M33 | 250 MHz | Nucleo-H503RB |
| stm32h563 | STM32H563ZIT6 | Cortex-M33 | 250 MHz | Nucleo-H563ZI |
| stm32l011 | STM32L011K4T6 | Cortex-M0+ | 32 MHz | Nucleo-L011K4 |
| stm32l031 | STM32L031K6T6 | Cortex-M0+ | 32 MHz | Nucleo-L031K6 |
| stm32l152 | STM32L152RET6 | Cortex-M3 | 32 MHz | Nucleo-L152RE |
| stm32l412 | STM32L412KBU6 | Cortex-M4F | 80 MHz | Nucleo-L412KB |
| stm32l452 | STM32L452RET6 | Cortex-M4F | 80 MHz | Nucleo-L452RE |
| stm32l4r5 | STM32L4R5ZIT6 | Cortex-M4F | 120 MHz | Nucleo-L4R5ZI |
| stm32wl55 | STM32WL55JCI6 | Cortex-M4 | 48 MHz | Nucleo-WL55JC (LoRa) |
| stm32c031 | STM32C031C6T6 | Cortex-M0+ | 48 MHz | Nucleo-C031C6 |
| stm32f769 | STM32F769NIH6 | Cortex-M7 | 216 MHz | Discovery F769NI |
| esp32p4 | ESP32-P4 | RISC-V | 400 MHz | ESP32-P4 EV Board |
| tmega168 | ATmega168P | AVR | 16 MHz | Arduino Nano (168) |
| tmega1284 | ATmega1284P | AVR | 16 MHz | Mighty 1284P |
| tmega644 | ATmega644P | AVR | 16 MHz | Sanguino/644P |
| tmega8 | ATmega8A | AVR | 16 MHz | Classic ATmega8 |
| ttiny13 | ATtiny13A | AVR | 9.6 MHz | Tiny AVR |
| ttiny84 | ATtiny84A | AVR | 8 MHz | Tiny AVR |
| 
rf52810 | nRF52810 | Cortex-M4 | 64 MHz | nRF52 DK (52810) |
| 
rf52833 | nRF52833 | Cortex-M4F | 64 MHz | nRF52833 DK / micro:bit v2 |
| 
rf9160 | nRF9160 | Cortex-M33 | 64 MHz | nRF9160 DK (LTE-M/NB-IoT) |
| samd11 | ATSAMD11D14A | Cortex-M0+ | 48 MHz | Tiny SAMD11 |
| same51 | ATSAME51J19A | Cortex-M4F | 120 MHz | Feather M4 CAN / SAME51 |
| saml21 | ATSAML21J18B | Cortex-M0+ | 48 MHz | SAML21 Xplained Pro |
| lpc1768 | NXP LPC1768 | Cortex-M3 | 96 MHz | mbed LPC1768 |
| lpc55s69 | NXP LPC55S69 | Cortex-M33 | 150 MHz | LPCXpresso55S69 |
| max32630 | MAX32630FTHR | Cortex-M4F | 96 MHz | Maxim MAX32630FTHR |
| 	m4c123 | TM4C123GH6PM | Cortex-M4F | 80 MHz | TI Tiva C LaunchPad |
| msp430f5529 | MSP430F5529 | MSP430 | 25 MHz | MSP-EXP430F5529LP |
| cc3220sf | CC3220SF | Cortex-M4 | 80 MHz | SimpleLink Wi-Fi LaunchPad |
| gd32vf103 | GD32VF103CBT6 | RISC-V | 108 MHz | Sipeed Longan Nano |
| ch32v203 | CH32V203C8T6 | RISC-V | 144 MHz | WCH CH32V203 |

\* Pico W LED is behind the CYW43; use the Pico SDK WiFi LED call or map to an external GPIO.

## Project layout

```
PillOS/
├── include/
│   ├── pillos.h          # OS API (tasks, scheduler)
│   ├── pillos_config.h   # config knobs (max tasks, tick rate)
│   └── pillos_hal.h      # HAL interface every port implements
├── src/
│   ├── pillos.c          # cooperative scheduler core
│   └── main.c            # blink example (default build)
├── ports/
│   ├── stm32f103/hal_stm32f103.c
│   ├── ...               # one folder per MCU (290 ports)
│   └── template/hal_template.c
├── boards/
│   └── boards.h          # board/MCU identity macros
├── examples/
│   └── blink/main.c
├── platformio.ini        # multi-board build envs (291 envs)
├── Makefile              # bare-metal reference build
└── LICENSE
```

## Quick start (PlatformIO)

```bash
# build for Blue Pill
pio run -e bluepill_f103

# build for Raspberry Pi Pico 2
pio run -e pico2

# build for ESP32-S3
pio run -e esp32s3

# build for STM32H743
pio run -e stm32h743

# upload (when a board is connected)
pio run -e bluepill_f103 -t upload
```

## The OS API

```c
#include "pillos.h"

static void task_blink(void *arg) {
    (void)arg;
    hal_led_toggle();
}

int main(void) {
    pillos_init();
    pillos_task_create("blink", task_blink, NULL, 500); /* every 500 ms */
    pillos_run(); /* never returns */
}
```

Key calls:
- `pillos_init()` — init HAL + OS
- `pillos_task_create(name, fn, arg, period_ms)` — register a periodic/cooperative task
- `pillos_task_suspend(id)` / `pillos_task_resume(id)`
- `pillos_sleep_ms(ms)` — cooperative blocking delay
- `pillos_run()` — scheduler loop

## Adding support for a new microcontroller

1. Copy `ports/template/` to `ports/<your-mcu>/` and rename to `hal_<your-mcu>.c`.
2. Implement the HAL functions (`hal_init`, `hal_millis`, `hal_delay_ms`, `hal_led_*`, `hal_idle`, IRQ/console).
3. Add a board block in `boards/boards.h`.
4. Add a `[env:<your-mcu>]` section to `platformio.ini` (board, platform, framework, `build_src_filter`, `-DPILLOS_BOARD_*`).
5. Add a row to the supported-MCUs table above.

The HAL is intentionally tiny (10 functions) so a new port is usually < 60 lines.

## Design notes

- **Cooperative scheduler**: no preemption, no per-task stacks. Tasks run to completion and are scheduled by period/tick. This keeps RAM use tiny and behavior predictable on small MCUs.
- **No dynamic allocation**: fixed task table (`PILLOS_MAX_TASKS`).
- **Portable C**: core depends only on `stdint.h` and the HAL.
- **Arduino-friendly**: ports compile under Arduino frameworks via PlatformIO, but the HAL shape also maps cleanly to bare-metal CMSIS/SDK code.

## Roadmap / easy extensions

- Preemptive tick-driven context switch (ARM Cortex-M PendSV)
- Software timers & message queues
- Per-port bare-metal startup (startup.s + linker + clock) for STM32/CH32
- UART/stdio console driver per port
- Power/sleep policy hooks

## License

MIT (see `LICENSE`).



