#!/usr/bin/env bash
# Cài bộ công cụ C++ trên Ubuntu (WSL2 hoặc máy thật).
set -euo pipefail

sudo apt-get update
sudo apt-get install -y \
    build-essential clang clang-format clang-tidy cmake ninja-build \
    gdb valgrind strace lsof netcat-openbsd git gh

echo
g++ --version | head -n 1
cmake --version | head -n 1
echo "ninja $(ninja --version)"
gdb --version | head -n 1
echo "Xong. Tiếp theo: ./scripts/ex.sh ex01_layout"
