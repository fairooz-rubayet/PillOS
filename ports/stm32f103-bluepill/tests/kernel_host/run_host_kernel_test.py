#!/usr/bin/env python3
"""Build and run the PillOS kernel scheduler-policy host test.

Stages firmware/kernel.c + kernel.h into a temp dir together with the
stub headers in stubs/ (quoted #include "..." would otherwise resolve
to the real firmware/ headers first), compiles with the host C compiler
using -DPILLOS_HOST_TEST, and runs the resulting binary.

Usage:  python3 tests/kernel_host/run_host_kernel_test.py [--cc gcc]
Exit code is the test binary's exit code (0 = all checks passed).
"""
import argparse
import pathlib
import shutil
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
PORT = HERE.parents[1]
FIRMWARE = PORT / "firmware"
STUBS = HERE / "stubs"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cc", default="gcc")
    args = ap.parse_args()

    exe_name = "kernel_host_test.exe" if sys.platform.startswith("win") else "kernel_host_test"
    with tempfile.TemporaryDirectory() as tmp:
        build = pathlib.Path(tmp)
        for name in ("kernel.c", "kernel.h"):
            shutil.copy2(FIRMWARE / name, build / name)
        for stub in STUBS.glob("*.h"):
            shutil.copy2(stub, build / stub.name)
        shutil.copy2(HERE / "host_main.c", build / "host_main.c")

        exe = build / exe_name
        cmd = [
            args.cc, "-std=c11", "-Wall", "-Wextra", "-pedantic",
            "-DPILLOS_HOST_TEST", "-I", str(build),
            str(build / "host_main.c"), str(build / "kernel.c"),
            "-o", str(exe),
        ]
        print("+", " ".join(cmd))
        r = subprocess.run(cmd)
        if r.returncode != 0:
            print("host compile FAILED")
            return r.returncode
        r = subprocess.run([str(exe)])
        return r.returncode


if __name__ == "__main__":
    sys.exit(main())
