# Kernel (canonical/reference)

- `kernel.h` — identical across all 6 PillOS ports (verified by hash during migration).
- `kernel_cortexm_ref.c` — canonical Cortex-M reference copy (sourced from STM32F103 Blue Pill port).  
  Per-port copies remain in `ports/*/firmware/kernel.c` and are authoritative for that port.

Notes:
- RP2040 kernel variant differs by register-header/SCB SHP detail (Cortex-M0+).
- AVR kernel is materially different (8-bit, byte stack pool) — see `arch/avr/kernel_avr_ref.c`.
- Context switching is implemented in per-port `port.c` (architecture-specific), not in kernel.c.
