# PillOS Autonomous Engineering System — Architecture

Layers, bottom-up. Everything here is real configuration in this repo
(OpenCode V2 syntax per https://opencode.ai/docs/agents and /docs/commands;
note V2 discovers `.opencode/agents/` and `.opencode/commands/` — plural —
the legacy singular directories still work but are not used).

```
GitHub events ──► Actions ──► static checks (no secrets, always on)
                            └─► /oc comments ──► OpenCode in Actions
                                                  (gated: vars + secret)

Local OpenCode ─► Orchestrator (primary-capable)
                    ├─► architect · security · performance (read-only)
                    ├─► testing (tests/ only)
                    ├─► code-reviewer (independent, read-only)
                    ├─► researcher (archaeology, read-only)
                    └─► release-readiness (read-only gate)

Shared tooling: tools/audit_repo.py (static audit, used by /audit + CI)
Guardrails: opencode.jsonc (deny merge/force-push/flash) + AGENTS.md
```

## Agents (`.opencode/agents/`)

| Agent | Mode | Can edit | Shell | Purpose |
|---|---|---|---|---|
| `orchestrator` | all | yes (workflows ask) | yes (merge/force-push/flash denied) | Decompose, delegate disjoint subtasks, consolidate, verify; runs Engineering Competition only when warranted |
| `architect` | subagent | no | git log/blame/show only | Coupling, portability of kernel/port/board split |
| `security` | subagent | no | audit tool + git read | Secret scan, input handling, workflow least-privilege |
| `performance` | subagent | no | build/test/size only | Flash/RAM budget, tick/context-switch cost (measured) |
| `testing` | subagent | `tests/**` only | build+host tests | Coverage gaps, edge cases, flake hunting |
| `code-reviewer` | subagent | no | diff/log + host tests | Independent review; never reviews its own change |
| `researcher` | subagent | no | git + audit tool | Archaeology, unfinished work, debt, doc drift |
| `release-readiness` | subagent | no | build/tests/git read | GO/NO-GO gate before tagging |

No agent pins a model — each inherits the session model, so the system works
with whatever provider the maintainer configures (see docs/SETUP_GUIDE.md).

## Delegation rules

- Subagents run in fresh child sessions in the background; the orchestrator
  owns file allocation so parallel work never overlaps.
- Only `orchestrator` may launch specialists (its permission list); other
  agents cannot spawn agents — keeps token spend and blast radius bounded.
- Every claim must be re-verified by the consolidator (build/test outputs),
  per AGENTS.md. Agents must not fabricate results or coverage.

## Advanced capabilities (mission §5) — where each lives

| Capability | Implementation |
|---|---|
| A. Code Archaeologist | `researcher` agent (git log/blame/show mandate) |
| B. Bug Pattern Hunter | `researcher` role 3; also `/unfinished` |
| C. Technical Debt Tracker | `researcher` output format + weekly-audit issues |
| D. Documentation Synchronizer | `researcher` role 4 + audit tool broken-link check |
| E. Feature Archaeologist | `researcher` role 2 + `/unfinished` command |
| F. Failure Simulator | `testing` agent + `/failure-test` (host-simulable failures only; hardware paths declared untestable from host) |
| G. Release Readiness Agent | `release-readiness` agent + checklist in its prompt |
| H. Engineering Competition | Orchestrator protocol (two independent proposals → `code-reviewer` compares on correctness/simplicity/maintainability/performance); trivial tasks explicitly excluded |

## Commands (`.opencode/commands/`)

`/audit` `/challenge` `/optimize` `/security` `/test-gap` `/unfinished`
`/roadmap` `/explain` `/dependencies` `/failure-test` `/improve` — see
`docs/AGENT_GUIDE.md`. Each is a thin, repo-specific prompt template bound to
its specialist agent; `$ARGUMENTS` is never interpolated into shell blocks.

## Hard limits (by design)

Agents cannot merge PRs, force-push, or flash hardware (denied in
`opencode.jsonc` and agent permissions). CI cannot flash either — no
hardware exists in runners. Unattended fixing happens only through the
label-gated flow in `docs/GITHUB_AUTOMATION.md`, and even then the output
is a PR for human review.
