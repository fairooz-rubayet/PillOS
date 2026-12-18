---
description: Explain a PillOS subsystem with real file references
agent: general
subagent: true
---

Explain this PillOS subsystem clearly, using actual file references: $ARGUMENTS

Read the code first (start from the named subsystem's entry file, follow
calls into `kernel.c`/`port.c`/`board.c` as needed), then explain:
- What it does and why (design intent, per `docs/ARCHITECTURE.md`)
- How control/data actually flows, naming the functions and files involved
- The invariants it depends on (stack pool, tick, PRIMASK sections, …)
- Where it can break and what the documented limitations are

Every claim needs a file (and function/line where useful). If $ARGUMENTS
names no subsystem, explain the scheduler path from SysTick to task
resumption. No edits.
