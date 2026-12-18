# PillOS — agent & contributor instructions

PillOS is a tiny preemptive OS for STM32 Blue Pill (STM32F103C8T6, Cortex-M3),
plain C11, no HAL/CMSIS/STM32Cube, MIT. Read `README.md` and
`docs/ARCHITECTURE.md` before changing kernel/board code.

## Build & test (never skip verification)

```sh
python tools/build.py            # firmware build (finds arm-none-eabi-gcc)
# or: make                       # same build via GNU make
gcc -std=c11 -Wall -Wextra -I firmware tests/host_test.c firmware/calc.c -o host_test
./host_test                      # 52 host checks: calc + ring buffer
```

- Keep `-Wall -Wextra -Werror` clean. No heap in the kernel. Comments explain *why*.
- Host tests cover portable modules only (`calc`, `ringbuf`). Hardware paths
  (SysTick/PendSV in `port.c`, UART, OLED) cannot run on a PC — say so honestly
  instead of claiming coverage.
- **Never flash hardware from automation** (`make flash`, `tools/flash.ps1`)
  and never merge PRs autonomously. Human approval is required for merges.

## Autonomous engineering system

Specialist agents live in `.opencode/agents/`, reusable commands in
`.opencode/commands/` (`/audit`, `/security`, `/challenge`, …). Architecture,
permissions, and limitations: `docs/OPENCODE_ARCHITECTURE.md`,
`docs/AGENT_GUIDE.md`, `docs/SECURITY_MODEL.md`. CI/automation:
`docs/GITHUB_AUTOMATION.md`, setup: `docs/SETUP_GUIDE.md`.
Static repo audit used by CI: `python tools/audit_repo.py`.
