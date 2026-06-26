#!/usr/bin/env bash
set -e

mkdir -p \
  kernel \
  daemon/include/embedded_monitor \
  daemon/src \
  rules \
  scripts \
  tests \
  docs \
  build

touch README.md
touch LICENSE
touch .gitignore

touch kernel/embedded_monitor.c
touch kernel/Makefile

touch CMakeLists.txt
touch daemon/CMakeLists.txt
touch daemon/src/main.cpp

touch rules/alarm_rules.lua

touch scripts/build_kernel.sh
touch scripts/load_module.sh
touch scripts/unload_module.sh
touch scripts/run_daemon.sh

touch tests/client_read.py

touch docs/architecture.md
touch docs/debugging.md
touch docs/demo.md

chmod +x scripts/*.sh

echo "Project structure updated."
