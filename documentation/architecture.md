# PillOS Ecosystem Architecture

PillOS is an ecosystem, not a monorepo. Each repository keeps its own history and purpose.

## Layers

```text
                    +---------------------------+
                    |        PillOS Hub         |
                    |  identity / index / docs  |
                    +-------------+-------------+
                                  |
        +-------------------------+-------------------------+
        |                         |                         |
+-------v--------+      +---------v----------+     +--------v---------+
|   Core OS      |      |  Hardware / PCB    |     | Systems / Labs   |
| PillOS ports   |      | boards, control,   |     | tools, monitors, |
| (bare-metal C) |      | power, fabrication |     | analyzers, sims  |
+-------+--------+      +---------+----------+     +--------+---------+
        |                         |                         |
        +-------------------------+-------------------------+
                                  |
                       +----------v-----------+
                       | Research / Education |
                       | signals, algorithms  |
                       +----------------------+
```

## Core OS (flagship)

The PillOS kernel line is a family of bare-metal microcontroller OS ports:
- shared concept: preemptive round-robin, static memory, UART shell, drivers
- per-port implementation: startup/linker/clock/UART/GPIO/context switch

Ports are separate repos to keep build targets and hardware assumptions isolated.

## Hardware / PCB

PCB and control projects (KiCad, MCU-based boards) live as independent repos with schematics/board files/images. They may interface with firmware projects but are not merged into the kernel repos.

## Systems / Labs

Software tools and experiments (protocol analyzers, monitors, circuit lab, PCB tooling) that support the same engineering workflow.

## Research / Education

Signal-processing and algorithm implementations used for learning and reusable building blocks. These are documented honestly (synthetic benchmarks/datasets labeled as such).

## Integration rule

Hub links out to repos; repos link back to hub. No code is force-merged.
