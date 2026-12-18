---
description: Generate a prioritized PillOS engineering roadmap
agent: orchestrator
subagent: true
---

Generate a prioritized engineering roadmap for PillOS, scoped to: $ARGUMENTS

1. Gather evidence first: `python tools/audit_repo.py` output, README
   roadmap section, `git log --oneline -30` velocity, open TODO markers.
2. Delegate in parallel: `researcher` for unfinished/debt inventory,
   `architect` for structural risks, `testing` for coverage gaps,
   `security` for hardening items. (Use the orchestrator's subagent
   permissions; keep subtasks file-disjoint.)
3. Merge into one roadmap: items with impact, effort (S/M/L), affected
   files, dependencies between items, and a release grouping (next patch /
   next minor / backlog). Every item needs evidence (file:line or commit),
   not opinion. No edits — the roadmap is the deliverable; write it here
   and offer to save it under `docs/` if wanted.
