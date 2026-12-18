---
description: Challenge PillOS architecture and surface its weakest decisions
agent: architect
subagent: true
---

Challenge the PillOS architecture, focused on: $ARGUMENTS

Assume the current design is wrong until proven otherwise. Attack:
- The static task table / bump stack pool (`kernel.c`, `config.h`): where
  does it break first as tasks grow?
- `port.c` context-switch assumptions (PSP, PendSV, PRIMASK) and what a
  second Cortex-M variant would actually require.
- Single-owner UART console (documented limitation): what breaks if tasks
  print concurrently?
- The 64K linker default vs 128K clones, and tick-counter wrap (~49 days).

For each weakness: the concrete failure scenario, file:line evidence, and
the cheapest mitigation that preserves the no-heap, readable-kernel design.
Use `git log/blame` before criticizing a decision — explain why it was made.
Read-only: no edits.
