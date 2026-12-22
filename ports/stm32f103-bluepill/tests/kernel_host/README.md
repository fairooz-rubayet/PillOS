# Kernel host tests (scheduler policy)

Host-side tests for the portable half of `firmware/kernel.c`: task-create
bounds, stack-pool accounting, round-robin selection, time-slice expiry,
and delay/wake tick arithmetic (including the >2^31 ms clamp regression).

Run from the port directory:

```sh
python3 tests/kernel_host/run_host_kernel_test.py
# or
make test
```

How it works: `run_host_kernel_test.py` stages `kernel.c`/`kernel.h` into a
temp dir with stub `port.h`/`config.h`/`stm32f103_regs.h` headers
(`stubs/`), compiles with `-DPILLOS_HOST_TEST` (the `wfi` asm becomes a
no-op), and runs `host_main.c` assertions against the public kernel API.

Not covered here (by design): the PendSV context switch asm, SysTick
programming, `kernel_start()` first-switch path, and all hardware
behaviour. Those require a target or an emulator; cross-builds are
covered by `make` in the port directory.
