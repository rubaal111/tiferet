#!/bin/bash
# compila el codificador de ProRes a WebAssembly (clang con el destino wasm32 y lld)
set -e; cd "$(dirname "$0")"
clang --target=wasm32 -O3 -msimd128 -mbulk-memory -ffast-math -nostdlib -fno-builtin-memcpy -Wl,--no-entry -Wl,--export-memory -Wl,-z,stack-size=65536 -Wl,--strip-all -Wall -o prores.wasm prores.c
