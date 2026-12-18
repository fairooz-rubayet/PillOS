---
description: Find missing PillOS tests and implement the valuable ones
agent: testing
subagent: true
---

Close the highest-value test gaps in: $ARGUMENTS

1. Run the existing host suite first and record the baseline pass count.
2. Map coverage honestly: `calc.c`/`ringbuf.h` are host-testable; kernel,
   UART, OLED, and board code are hardware-bound. List gaps per module with
   the reason each is or is not host-testable.
3. Implement tests in `tests/` for the top gaps: calc edge cases (overflow,
   divide-by-zero, malformed input, deep nesting), ring-buffer wrap/full/
   empty boundaries. Each new test must target a named behavior.
4. Compile and run repeatedly (no flakiness tolerance): report baseline
   vs new pass counts with actual output. Edit `tests/` only.
