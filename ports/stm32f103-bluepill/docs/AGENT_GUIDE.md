# Agent Guide — using the PillOS engineering team

Run OpenCode from the repo root (`opencode` in the TUI, or `opencode run`
headlessly). Project agents/commands are discovered automatically from
`.opencode/agents/` and `.opencode/commands/`; `AGENTS.md` conventions are
loaded into every session.

## Talking to specialists

Ask the primary agent to delegate, e.g.:

```text
Use the security subagent to audit shell/calc input handling.
Use the researcher subagent to find why the stack pool is static 12 KiB (git blame).
Have the testing agent add overflow cases for calc, then run the suite twice.
Review my current diff with the code-reviewer subagent.
```

Or switch primary agent with the orchestrator in charge:

```text
Orchestrate: add a `ps`-style task CPU accounting — delegate, build, test, and summarize evidence.
```

## Commands (type in the TUI)

| Command | Runs as | Example |
|---|---|---|
| `/audit [scope]` | researcher | `/audit firmware` |
| `/challenge [focus]` | architect | `/challenge scheduler scalability` |
| `/optimize [target]` | performance | `/optimize i2c_bitbang` |
| `/security [scope]` | security | `/security .github/workflows` |
| `/test-gap [module]` | testing | `/test-gap ringbuf` |
| `/unfinished` | researcher | `/unfinished` |
| `/roadmap [theme]` | orchestrator | `/roadmap v1.1` |
| `/explain <subsystem>` | general | `/explain context switching` |
| `/dependencies` | security | `/dependencies` |
| `/failure-test [area]` | testing | `/failure-test calc` |
| `/improve [area]` | orchestrator | `/improve docs` |

Commands accept free-text `$ARGUMENTS`; omitting the argument runs the
general version of the task.

## On GitHub (after setup — docs/SETUP_GUIDE.md)

```text
/oc review this PR          (PR comment — AI review summary)
/oc investigate this issue  (issue comment — analysis; fix attempt only when clear)
/oc fix this bug, add a regression test, open a PR, do not merge
```

`/oc audit`, `/oc security`, `/oc challenge`, `/oc test-gap`, `/oc optimize`
work the same way as issue/PR comments — the prompt after `/oc` is free text
sent to the repo's configured OpenCode agents.

## Ground rules (enforced in prompts + permissions)

- No fabricated test results: every agent must show commands it actually ran.
- No merges, force-pushes, or flashing — denied in `opencode.jsonc`.
- "Unused" requires whole-tree reference checks; hardware-bound code is
  never declared tested from the host.
- Trivial work never spawns multiple agents (orchestrator decides).
