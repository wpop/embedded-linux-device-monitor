#!/usr/bin/env bash
set -e

MODULE_NAME="embedded_monitor"

echo "[unload_module] Unloading kernel module..."
echo "[unload_module] Module: $MODULE_NAME"

sudo rmmod "$MODULE_NAME"

echo "[unload_module] Done."
