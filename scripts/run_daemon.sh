#!/usr/bin/env bash
set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DAEMON="$PROJECT_ROOT/build/daemon/embedded-monitor-daemon"
RULES_FILE="$PROJECT_ROOT/rules/alarm_rules.lua"

echo "[run_daemon] Checking daemon executable..."

if [[ ! -x "$DAEMON" ]]; then
    echo "[run_daemon] ERROR: daemon executable not found:"
    echo "[run_daemon] $DAEMON"
    echo
    echo "[run_daemon] Build it first:"
    echo "[run_daemon] cmake -S . -B build"
    echo "[run_daemon] cmake --build build"
    exit 1
fi

echo "[run_daemon] Checking rules file..."

if [[ ! -f "$RULES_FILE" ]]; then
    echo "[run_daemon] ERROR: rules file not found:"
    echo "[run_daemon] $RULES_FILE"
    exit 1
fi

echo "[run_daemon] Running daemon..."
echo "[run_daemon] Executable: $DAEMON"
echo "[run_daemon] Rules file: $RULES_FILE"

sudo "$DAEMON" --rules "$RULES_FILE"
