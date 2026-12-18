#!/usr/bin/env python3
"""PillOS unified build/test helper.

Delegates to each port's preserved build system. Does not fake toolchains.
"""
from __future__ import annotations
import argparse, os, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PORTS = {
    "stm32f103": "ports/stm32f103-bluepill",
    "bluepill": "ports/stm32f103-bluepill",
    "stm32f407": "ports/stm32f407-discovery",
    "stm32f4_discovery": "ports/stm32f407-discovery",
    "rp2040": "ports/rp2040-pico",
    "samd21": "ports/samd21-zero",
    "samd21_zero": "ports/samd21-zero",
    "nrf52840": "ports/nrf52840",
    "atmega328p": "ports/atmega328p-uno",
    "uno": "ports/atmega328p-uno",
    "portable": "pillos-portable",
}

CANONICAL = [
    ("stm32f103-bluepill", "ports/stm32f103-bluepill", "arm-none-eabi-gcc"),
    ("stm32f407-discovery", "ports/stm32f407-discovery", "arm-none-eabi-gcc"),
    ("rp2040-pico", "ports/rp2040-pico", "arm-none-eabi-gcc"),
    ("samd21-zero", "ports/samd21-zero", "arm-none-eabi-gcc"),
    ("nrf52840", "ports/nrf52840", "arm-none-eabi-gcc"),
    ("atmega328p-uno", "ports/atmega328p-uno", "avr-gcc"),
    ("pillos-portable", "pillos-portable", "platformio"),
]


def run(cmd, cwd):
    print("+", " ".join(cmd))
    return subprocess.call(cmd, cwd=str(cwd))


def cmd_list(_args):
    for name, path, toolchain in CANONICAL:
        p = ROOT / path
        mark = "ok" if p.exists() else "missing"
        print(f"{name:24s} {toolchain:20s} {path} [{mark}]")


def cmd_info(_args):
    print("PillOS monorepo")
    print("root:", ROOT)
    print("ports:")
    cmd_list(_args)


def resolve_port(name):
    if name in PORTS:
        return ROOT / PORTS[name]
    # allow direct path
    p = ROOT / name
    if p.exists():
        return p
    raise SystemExit(f"Unknown port '{name}'. Run: python tools/pillos.py list")


def cmd_build(args):
    port = resolve_port(args.port)
    if port.name == "pillos-portable":
        return sys.exit(run(["pio", "run"] + (["-e", args.env] if args.env else []), cwd=port))
    cmd = ["make"]
    if args.target:
        cmd.append(args.target)
    sys.exit(run(cmd, cwd=port))


def cmd_test(args):
    if args.port:
        port = resolve_port(args.port)
        if port.name == "pillos-portable":
            print("pillos-portable uses CI audit / PlatformIO builds; no host unit test runner here.")
            sys.exit(0)
        sys.exit(run(["make", "test"], cwd=port))
    # all host tests
    rc = 0
    for name, path, _tc in CANONICAL:
        if name == "pillos-portable":
            continue
        p = ROOT / path
        if (p / "tests" / "host_test.c").exists():
            print(f"\n== {name} ==")
            r = run(["make", "test"], cwd=p)
            rc = rc or r
    sys.exit(rc)


def cmd_clean(args):
    port = resolve_port(args.port)
    if port.name == "pillos-portable":
        sys.exit(run(["pio", "run", "-t", "clean"], cwd=port))
    sys.exit(run(["make", "clean"], cwd=port))


def main():
    ap = argparse.ArgumentParser(prog="pillos.py")
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("list")
    sub.add_parser("info")
    b = sub.add_parser("build")
    b.add_argument("port")
    b.add_argument("--env", help="PlatformIO env (portable)")
    b.add_argument("--target", help="make target")
    t = sub.add_parser("test")
    t.add_argument("port", nargs="?")
    c = sub.add_parser("clean")
    c.add_argument("port")
    args = ap.parse_args()
    {"list": cmd_list, "info": cmd_info, "build": cmd_build, "test": cmd_test, "clean": cmd_clean}[args.cmd](args)


if __name__ == "__main__":
    main()
