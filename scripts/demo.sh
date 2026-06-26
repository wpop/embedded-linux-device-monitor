#!/usr/bin/env bash
set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DAEMON="$PROJECT_ROOT/build/daemon/embedded-monitor-daemon"
RULES_FILE="$PROJECT_ROOT/rules/alarm_rules.lua"

echo "[demo] Project root: $PROJECT_ROOT"
echo

echo "[demo] Step 1: Build kernel module"
"$PROJECT_ROOT/scripts/build_kernel.sh"
echo

echo "[demo] Step 2: Build C++ daemon"
cmake -S "$PROJECT_ROOT" -B "$PROJECT_ROOT/build"
cmake --build "$PROJECT_ROOT/build"
echo

echo "[demo] Step 3: Load kernel module"
"$PROJECT_ROOT/scripts/load_module.sh"
echo

echo "[demo] Step 4: Run daemon through /dev/embedded_monitor"
"$PROJECT_ROOT/scripts/run_daemon.sh"
echo

echo "[demo] Step 5: Run built-in alarm test"
"$DAEMON" --rules "$RULES_FILE" --test-alarm
echo

echo "[demo] Step 6: Unload kernel module"
"$PROJECT_ROOT/scripts/unload_module.sh"
echo

echo "[demo] Done."
