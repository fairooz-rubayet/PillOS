---
description: Comprehensive PillOS repository audit (static tool + human synthesis)
agent: researcher
subagent: true
---

Run a comprehensive audit of this PillOS repository, scoped to: $ARGUMENTS

1. Run `python tools/audit_repo.py --json audit-findings.json` and summarize
   the findings by check (markers, secrets, broken links, workflow
   permissions, modules without host-test references). Never print secret values.
2. Cross-check the tool output against the code: confirm or refute each
   finding with file:line evidence; drop false positives explicitly.
3. Cover what the tool cannot: kernel/port coupling, board-layer drift vs
   `docs/ARCHITECTURE.md`, README claims vs `firmware/config.h` and
   `firmware/stm32f103.ld`, test coverage honesty (host vs hardware-bound).
4. Report: scope actually inspected, findings severity-ordered, and any
   area you could not inspect. Do not claim "complete" for uninspected parts.
   Make no edits.
