# PillOS — Tiny Preemptive OS for STM32 Blue Pill (STM32F103C8T6)

![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)
![Platform: STM32F103](https://img.shields.io/badge/Platform-STM32F103%20(Blue%20Pill)-blue.svg)
![Language: C11](https://img.shields.io/badge/Language-C11-orange.svg)
![Kernel: preemptive round-robin](https://img.shields.io/badge/Kernel-preemptive%20round--robin-green.svg)
[![GitHub Release](https://img.shields.io/github/v/release/fairooz-rubayet/PillOS?label=Release)](https://github.com/fairooz-rubayet/PillOS/releases/latest)
[![Project website](https://img.shields.io/badge/Website-fairooz--rubayet.github.io%2FPillOS-2ea44f)](https://fairooz-rubayet.github.io/PillOS/)

> Part of the [PillOS ecosystem](https://github.com/fairooz-rubayet/PillOS-Hub) - an independent embedded/hardware engineering collection by A J M Fairooz Rubayet.

**A tiny operating system for the STM32 Blue Pill.** Flash it onto an
STM32F103C8T6 board, open a serial terminal, and your Blue Pill boots into a
mini computer: a real preemptive kernel, an interactive shell with line
editing and tab completion, a heartbeat LED, and an optional OLED dashboard.

If you are looking for a small, bare-metal **STM32 Blue Pill RTOS-style
example you can actually read end to end** — a tiny preemptive OS for the
STM32F103 (ARM Cortex-M3 @ 72 MHz) with no HAL, no CMSIS and no STM32Cube
dependency — this is it: one `Makefile` (or the included Python builder),
the GNU Arm toolchain, and readable C11 you can take apart.

> **Project website & live overview:** <https://fairooz-rubayet.github.io/PillOS/>
> — boot log, feature tour, the full six-port PillOS family, quick start and
> FAQ. Prebuilt `PillOS.bin`/`.hex` binaries are in
> [GitHub Releases](../../releases) if you want to flash without building.

**Contents:** [The PillOS family](#the-pillos-family) ·
[Features](#features) · [Hardware & wiring](#hardware) ·
[Quick start](#quick-start) · [Shell tour](#shell-tour) ·
[Project structure](#project-structure) · [Configuration](#configuration) ·
[Extending it](#extending-it) · [Troubleshooting](#troubleshooting) ·
[FAQ](#faq) · [License](#license)

```
[boot] PillOS 1.0.0 starting
[boot] core clock: 72 MHz
[boot] UART1 console ready (115200 baud, 8N1)
[boot] kernel ready (1 ms tick, 10 ms time slice)
[boot] shell task created
[boot] led task created (PC13, blinking)
[boot] no OLED found (optional - continuing without)
[boot] oled task created
[boot] 4 tasks ready - starting scheduler

   ____  _ _ _    ___  ____   ___
  |  _ \ (_) | |  / _ \/ ___| / _ \
  | |_) | | | | | | | \___ \| | | |
  |  __/ | | | |_| |_| |___) | |_| |
  |_|    |_|_|_|  \___/|____/ \___/

PillOS 1.0.0 - tiny OS for STM32 Blue Pill (Cortex-M3 @ 72 MHz)
Type 'help' for commands.

pill>
```

## The PillOS family

This Blue Pill (F103) port is one of six. Same kernel policy, same shell,
board layer rewritten per chip — each port is compile-verified,
host-tested, and shipped with prebuilt release binaries:

| Board | Chip | Repo | Flash this port |
|---|---|---|---|
| STM32 Blue Pill | STM32F103C8T6 (M3) | **you are here** | 18.2 KiB |
| STM32F4-Discovery | STM32F407VG (M4F) | [PillOS-STM32F4-Discovery](https://github.com/fairooz-rubayet/PillOS-STM32F4-Discovery) | 18.6 KiB |
| Raspberry Pi Pico | RP2040 (M0+) | [PillOS-Pico-RP2040](https://github.com/fairooz-rubayet/PillOS-Pico-RP2040) | 19.1 KiB |
| Arduino Zero / XIAO | SAMD21G18A (M0+) | [PillOS-SAMD21-Zero](https://github.com/fairooz-rubayet/PillOS-SAMD21-Zero) | 19.5 KiB |
| PCA10056 DK / XIAO BLE | nRF52840 (M4F) | [PillOS-nRF52840](https://github.com/fairooz-rubayet/PillOS-nRF52840) | 18.4 KiB |
| Arduino Uno | ATmega328P (AVR) | [PillOS-ATmega328P-Uno](https://github.com/fairooz-rubayet/PillOS-ATmega328P-Uno) | 13.6 KiB |

Not covered (yet): ESP32/ESP8266 and similar parts need multi-GB vendor
SDKs (ESP-IDF, Xtensa toolchain) rather than the single bare-metal
toolchain every port above uses — that's the roadmap, not a weekend port.
The kernel/shell core is structured so a new Cortex-M port is mostly a
new `board.c`/`uart.c`/`startup` triple; see
[`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md).

## Features

- **Preemptive round-robin kernel** for Cortex-M3: SysTick time slices,
  `PendSV` context switches on PSP, blocking delays, yield. Written from
  scratch in [`firmware/kernel.c`](firmware/kernel.c) +
  [`firmware/port.c`](firmware/port.c).
- **Interactive UART shell** with backspace editing, **Tab completion** of
  command names, and **arrow-key history**.
- **Built-in commands**: `help`, `about`, `version`, `info`, `tasks`
  (with per-task stack high-water marks), `mem`, `uptime`, `led`, `echo`,
  `calc` (integer expression evaluator), `clear`, `oled`, `reboot`.
- **Demo tasks** you can extend: PC13 heartbeat LED (on/off/blink at a
  shell-set rate) and an SSD1306 OLED dashboard (uptime, task count, LED
  mode, tick) on bit-banged I2C. No display plugged in? The driver probes
  the bus and politely idles.
- **Static everything**: fixed task table, bump-allocated stack pool with
  `0xA5A5A5A5` paint for stack-usage reporting. No heap in the kernel, so
  memory behaviour is boring in the best way.
- **Zero vendor dependencies**: no CMSIS, no STM32Cube. A register map
  header ([`firmware/stm32f103_regs.h`](firmware/stm32f103_regs.h)) and
  plain `arm-none-eabi-gcc` are all you need.
- **Host-tested portable modules**: the calculator and ring buffer are
  pure C and covered by [`tests/host_test.c`](tests/host_test.c)
  (52 checks, runs on any PC).

### Size (measured on the reference build)

| Region | Used | Total | |
|---|---|---|---|
| Flash | 18,152 B | 64 KiB | 27.7% |
| RAM | 14,740 B | 20 KiB | 72% (includes the full 12 KiB stack-pool reservation) |

## Hardware

| Part | Notes |
|---|---|
| STM32F103C8T6 "Blue Pill" | any clone; official part has 64 KiB flash / 20 KiB RAM |
| USB-TTL adapter **or** ST-Link | 3.3 V logic only. Serial console + SWD flashing |
| SSD1306 OLED 128×64 (optional) | I2C version, address `0x3C` |

### Wiring

**Serial console (USART1)** — USB-TTL adapter:

| Blue Pill | Adapter |
|---|---|
| PA9 (TX) | RX |
| PA10 (RX) | TX |
| GND | GND |

> Most ST-Link clones also expose a virtual COM port — if yours does, you
> can use this same PA9/PA10 wiring through it.

**ST-Link flashing (SWD):** SWDIO → PA13, SWCLK → PA14, GND → GND, 3.3 V → 3.3 V.

**OLED (optional):** VCC → 3.3 V, GND → GND, SCL → PB6, SDA → PB7.

## Quick start

### 1. Install the toolchain

- **Windows:** `winget install Arm.GnuArmEmbeddedToolchain`
- **Linux:** `sudo apt install gcc-arm-none-eabi make`
- **macOS:** `brew install --cask gcc-arm-embedded` (or `arm-none-eabi-gcc` via brew)

### 2. Build (pick one)

```sh
python tools/build.py      # no make needed; auto-finds the compiler on Windows
# or
make                       # GNU make
# or
cmake -S . -B build && cmake --build build
```

Output lands in `build/`: `PillOS.elf`, `PillOS.bin`, `PillOS.hex`.

Want a prebuilt binary instead? Grab `PillOS.bin`/`.hex` from the
[latest GitHub Release](../../releases) — no toolchain needed.

### 3. Flash

- **USB DFU (no extra hardware):** set `BOOT0=1` and `BOOT1=1`, tap reset,
  then flash `build/PillOS.hex` with
  [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html)
  (USB1) or `dfu-util -a 0 -s 0x08000000 -D build/PillOS.bin`.
  Afterwards put `BOOT0=0` (or `0`/`1` both low) and reset.
- **ST-Link:** `powershell .\tools\flash.ps1` (Windows) or `make flash`.

### 4. Open the console

Any serial terminal at **115200 baud, 8N1, no flow control** (PuTTY,
Tera Term, `screen /dev/ttyUSB0 115200`, etc.). Reset the board and you
should get the boot log above. Type `help`.

## Shell tour

```
pill> help
commands:
  about     what PillOS is
  calc      calc <expr>  integer calculator
  clear     clear the terminal
  echo      echo <text>
  help      show this list
  info      chip, clocks, build info
  led       led on|off|toggle|blink [ms]
  mem       RAM and stack pool usage
  oled      oled on|off  (SSD1306 dashboard)
  reboot    reboot the board
  tasks     list tasks and stack usage
  uptime    how long PillOS has been running
  version   print the PillOS version
pill> calc (2+3)*4-10/3
= 17  (0x00000011)
pill> led blink 200
led blinking every 200 ms
pill> tasks
```

Try also: Tab after typing `he`+Tab, up-arrow to recall commands,
`led off`, `info`, `mem`, `oled off`.

## Project structure

```
PillOS/
├── Makefile                build with GNU make
├── CMakeLists.txt          alternative CMake build
├── tools/
│   ├── build.py            make-free builder (finds your compiler)
│   └── flash.ps1           flash helper (ST-Link / DFU, Windows)
├── firmware/
│   ├── config.h            every tunable, in one place
│   ├── main.c              boot sequence: clocks → UART → tasks → scheduler
│   ├── kernel.c/.h         scheduling policy: tasks, delays, time slices
│   ├── port.c/.h           Cortex-M3 port: PendSV switch, SysTick, PRIMASK
│   ├── board.c/.h          72 MHz clocks, PC13 LED, newlib stubs
│   ├── uart.c/.h           USART1 console, RX ring buffer, printf retarget
│   ├── shell.c/.h          interactive shell + built-in commands
│   ├── calc.c/.h           portable integer evaluator (host-tested)
│   ├── ringbuf.h           portable SPSC ring buffer (host-tested)
│   ├── apps.c/.h           LED task + OLED dashboard task
│   ├── oled.c/.h           SSD1306 driver + 3×5 micro font
│   ├── i2c_bitbang.c/.h    software I2C on PB6/PB7
│   ├── stm32f103_regs.h    minimal register map (no CMSIS needed)
│   ├── startup_stm32f103.c vector table, reset, fault handling
│   └── stm32f103.ld        linker script (64 KiB flash / 20 KiB RAM)
├── tests/host_test.c       PC tests for calc + ringbuf
└── docs/ARCHITECTURE.md    how the kernel works + how to extend it
```

## Configuration

All knobs live in [`firmware/config.h`](firmware/config.h): tick rate
(default 1000 Hz), time slice (10 ms), max tasks (8), stack pool size
(12 KiB), UART baud, and on/off switches for the LED/OLED demo tasks.

**Got a "128K" C8 clone?** Many Blue Pills actually carry 128 KiB of flash.
To use it, change `LENGTH = 64K` to `128K` in
[`firmware/stm32f103.ld`](firmware/stm32f103.ld). PillOS itself needs ~18 KiB,
so this is optional headroom for your own code.

## Extending it

- **Add a task:** write `void my_task(void *arg)` with a
  `kernel_delay_ms(...)` loop, then one line in `main.c`:
  `kernel_create_task("mine", my_task, NULL, 128);`
- **Add a shell command:** write a `cmd_*` function in `shell.c` and add
  one row to `command_table`. Tab completion and `help` pick it up free.
- **Add hardware:** follow the driver pattern in `uart.c`/`oled.c`
  (small `init` + task-friendly non-blocking calls). Details in
  [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md).

## Design notes & limitations (honest list)

- **No heap, no filesystem, no networking** — intentional. PillOS is a
  teaching-sized kernel: every byte of RAM is statically accounted for.
  printf (newlib-nano) may use a little heap internally via `_sbrk`.
- **Console is single-owner in practice.** The shell owns UART output;
  demo tasks avoid printing. If your tasks print, lines can interleave
  (fine for logging, messy for full-screen UIs).
- **1 ms tick, 10 ms slices.** Latency-sensitive work can use
  `kernel_yield()` / `kernel_delay_ms(0)` for cooperative-style hand-off.
- **Tasks that return are parked forever** (cannot be restarted) — a
  deliberate simplification for a static kernel.
- Tick counter wraps after ~49 days, like most embedded uptime counters.
- 64 KiB flash layout by default (see the 128K note above).

Full rationale, scheduler mechanics, and memory map:
[`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md).

## Troubleshooting

| Symptom | Likely cause |
|---|---|
| Nothing at all on serial | TX/RX not crossed, wrong baud (115200 8N1), BOOT0 still =1 (stuck in bootloader), or adapter is 5 V-side only. Swap TX/RX, check GND. |
| Garbled text | Clock fallback: core clock line says `8 MHz (HSI fallback...)` — your clone may lack the 8 MHz crystal. UART follows the detected clock, so set the terminal to 115200 regardless and check the boot line. |
| Board doesn't run after DFU flash | BOOT0=1 still set, or flashed `.bin` at wrong address (use `0x08000000`). |
| `led blink` has no visible effect | You're looking at the wrong LED — PillOS drives the onboard **PC13** LED. |
| OLED blank but boot says "detected" | Check SCL/SDA aren't swapped (PB6=SCL, PB7=SDA) and the module is a **3.3 V** I2C SSD1306 at `0x3C` (some are `0x3D` — change `OLED_ADDR_WRITE` in `oled.c`). |

## Roadmap ideas

- [ ] Semaphore/mutex primitives and a blocking UART-read API
- [ ] `ps`-style task CPU accounting per task
- [ ] RTC-backed wall-clock `date` command (needs backup battery/LSE)
- [ ] SD-card/FatFS block device behind a little VFS (`ls`, `cat`)
- [ ] USB-CDC console so one cable does power + shell + flash

## Testing

Portable modules have host tests (no hardware needed):

```sh
gcc -std=c11 -Wall -Wextra -I firmware tests/host_test.c firmware/calc.c -o host_test
./host_test        # 52 checks: calc expressions, errors, ring wrap-around
```

## Contributing

Issues and PRs welcome. Keep the bar the repo already sets: `-Wall -Wextra
-Werror` clean, no heap in the kernel, comments that explain *why*.

## FAQ

**What is PillOS?**
PillOS is a tiny preemptive operating system written from scratch in C11 for
the STM32 Blue Pill (STM32F103C8T6, Cortex-M3 @ 72 MHz). It has a real
round-robin kernel with SysTick/PendSV context switching, an interactive
UART shell, a heartbeat LED task and an optional SSD1306 OLED dashboard.
See the [project website](https://fairooz-rubayet.github.io/PillOS/) for the
boot log and feature tour.

**Which STM32 Blue Pill does PillOS run on?**
Any STM32F103C8T6 Blue Pill, including common clones. The default build
targets the official part's 64 KiB flash / 20 KiB RAM; PillOS itself uses
~18 KiB of flash, and the linker script adjusts easily for 128K-flash
clones (see [Configuration](#configuration)).

**Do I need STM32Cube, HAL or CMSIS to build PillOS?**
No. PillOS has zero vendor dependencies — only `arm-none-eabi-gcc` plus
make/CMake, or the included dependency-free `python tools/build.py`.

**PillOS vs FreeRTOS — what's the difference?**
FreeRTOS is a full-featured production RTOS (queues, semaphores, timers,
large ecosystem). PillOS is a deliberately tiny, readable teaching kernel:
fixed task table, static stacks, no heap in the kernel, and source you can
inspect end to end. For production systems, use FreeRTOS; to learn how a
preemptive kernel actually works, PillOS is built for exactly that.

**How do I install PillOS on a Blue Pill?**
Build with `python tools/build.py` (or download a prebuilt binary from the
[latest release](../../releases)), flash at `0x08000000` over USB DFU or
ST-Link, open a serial terminal at 115200 baud 8N1, and type `help` at the
`pill>` prompt. Full wiring is in [Hardware](#hardware) above.

**Is PillOS free to use?**
Yes — MIT licensed, including commercial use with attribution.

## License

MIT — see [LICENSE](LICENSE). Use it, fork it, put it on your fridge.
