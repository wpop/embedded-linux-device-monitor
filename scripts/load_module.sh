#!/usr/bin/env bash
set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
KERNEL_MODULE="$PROJECT_ROOT/kernel/embedded_monitor.ko"

echo "[load_module] Loading kernel module..."
echo "[load_module] Module: $KERNEL_MODULE"

sudo insmod "$KERNEL_MODULE"

echo "[load_module] Done."
