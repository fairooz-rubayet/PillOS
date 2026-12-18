---
description: Failure-scenario testing for PillOS host-testable modules
agent: testing
subagent: true
---

Failure-simulator pass scoped to: $ARGUMENTS

PillOS has no network/database — simulate the failures its inputs can
actually produce, in host tests (`tests/` only):
- Malformed/hostile serial input to the shell parser and calculator:
  empty lines, oversized tokens, embedded NULs, unbalanced expressions,
  divide-by-zero, integer overflow text.
- Ring-buffer abuse: write-past-full, read-past-empty, wrap-at-boundary
  interleavings.
- Degraded-clock behavior is hardware-only: document it as untestable on
  host instead of faking a simulation.

For each scenario: write the test, run it, and report pass/fail with the
actual output. A crash or UB found (compile the test build with
`-fsanitize=address,undefined` locally when available) is a finding to
report with a minimal reproducer — do not silently "fix" firmware code
from this command; hand fixes to the orchestrator as a separate change.
