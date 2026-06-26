#!/usr/bin/env bash
set -e

MODULE_NAME="embedded_monitor"

echo "[unload_module] Checking module status..."

if ! lsmod | grep -q "^${MODULE_NAME}"; then
    echo "[unload_module] Module is not loaded: $MODULE_NAME"
    exit 0
fi

echo "[unload_module] Unloading kernel module..."
echo "[unload_module] Module: $MODULE_NAME"

sudo rmmod "$MODULE_NAME"

echo "[unload_module] Done."
