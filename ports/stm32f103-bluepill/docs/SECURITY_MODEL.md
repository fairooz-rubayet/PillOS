# Security Model — autonomous engineering system

## Principles

1. **Least privilege per workflow.** Every workflow declares top-level
   `permissions:`; jobs get only what their step needs (table below).
2. **Static before AI.** Always-on automation (CI, PR/issue intelligence,
   weekly audit) uses no secrets and executes no PR code — it reads patches
   through the GitHub API.
3. **AI on explicit human invocation only.** OpenCode-in-Actions runs solely
   on `/oc` comments or the `autonomous-fix` label, both of which require
   repo permission to perform. Repo variable `OPENCODE_ENABLED=true` is a
   kill switch.
4. **No auto-merge, ever.** Agent output lands as PRs for human review;
   `opencode.jsonc` denies `gh pr merge`, force-push, and flashing commands
   for local agents as a second layer.
5. **Secrets never reach logs.** The audit tool redacts values; the PR
   scanner reports filenames only. API keys live in Actions secrets, are
   passed as env to the action step only, and are never echoed.

## Permission table

| Workflow | contents | pull-requests | issues | id-token |
|---|---|---|---|---|
| ci.yml | read | — | — | — |
| pr-intelligence.yml | read | write (comment) | — | — |
| issue-intelligence.yml | read | — | write (labels/comment) | — |
| weekly-audit.yml | read | — | write (deduped issue) | — |
| opencode-trigger.yml | write (branch/PR flow) | write | write | write (action token exchange) |
| autonomous-bugfix.yml | read | — | write (labels/comment) | — |

`opencode-trigger` is the only write-capable AI workflow, and the upstream
action asserts the triggering commenter's permissions before acting.
Keep its model/secret scope minimal; rotate `ANTHROPIC_API_KEY` it uses.

## Threat notes (specific to this repo)

- **Fork PRs:** `pull_request` events on forks receive a read-only token and
  no secrets; CI compiles the code (build only, no credentials present) —
  review workflows before adding any step that executes PR code with secrets.
- **Prompt injection via issue/PR text:** `/oc` prompts come from issue
  bodies/comments. Mitigation: only maintainers can trigger (action asserts
  permissions), the agent works on a branch and opens a PR (no direct push
  to `main`), and merges are manual. Treat agent PRs like untrusted
  contributor PRs.
- **Firmware input surface:** UART shell/`calc.c` parse untrusted serial
  input on-device. The `security` agent and `/failure-test` target bounds
  and overflow there; findings are host-testable for `calc`/`ringbuf` only.
- **Supply chain:** Actions are pinned to major versions (`@v4`/`@v5`/`@v7`,
  `sst/opencode/github@latest` per upstream guidance — pin to a SHA once
  your runner policy demands it and bump deliberately).

## Residual risk (accepted, documented)

- A maintainer-triggered `/oc` can still produce a plausible-but-wrong PR;
  CI + human review are the controls. Never widen `OPENCODE_ENABLED`
  workflows to `pull_request` auto-triggers without re-reviewing this doc.
- `tools/audit_repo.py` is pattern-based, not a SAST engine; pair it with
  the `security` agent for judgement calls.
