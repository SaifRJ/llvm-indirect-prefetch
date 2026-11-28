#!/usr/bin/env bash

set -e
cd "$(dirname "$0")"
case "$1" in
    setup) rm -rf build && cmake -G Ninja -B build -DCMAKE_CXX_COMPILER=clang++-22 -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ;;
    build) cmake --build build ;;
    run) cmake --build build && opt-22 -load-pass-plugin=./build/libIndirectPrefetch.so -passes=indirect-prefetch -disable-output "${2:-test/sum.ll}" ;;
    ir) clang-22 -O1 -S -emit-llvm "$2" -o "${2%.c}.ll" ;;
    *) echo "Usage: ./dev.sh setup | build | run [file.ll] | ir file.c" ;;
esac