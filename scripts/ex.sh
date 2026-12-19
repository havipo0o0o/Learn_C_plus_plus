#!/usr/bin/env bash
# Build và chạy một bài tập.
#   ./scripts/ex.sh <bài> [tên test cần lọc]
#   PRESET=release ./scripts/ex.sh <bài>      (mặc định: asan)
set -euo pipefail

if [[ $# -lt 1 ]]; then
    sed -n '2,4p' "$0"
    exit 2
fi

cd "$(dirname "$0")/.."
name=$1
shift
preset=${PRESET:-asan}

cmake --preset "$preset" >/dev/null
cmake --build --preset "$preset" --target "$name"
exec "$(find "build/$preset" -type f -name "$name")" "$@"
