#!/usr/bin/env bash
set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
KERNEL_DIR="$PROJECT_ROOT/kernel"

echo "[build_kernel] Building kernel module..."
echo "[build_kernel] Kernel dir: $KERNEL_DIR"

make -C "$KERNEL_DIR"

echo "[build_kernel] Done."
