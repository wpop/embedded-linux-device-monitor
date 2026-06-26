# Demo

This demo shows the full Embedded Linux monitoring path: a kernel module exposes simulated telemetry through `/dev/embedded_monitor`, the C++ daemon reads it, and Lua alarm rules decide whether the telemetry is normal or alarming.

## End-to-End Demo

Run from the project root:

```sh
./scripts/demo.sh
```

The demo script:

1. Builds the kernel module.
2. Builds the C++ daemon.
3. Loads the kernel module.
4. Runs the daemon through `/dev/embedded_monitor`.
5. Runs the built-in alarm test.
6. Unloads the kernel module.

## Example Output

Normal telemetry:

```text
temperature=42 voltage=3.31 current=0.52 status=OK
Alarm: OK
```

Built-in alarm test:

```sh
./build/daemon/embedded-monitor-daemon --rules rules/alarm_rules.lua --test-alarm
```

```text
temperature=85 voltage=3.31 current=0.52 status=HOT
Alarm: ACTIVE
```

## Lua Runtime Configuration

Alarm thresholds are loaded from:

```text
rules/alarm_rules.lua
```

Changing `temperature_max` changes alarm behavior without recompiling the C++ daemon.

## Useful Commands

```sh
./scripts/build_kernel.sh
cmake -S . -B build
cmake --build build
./scripts/load_module.sh
./scripts/run_daemon.sh
./scripts/unload_module.sh
sudo python3 tests/client_read.py
```
