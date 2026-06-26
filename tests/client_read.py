#!/usr/bin/env python3

"""
Simple userspace client for /dev/embedded_monitor.

This script reads one telemetry line from the simulated Embedded Linux
character device.
"""

from pathlib import Path


DEVICE_PATH = Path("/dev/embedded_monitor")


def main() -> int:
    if not DEVICE_PATH.exists():
        print(f"ERROR: device not found: {DEVICE_PATH}")
        print("Hint: run ./scripts/load_module.sh first")
        return 1

    try:
        telemetry = DEVICE_PATH.read_text(encoding="utf-8").strip()
    except PermissionError:
        print(f"ERROR: permission denied: {DEVICE_PATH}")
        print("Hint: run with sudo")
        return 1

    print(f"Telemetry: {telemetry}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
