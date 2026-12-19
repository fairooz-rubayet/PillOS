# PillOS

<p align="center"><a href="https://fairooz-rubayet.github.io/PillOS/"><img src="assets/logo/pillos-logo.svg" alt="PillOS logo" width="420"></a></p>


> One tiny preemptive bare-metal OS family — multiple MCUs, one project.

PillOS is a small, bare-metal, preemptive round-robin operating system written in C for microcontrollers. This repository consolidates the PillOS MCU ports into a single monorepo with a shared kernel architecture (where genuinely common), per-MCU hardware ports, unified documentation, and a unified build/test entry point.

**Live site:** [Explore PillOS →](https://fairooz-rubayet.github.io/PillOS/)

**Repository:** https://github.com/fairooz-rubayet/PillOS &nbsp;|&nbsp; **Ecosystem hub:** https://github.com/fairooz-rubayet/PillOS-Hub &nbsp;|&nbsp; **Portfolio:** https://fairooz-rubayet.github.io/

**Status:** canonical monorepo on `main` — 6 preemptive MCU ports plus PillOS Portable (cooperative HAL subsystem). Hardware verification is per-port and only claimed where evidenced by the original port repos/logs.

---

## Architecture

```
USER APPLICATION
       |
   PillOS API  (tasks, delay, shell/apps)
       |
  SHARED KERNEL (scheduler, tick, critical sections, stack model)
       |
 ARCHITECTURE LAYER (Cortex-M / AVR context switch + tick)
       |
  HARDWARE PORT (board, UART, GPIO, timers, clocks, regs)
       |
  MICROCONTROLLER
```

## Supported MCU Ports (preemptive PillOS)

| Board / MCU | Port dir | Arch | Toolchain | Build | Host test | Notes |
|---|---|---|---|---|---|---|
| STM32F103C8T6 "Blue Pill" | `ports/stm32f103-bluepill` | ARM Cortex-M3 | `arm-none-eabi-gcc` | `make BOARD=bluepill` | `make BOARD=bluepill test` | Origin port; UART shell, LED, SSD1306 OLED |
| STM32F407VG Discovery | `ports/stm32f407-discovery` | ARM Cortex-M4F (hardfp) | `arm-none-eabi-gcc` | `make BOARD=stm32f4_discovery` | `make BOARD=stm32f4_discovery test` | Discovery board |
| Raspberry Pi Pico (RP2040) | `ports/rp2040-pico` | ARM Cortex-M0+ (dual-core MCU, port runs bare-metal) | `arm-none-eabi-gcc` | `make BOARD=rp2040` | `make BOARD=rp2040 test` | Vendored boot2, UF2 output, no pico-sdk required |
| Arduino Zero / SAMD21G18A | `ports/samd21-zero` | ARM Cortex-M0+ | `arm-none-eabi-gcc` | `make BOARD=samd21_zero` | `make BOARD=samd21_zero test` | SERCOM UART |
| nRF52840 (PCA10056 / XIAO BLE) | `ports/nrf52840` | ARM Cortex-M4F | `arm-none-eabi-gcc` | `make BOARD=nrf52840` | `make BOARD=nrf52840 test` | Nordic nRF52840 |
| Arduino Uno / ATmega328P | `ports/atmega328p-uno` | AVR (8-bit) | `avr-gcc` | `make BOARD=uno` | `make BOARD=uno test` | Timer0 tick + naked-ISR context switch |

> Build/test commands delegate to each port's preserved build system. Cross-compilation requires the matching toolchain installed. No physical hardware flashing/verification is performed by CI.

## Repository Layout

```
PillOS/
├── ports/                    # AUTHORITATIVE: full preserved per-MCU implementations
│   ├── stm32f103-bluepill/
│   ├── stm32f407-discovery/
│   ├── rp2040-pico/
│   ├── samd21-zero/
│   ├── nrf52840/
│   └── atmega328p-uno/
├── kernel/                   # canonical/reference kernel (Cortex-M ref + kernel.h)
├── arch/                     # arch reference (arm_cortex_m, avr)
├── core/                     # verified-identical shared modules (ringbuf, calc)
├── drivers/                  # reference driver copies (oled, i2c)
├── boards/                   # board metadata/docs
├── pillos-portable/          # SEPARATE cooperative portable HAL (see below)
├── documentation/            # project docs
├── assets/                   # branding (from PillOS-Hub)
├── tests/                    # (per-port tests live in ports/*/tests)
├── .github/workflows/        # CI
├── Makefile                  # unified dispatcher (BOARD=...)
├── MIGRATION_PLAN.md         # migration/provenance record
└── README.md
```

## Quick Start

### Prerequisites (per port)
- ARM Cortex-M ports: `arm-none-eabi-gcc`, `make` (and `cmake`/`ninja` optional per port)
- AVR port: `avr-gcc`, `avr-libc`, `make`
- Host tests: a native C compiler (`gcc`/`clang`)

### Build

```sh
# list boards
make list

# build a specific port
make BOARD=bluepill
make BOARD=stm32f4_discovery
make BOARD=rp2040
make BOARD=samd21_zero
make BOARD=nrf52840
make BOARD=uno

# run host-side tests for a port
make BOARD=bluepill test

# build/test all (requires all toolchains)
make all-ports
make test-all
```

Unified helper (delegates to each port's preserved build system):

```sh
python tools/pillos.py list
python tools/pillos.py info
python tools/pillos.py build stm32f103
python tools/pillos.py build rp2040
python tools/pillos.py build portable
python tools/pillos.py test
```

You can also build directly inside a port directory (preserved original workflow):

```sh
cd ports/stm32f103-bluepill
make
make test
```

### Flashing
Flashing is port-specific (ST-Link/OpenOCD/UF2/avrdude/BOSSA/etc.). Use each port's own `tools/flash.ps1` or Makefile `flash` target and see the port README:

- `ports/stm32f103-bluepill/README.md`
- `ports/stm32f407-discovery/README.md`
- `ports/rp2040-pico/README.md` (UF2 drag-drop)
- `ports/samd21-zero/README.md`
- `ports/nrf52840/README.md`
- `ports/atmega328p-uno/README.md`

## Shared vs Port-Specific (honest)

**Verified identical across all 6 ports:** `kernel.h`, `ringbuf.h`, `calc.c/h`, `oled.c/h`, `i2c_bitbang.h`.  
**Same policy, small arch differences:** Cortex-M `kernel.c` variants (register-header / SCB detail); RP2040 has M0+ SHPR nuance.  
**Architecturally different (kept separate):** AVR kernel/port (8-bit SP, byte stack pool, naked-ISR save/restore) vs Cortex-M.  
**Per-MCU (preserved as-is):** startup, linker scripts, register defs, board init, UART, clock/timer wiring, port context switch.

The per-port `ports/*/firmware/` sources are the authoritative, buildable implementations. Top-level `kernel/arch/core/drivers` provide canonical/reference copies for visibility.

## PillOS-Portable (separate subsystem)

`pillos-portable/` is a **different** project: a cooperative scheduler with a thin portable HAL (`pillos_hal.h`) targeting many MCU families via PlatformIO. It is **not** the same as the preemptive PillOS kernel used by the 6 ports above and is intentionally kept separate. See `pillos-portable/README.md`.

Source-verified counts (from `pillos-portable/ports/` and `platformio.ini`): **290 MCU port directories, 291 PlatformIO envs**. A port directory/HAL entry means an in-tree implementation exists; it is not by itself a claim of physical-hardware verification for every board.

```sh
cd pillos-portable
pio run -e bluepill_f103
```

## Documentation

- `MIGRATION_PLAN.md` — provenance, inspection findings, migration decisions
- `documentation/` — project index / architecture / roadmap (Hub)
- Per-port docs: `ports/<name>/README.md`, `ports/<name>/docs/ARCHITECTURE.md`
- Website source: `docs/` (GitHub Pages, live at https://fairooz-rubayet.github.io/PillOS/)
- Brand guide: `docs/BRAND.md` &nbsp;|&nbsp; Port status: `docs/PORT_STATUS.md`

## Testing & CI

- Host-side tests: `tests/host_test.c` in each port (run with native compiler).
- CI workflow: `.github/workflows/ci.yml` runs host tests per port and (where toolchains are available) cross builds.
- CI success means the tested build/test steps passed; it **does not** imply hardware-verified behavior on physical boards.

## Migration / Provenance

This monorepo was assembled from the original PillOS repos (see `MIGRATION_PLAN.md` for source commit SHAs). Original source repositories were not modified.

## License

MIT (see `LICENSE`). Per-port LICENSE files preserved in their original port directories.

