---
description: Find and ship one small, high-value PillOS improvement
agent: orchestrator
subagent: true
---

Find and implement ONE small, high-value improvement in: $ARGUMENTS

1. Pick the highest value-per-risk item you can evidence (stale doc line,
   missing config knob, one-boundary bug, test gap). State the evidence.
2. Delegate the change to the single right specialist (no competition for
   trivial work), keep it to one focused diff, and have `code-reviewer`
   review it independently before you accept it.
3. Verify yourself: `python tools/build.py`, host tests, and
   `python tools/audit_repo.py` — report actual outputs.
4. Summarize: what changed, why, test evidence, and how to revert.
   No merges, no force-pushes, no hardware flashing.
