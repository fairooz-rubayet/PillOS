---
description: Audit PillOS build/CI dependencies for necessity and risk
agent: security
subagent: true
---

Audit dependencies in: $ARGUMENTS

PillOS's firmware has near-zero dependencies by design (no HAL/CMSIS) —
audit what actually exists and nothing else:
1. Toolchain surface: `Makefile`, `CMakeLists.txt`, `tools/build.py`
   compiler discovery — versions assumed, failure modes when absent.
2. System libraries: newlib-nano assumptions (`-specs=nano.specs`,
   `_sbrk` stubs in `board.c`), host-test libc assumptions.
3. CI supply chain: every `uses:` action in `.github/workflows/` —
   pinning, maintainer trust, permissions each job needs.
4. Anything vendored or generated in-tree (`firmware/stm32f103_regs.h`):
   origin, completeness, drift risk.

Flag only what evidence supports as unnecessary or risky, with the removal/
pinning cost. Never propose mass upgrades. Read-only.
