#!/usr/bin/env bash
set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DAEMON="$PROJECT_ROOT/build/daemon/embedded-monitor-daemon"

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

echo "[run_daemon] Running daemon..."
echo "[run_daemon] Executable: $DAEMON"

sudo "$DAEMON"
