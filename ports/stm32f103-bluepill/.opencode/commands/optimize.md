---
description: Find and implement one justified PillOS performance improvement (measured)
agent: performance
subagent: true
---

Find and implement a justified performance improvement in: $ARGUMENTS

1. Baseline first: run `python tools/build.py`, record flash/RAM sizes and
   any timing you can measure on the host. No baseline, no optimization.
2. Identify ONE bottleneck with file:line evidence (scheduler hot path,
   shell parsing, bit-banged I2C, OLED rendering, calc evaluator).
3. Make the smallest change that addresses it, preserving the static
   allocation design and `-Werror` cleanliness. If the module is
   host-testable (`calc`, `ringbuf`), extend/add a host test first.
4. Rebuild and re-run host tests; report before/after numbers. If the
   effect is not measurable from the host (interrupt-path code), say so
   and stop — do not ship an unmeasurable "optimization".
