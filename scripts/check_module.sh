#!/usr/bin/env bash
set -e

MODULE_NAME="embedded_monitor"

echo "[check_module] Checking loaded modules..."
lsmod | grep "$MODULE_NAME" || echo "[check_module] Module is not loaded."

echo
echo "[check_module] Recent dmesg messages:"
dmesg | grep "$MODULE_NAME" | tail -10
