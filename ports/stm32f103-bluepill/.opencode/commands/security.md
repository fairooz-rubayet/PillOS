---
description: Security assessment of PillOS firmware inputs and CI/token config
agent: security
subagent: true
---

Perform a security assessment scoped to: $ARGUMENTS

1. Run `python tools/audit_repo.py` — report secret-pattern findings by
   file:line only; never reproduce a secret value.
2. Audit input handling: UART/shell parsing (`shell.c`, `calc.c`,
   `ringbuf.h`) for bounds, overflow, and malformed-input behavior that a
   hostile or garbled serial stream could trigger.
3. Audit automation: every `.github/workflows/*.yml` for least-privilege
   `permissions:`, unsafe triggers (`pull_request_target` executing PR
   code), secrets echoed to logs, and third-party actions pinned loosely.
4. Check history (`git log`) for previously committed secrets.
Read-only: findings with concrete fixes, severity-ordered. No dependency
vulnerability claims without a scanner/advisory citation.
