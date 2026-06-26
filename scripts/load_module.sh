#!/usr/bin/env bash
set -e

MODULE_NAME="embedded_monitor"

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
KERNEL_MODULE="$PROJECT_ROOT/kernel/${MODULE_NAME}.ko"

echo "[load_module] Checking module status..."

if lsmod | grep -q "^${MODULE_NAME}"; then
    echo "[load_module] Module is already loaded: $MODULE_NAME"
    exit 0
fi

echo "[load_module] Loading kernel module..."
echo "[load_module] Module file: $KERNEL_MODULE"

sudo insmod "$KERNEL_MODULE"

echo "[load_module] Done."
