---
description: Discover unfinished features, TODOs, and abandoned code in PillOS
agent: researcher
subagent: true
---

Discover unfinished or abandoned work in: $ARGUMENTS

1. Run `python tools/audit_repo.py` for TODO/FIXME/XXX/HACK markers, then
   verify each in context (real debt vs benign note).
2. Compare README "Roadmap ideas" and `docs/ARCHITECTURE.md` extensions
   against the code: which items exist, which are stubs, which are absent?
3. Hunt config switches in `firmware/config.h` that nothing reads, and
   firmware functions unreachable from `main.c` (verify with full-tree
   grep before calling anything dead — never recommend deletion on
   suspicion alone).
4. Use `git log` to find work started and silently dropped.

Output: classified list (genuinely unfinished / stale doc / dead-once-
verified) with file:line evidence and recommended next action per item.
Read-only.
