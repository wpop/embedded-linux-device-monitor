# Embedded Linux Device Monitor

A compact Embedded Linux portfolio project that simulates a device monitoring stack without requiring real embedded hardware.

The project exposes simulated telemetry through a Linux kernel character device at `/dev/embedded_monitor`, reads it from a C++14 userspace daemon, and evaluates alarm thresholds from Lua 5.4 rules loaded at runtime. Alarm behavior can be changed by editing the Lua rules file without recompiling the C++ daemon.

## Components

- Linux kernel module: `kernel/embedded_monitor.c`
- Character device: `/dev/embedded_monitor`
- C++14 daemon built with CMake: `daemon/`
- Lua 5.4 alarm rules: `rules/alarm_rules.lua`
- Bash build/run/demo scripts: `scripts/`
- Python client for direct device reads: `tests/client_read.py`

## Quick Demo

Run the end-to-end demo script from the project root:

```sh
./scripts/demo.sh
```

The demo builds the kernel module and daemon, loads the module, runs the daemon against `/dev/embedded_monitor`, runs a built-in alarm test, and unloads the module.

## Demo Screenshot

![Demo output](docs/images/demo_output.png)

## Manual Build

```sh
./scripts/build_kernel.sh
cmake -S . -B build
cmake --build build
```

## Manual Run

```sh
./scripts/load_module.sh
./scripts/run_daemon.sh
./scripts/unload_module.sh
```

To read the device directly with the Python client:

```sh
sudo python3 tests/client_read.py
```

## Daemon Options

```text
embedded-monitor-daemon [--rules <file>] [--test-alarm] [--help]
```

- `--rules <file>`: load alarm thresholds from a Lua rules file.
- `--test-alarm`: run built-in high-temperature telemetry instead of reading the device.
- `--help`: print command-line help.

## Example Output

Normal telemetry from the kernel module:

```text
Raw telemetry: temperature=42 voltage=3.31 current=0.52 status=OK
Temperature: 42
Alarm: OK
```

Built-in test alarm:

```text
Raw telemetry: temperature=85 voltage=3.31 current=0.52 status=HOT
Temperature: 85
Alarm: ACTIVE
```

## Notes

- Run commands from the project root.
- Loading and unloading the kernel module may require `sudo`.
- The default rules file is `rules/alarm_rules.lua`.

<!-- README formatting refresh -->
