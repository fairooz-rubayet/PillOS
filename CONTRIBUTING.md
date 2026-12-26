# Contributing

PillOS is a monorepo: the six preemptive ports live under `ports/`
(authoritative, buildable sources), `pillos-portable/` is a separate
cooperative-HAL subsystem, and top-level `kernel/`, `arch/`, `core/`,
`drivers/` hold reference copies of shared modules. See README.md and
MIGRATION_PLAN.md for the layout and provenance.

## Before you change code

```bash
make list
make BOARD=bluepill        # cross-build one port (needs arm-none-eabi-gcc)
make BOARD=bluepill test   # host tests: calc/ringbuf + kernel scheduler policy
make test-all              # host tests for all six ports
```

Toolchains: `arm-none-eabi-gcc` (Cortex-M ports), `avr-gcc` (Uno port),
host `gcc`/`python3` for tests.

## Guidelines

- The per-port `ports/*/firmware/` sources are authoritative. If you fix
  shared kernel policy, apply it consistently to every affected port (and
  to `kernel/kernel_cortexm_ref.c`) or explain in the PR why a port differs.
- Hardware claims need evidence: host tests and cross-builds are not
  hardware verification. Say which was actually run.
- Add host-side tests for scheduler-policy changes (see
  `ports/stm32f103-bluepill/tests/kernel_host/` for the pattern).
- Never weaken compiler warnings, bounds checks, or tick arithmetic to
  make a build pass. Keep fixes minimal and documented in the commit body.
