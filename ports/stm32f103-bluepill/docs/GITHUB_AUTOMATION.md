# GitHub Automation — workflows, triggers, permissions

All workflows live in `.github/workflows/`. Static jobs always run and need
no secrets. AI jobs are off until you enable them (SETUP_GUIDE.md §GitHub).

| Workflow | Trigger | What it does | Writes? |
|---|---|---|---|
| `ci.yml` | push/PR to `main` | Host tests (`gcc tests/host_test.c`) + firmware build (`make` with gcc-arm-none-eabi) + size report | no |
| `pr-intelligence.yml` | PR opened/synchronize/reopened | One updating Bot comment: risk map (kernel/port/startup/linker/config flagged), firmware-without-tests warning, TODO/secret-pattern scan of added lines (values never echoed) | PR comment only |
| `issue-intelligence.yml` | issue opened | Applies existing keyword labels (`firmware`, `build`, `documentation`, `bug`, `question` — only if they exist in the repo), lists likely files, asks for missing repro details on brief reports | labels + comment |
| `weekly-audit.yml` | cron Mon 06:00 UTC + manual dispatch (`dry_run` input) | Runs `tools/audit_repo.py`, uploads report artifacts, opens ONE deduplicated `[weekly-audit]` issue if findings exist (searches open issues first) | issue (unless dry run) |
| `opencode-trigger.yml` | issue/PR review comments containing `/oc` or `/opencode` | Canonical OpenCode GitHub Action (`sst/opencode/github@latest`): answers in-thread; on issues it can branch + open a PR; **never merges**. Runs only if repo variable `OPENCODE_ENABLED=true`. The action itself checks the commenter's permissions | branch/PR/comment when invoked |
| `autonomous-bugfix.yml` | issue labeled `autonomous-fix` (+ `OPENCODE_ENABLED=true`) | Readiness checklist comment (description depth, referenced files exist, vague language), applies `bugfix-in-progress`, posts the exact `/oc` fix instruction for a maintainer | labels + comment |

## Intended autonomous bug-fixing flow

1. Maintainer triages a clear bug and applies `autonomous-fix`
   (only users with triage/write permission can label — that *is* the approval).
2. `autonomous-bugfix.yml` validates readiness; if the issue is vague it says so.
3. Maintainer comments the `/oc …` fix instruction from the gate comment.
4. OpenCode investigates, branches `fix/…`, makes a minimal change + regression
   test, runs build/tests, opens a PR that links the issue.
5. `ci.yml` + `pr-intelligence.yml` run on the PR; a human reviews and merges.
   Nothing auto-merges, ever.

## Recursion & loop safety

- Bot comments never contain `/oc`, so the trigger cannot self-fire.
- `pr-intelligence` updates a single marker comment instead of spamming.
- Weekly audit dedupes by open-issue title search.
- Workflows triggered by `pull_request` (not `_target`) get a read-only
  token on forks and **no secrets** — fork PR code is never executed by
  the AI jobs; `/oc` on a fork PR runs under the action's own permission
  assertions with the commenter's rights.

## Required configuration

Secrets/variables (Settings → Secrets and variables → Actions) — see
SETUP_GUIDE.md: secret `ANTHROPIC_API_KEY`, variables `OPENCODE_ENABLED`,
`OPENCODE_MODEL`. Without them, only the static workflows run; the `/oc`
and bugfix-gate jobs stay skipped by design.
