# Security policy

PillOS is a small bare-metal teaching/research kernel. It has no memory
protection, no privilege separation beyond Cortex-M Thread/Handler modes,
no input authentication on the UART shell, and statically bounded task
stacks. **Do not deploy it as-is in safety- or security-critical products**
without a dedicated review (stack sizing, interrupt priorities, shell
exposure, and watchdog/fault handling all need product-specific work).

## Reporting a vulnerability

Do not open a public issue with exploit details. Use GitHub's private
vulnerability reporting on this repository if available, or contact the
maintainer through the GitHub profile. Include the port/board, affected
file and commit, a reproducer (host test or firmware configuration), and
impact. Reports are handled on a best-effort basis.

Kernel areas of particular interest for reports: scheduler/stack
accounting (`kernel_create_task`), tick/delay arithmetic, context-switch
code (`PendSV` handlers), and interrupt priority configuration.
