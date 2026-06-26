#!/usr/bin/env bash
set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DAEMON="$PROJECT_ROOT/build/daemon/embedded-monitor-daemon"

echo "[test_daemon_alarm] Checking daemon executable..."

if [[ ! -x "$DAEMON" ]]; then
    echo "[test_daemon_alarm] ERROR: daemon executable not found:"
    echo "[test_daemon_alarm] $DAEMON"
    echo
    echo "[test_daemon_alarm] Build it first:"
    echo "[test_daemon_alarm] cmake -S . -B build"
    echo "[test_daemon_alarm] cmake --build build"
    exit 1
fi

echo "[test_daemon_alarm] Running alarm test mode..."

OUTPUT="$("$DAEMON" --test-alarm)"

echo "$OUTPUT"

if echo "$OUTPUT" | grep -q "Alarm: ACTIVE"; then
    echo "[test_daemon_alarm] PASS"
else
    echo "[test_daemon_alarm] FAIL: expected 'Alarm: ACTIVE'"
    exit 1
fi
