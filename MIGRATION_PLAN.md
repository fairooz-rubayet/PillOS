# PillOS Unified Monorepo — Migration Plan

**Date:** 2026-12-19  
**Branch:** `feature/unified-pillos-monorepo` (local preparation)  
**Prepared by:** automated migration agent (local, no push)

## 1. Scope / Goal
Consolidate the six PillOS MCU implementations into one unified repository structure ("PillOS") while preserving all existing working code, build configs, docs, tests, drivers, startup/linker files, and board-specific implementations. This is a migration/re-organization, not a rewrite.

## 2. Source Repositories (inspected)

| Port | Repo | HEAD (inspected) | License | Default |
|---|---|---|---|---|
| STM32F103 Blue Pill | https://github.com/fairooz-rubayet/PillOS | `18b800f409999e546b63848bfdacd9d35f6e902b` | MIT | main |
| STM32F407 Discovery | https://github.com/fairooz-rubayet/PillOS-STM32F4-Discovery | `8bd2bf872c8af80ecef8b5f3b67627746ace55f1` | MIT | main |
| Raspberry Pi Pico RP2040 | https://github.com/fairooz-rubayet/PillOS-Pico-RP2040 | `349ea58a0d3d9327b514769929f6a43b9ed1ebf5` | MIT | main |
| SAMD21 Zero | https://github.com/fairooz-rubayet/PillOS-SAMD21-Zero | `8e9b657fc458a35a7b4d0802d36f5d1d3e26ec7f` | MIT | main |
| nRF52840 | https://github.com/fairooz-rubayet/PillOS-nRF52840 | `c27c2fd2ad8180685c02154bf441b8fda25909e5` | MIT | main |
| ATmega328P Uno | https://github.com/fairooz-rubayet/PillOS-ATmega328P-Uno | `8ec268bbc6632be779ddd5cb32422040afd4d40e` | MIT | main |
| Hub (ecosystem/portable) | https://github.com/fairooz-rubayet/PillOS-Hub | `96f8a3b7bcb42070d0baac2f146edbc9192005f7` | MIT | main |

All six MCU repos: MIT licensed, single-branch `main` at time of inspection, no uncommitted local work (inspected from fresh clones). Original remotes NOT modified.

## 3. What Was Found (inspection summary)

### Common structure (all 6 MCU ports)
Each port follows the same layout:
- `firmware/` — `main.c`, `kernel.c/h`, `port.c/h`, `board.c/h`, `uart.c/h`, `shell.c/h`, `apps.c/h`, `calc.c/h`, `oled.c/h`, `i2c_bitbang.c/h`, `ringbuf.h`, `config.h`, plus per-MCU `startup_*.c`, `*.ld`, `*_regs.h` (AVR has no startup/linker/regs files).
- `tests/host_test.c` — host-side test.
- `tools/build.py`, `tools/flash.ps1` (RP2040 also has `tools/make_uf2.py` and vendored `tools/boot2/*`).
- `docs/ARCHITECTURE.md`, `README.md`, `LICENSE`, `Makefile`, `CMakeLists.txt`, `.gitignore`.
- PillOS (Blue Pill) additionally contains `.opencode/`, `.github/workflows/`, `docs/` site, `AGENTS.md`, `opencode.jsonc` (preserved).

### Code commonality (byte-identical across all 6, verified by hash)
- `kernel.h` (identical)
- `ringbuf.h` (identical)
- `calc.c`, `calc.h` (identical)
- `oled.c`, `oled.h` (identical)
- `i2c_bitbang.h` (identical)

### Code that differs (kept per-port, NOT force-unified)
- `kernel.c`: Cortex-M ports share the same policy/structure but differ in register-header include and a small SCB/SHPR detail (RP2040 M0+ uses `SCB_SHP_WORD` form). **AVR (ATmega328P) kernel.c is materially different** (8-bit SP, byte stack pool, different frame/save model, `sleep` idle) — same policy, different mechanism. => Canonical Cortex-M ref stored in `kernel/`; AVR ref stored in `arch/avr/`; **each port keeps its own working kernel.c**.
- `port.c` / `port.h`: architecture/MCU-specific (context switch, tick, interrupt control). AVR port.h differs. Kept per-port.
- `board.c/h`, `uart.c/h`, `config.h`, `main.c`: per-MCU.
- `startup_*.c`, `*.ld`, `*_regs.h`: per-MCU (absent on AVR by design).
- `shell.c/h`, `apps.c/h`, `i2c_bitbang.c`: small per-port variations (2 variants observed for shell/apps headers) — kept per-port to avoid breakage.
- `Makefile`, `CMakeLists.txt`, `tools/build.py`: per-port toolchain/flags.

### PillOS-Portable (Hub)
- A **separate** cooperative-scheduler portable HAL project (different model from preemptive PillOS kernel). Preserved as `pillos-portable/` and NOT merged into the preemptive kernel.

## 4. Target Layout (implemented locally)

```
PillOS/
  README.md                      # unified project README
  LICENSE                        # MIT (preserved)
  MIGRATION_PLAN.md              # this document
  Makefile                       # top-level dispatcher (BOARD=<name>)
  .github/workflows/ci.yml       # unified CI (matrix, build + host tests)
  .github/workflows/pillos-portable-ci.yml
  assets/                        # branding from Hub (preserved)
  documentation/                 # hub docs + unified docs
  docs/                          # per-port doc index
  kernel/                        # canonical/reference shared kernel (Cortex-M ref)
    kernel.h
    kernel_cortexm_ref.c
  arch/
    arm_cortex_m/port.h          # reference
    avr/kernel_avr_ref.c, port.h, port_avr_ref.c
  core/                          # genuinely-identical shared modules (reference copies)
    ringbuf.h, calc.c, calc.h
  drivers/                       # reference copies of identical drivers
    i2c/i2c_bitbang.h, i2c_bitbang_ref_cortexm.c
    oled/oled.c, oled.h
    gpio/ uart/ spi/ timers/     # (interfaces documented; impls live in ports)
  boards/                        # per-board metadata/docs
  ports/                         # FULL, PRESERVED, BUILDABLE port sources (authoritative)
    stm32f103-bluepill/          # from PillOS (complete repo contents)
    stm32f407-discovery/         # from PillOS-STM32F4-Discovery
    rp2040-pico/                 # from PillOS-Pico-RP2040 (incl. boot2 + uf2 tools)
    samd21-zero/                 # from PillOS-SAMD21-Zero
    nrf52840/                    # from PillOS-nRF52840
    atmega328p-uno/              # from PillOS-ATmega328P-Uno
  pillos-portable/               # cooperative portable HAL (separate, preserved)
  examples/
  tests/
  tools/
```

**Authoritative build sources remain inside each `ports/<name>/` directory** (nothing removed). Top-level `kernel/arch/core/drivers` hold canonical/reference copies of genuinely-shared code for clarity and future consolidation; they do not replace port sources.

## 5. Migration Steps Performed (local)

1. Inspected all 6 source repos + Hub (structure, hashes, licenses, HEAD SHAs, branches). No source repos modified.
2. Created local workspace `E:\04_Projects\PillOS-Unified` (git init).
3. Imported Hub assets/documentation/pillos-portable (preserved).
4. Copied each source repo's full contents into `ports/<name>/` (including firmware, docs, tests, tools, .github, .opencode where present). Removed nested `.git` dirs from copies only (history refs recorded here).
5. Created unified `kernel/arch/core/drivers/boards/docs` reference structure with canonical copies of verified-identical modules.
6. Added top-level `Makefile` dispatcher, unified `README.md`, migration plan, and CI workflow.
7. Committed on branch `feature/unified-pillos-monorepo`.

## 6. History Preservation

- Source commit SHAs recorded above for every imported repo (exact provenance).
- Full source snapshots imported verbatim.
- Limitation: local import used file-copy from shallow clones (depth 1) rather than `git subtree` from full remote history; therefore only snapshot-level provenance is embedded. Full history remains in the original repos (untouched). If desired, the migration can be re-run with `git subtree add --prefix=ports/<name> <repo-url> main` against full clones to splice history.
- Original repos: **not modified, not deleted, not archived, not force-pushed**.

## 7. Build / Test Status (honest)

| Port | Toolchain | Host test | Cross build | Notes |
|---|---|---|---|---|
| stm32f103-bluepill | arm-none-eabi-gcc / make | `make -C ports/stm32f103-bluepill test` (host gcc) | `make -C ports/stm32f103-bluepill` | Bare-metal, Cortex-M3 |
| stm32f407-discovery | arm-none-eabi-gcc / make | `make -C ports/stm32f407-discovery test` | `make -C ports/stm32f407-discovery` | Cortex-M4F hardfp |
| rp2040-pico | arm-none-eabi-gcc / make (+ UF2) | `make -C ports/rp2040-pico test` | `make -C ports/rp2040-pico` | RP2040, vendored boot2 |
| samd21-zero | arm-none-eabi-gcc / make | `make -C ports/samd21-zero test` | `make -C ports/samd21-zero` | Cortex-M0+ |
| nrf52840 | arm-none-eabi-gcc / make | `make -C ports/nrf52840 test` | `make -C ports/nrf52840` | Cortex-M4F |
| atmega328p-uno | avr-gcc / make | `make -C ports/atmega328p-uno test` | `make -C ports/atmega328p-uno` | 8-bit AVR, no startup/ld |

- **Not hardware-verified in this migration.** CI validates host tests and (where toolchains installed) cross builds.
- No functional code was changed during migration; build behavior is delegated to the preserved per-port build systems.

## 8. PillOS vs PillOS-Portable

- **PillOS (this repo, ports/*)**: preemptive, tick-driven, round-robin kernel with architecture-specific context switch (PendSV/naked ISR). Per-MCU bare-metal ports.
- **PillOS-Portable (pillos-portable/)**: cooperative scheduler with a thin portable HAL (`pillos_hal.h`), PlatformIO multi-env. Different scheduling model — intentionally kept separate.

## 9. Safety / Constraints Honored

- No original repos deleted/archived/modified.
- No force-push. No push at all (local preparation only).
- No overwrite of remote PillOS repo.
- Existing working implementations preserved verbatim under `ports/`.
- Hardware-specific code/startup/linker/reg defs preserved.
- No fake hardware verification claims.

## 10. Recommended Next Steps (require your approval)

1. Review this local repo at `E:\04_Projects\PillOS-Unified` (branch `feature/unified-pillos-monorepo`).
2. Decide target remote: consolidate into existing `fairooz-rubayet/PillOS` (replacing contents on a reviewed branch/PR) OR rename/use Hub — **your call**.
3. If approved: push `feature/unified-pillos-monorepo` to the chosen remote (no force-push), open PR for review.
4. Optionally re-run migration with full-history `git subtree` for deeper provenance.
5. Run CI on GitHub after push approval; confirm per-port builds with toolchains installed.
6. Only after review: merge / tag release.
