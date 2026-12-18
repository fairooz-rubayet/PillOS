# Setup Guide — PillOS autonomous engineering system

## Local (OpenCode in this repo)

1. Install OpenCode: follow https://opencode.ai/docs (CLI/TUI).
2. Clone and enter the repo; agents/commands are auto-discovered from
   `.opencode/` — try `/audit firmware` or ask: *"Use the security
   subagent to audit the shell input handling."*
3. Tools the agents shell out to (already required by PillOS itself):
   GNU Arm toolchain (`arm-none-eabi-gcc`), `gcc`, `make`, Python 3.
   Verify: `python tools/build.py` and the host test build in AGENTS.md.
4. Optional: configure your model/provider per https://opencode.ai/docs/config
   (agents intentionally pin no model — they inherit your session model).

## GitHub (one-time, ~5 minutes)

Static workflows (CI, PR/issue intelligence, weekly audit) need **nothing** —
they start working as soon as this lands on `main`.

> **Current configuration (owner decision): GitHub AI is OFF.**
> `OPENCODE_ENABLED` is intentionally unset — no API key, no cloud AI cost.
> The agents work fully locally in OpenCode on your own machine, and the
> static workflows above run free on GitHub. Follow the steps below only if
> you later decide you want `/oc` AI comments on GitHub.

For `/oc` AI features (optional, currently disabled by design):

1. **Secret:** Settings → Secrets and variables → Actions → *New repository
   secret* → name `ANTHROPIC_API_KEY`, value your Anthropic API key.
   (Using OpenCode Zen instead? Swap the env name to `OPENCODE_API_KEY`
   and set `OPENCODE_MODEL` to an `opencode/…` model in the workflow.)
2. **Variable:** same page → *Variables* tab → `OPENCODE_ENABLED` = `true`.
   Optional: `OPENCODE_MODEL` (e.g. `anthropic/claude-sonnet-4-20250514`).
3. **Labels (optional):** create `firmware`, `build`, `documentation`,
   `bug`, `question`, `autonomous-fix` so issue triage can apply them
   (`bugfix-in-progress` is auto-created by the bugfix gate workflow).

## Smoke tests after enabling

```bash
# 1) CI + PR intelligence: open any PR → CI green, one Bot summary comment.
# 2) Weekly audit dry run (no issue created):
gh workflow run weekly-audit.yml -f dry_run=true
gh run watch            # then download/check the audit artifacts

# 3) /oc: comment on any issue you own:
#    /oc summarize this issue and suggest next steps
# 4) Bugfix gate: label a clear, well-described bug `autonomous-fix`
#    → readiness comment appears; then comment the /oc fix instruction.
```

## Troubleshooting

| Symptom | Likely cause / fix |
|---|---|
| `/oc` does nothing | `OPENCODE_ENABLED` not `true`, or secret missing. Check Actions tab for a skipped/filtered run of "OpenCode (/oc)". |
| `/oc` job fails with auth errors | Wrong/expired `ANTHROPIC_API_KEY`, or model name in `OPENCODE_MODEL` invalid for that provider. |
| PR intelligence comment missing | Workflow didn't run on `main` yet (workflows only trigger from the default branch) or PR from a fork without comment permission — check the run log. |
| Weekly audit issue not created | `dry_run=true`, findings = 0, or an open `[weekly-audit]` issue already exists (dedupe by design). Check artifacts first. |
| Firmware build fails in CI but passes locally | Toolchain version drift: CI uses apt `gcc-arm-none-eabi`; compare `arm-none-eabi-gcc --version` locally vs the run log. |
| Agent edits something unexpected locally | `opencode.jsonc` guardrails + per-agent permissions should have stopped merges/flashes; review `git diff` before committing — agents never commit on their own unless asked. |

## Updating the system

Agents/commands reload live in OpenCode (no restart; `/reload` forces it).
Workflow changes merge through PRs like any other change — `ci.yml` guards
them. Re-run `python tools/audit_repo.py` after edits; it also flags
workflows missing top-level `permissions:`.
