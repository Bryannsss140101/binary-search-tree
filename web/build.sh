#!/bin/sh
set -e
cd "$(dirname "$0")"
clang++ --target=wasm32 -std=c++20 -O2 -Wall -Wextra \
    -ffreestanding -fno-exceptions -fno-rtti -nostdlib -mbulk-memory \
    -Iwasm/shim -I../include \
    -Wl,--no-entry -Wl,--strip-all -Wl,-z,stack-size=4194304 \
    wasm/bst.cpp -o bst.wasm
