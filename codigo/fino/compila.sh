#!/bin/bash
# compila el movimiento de cuadro en cuadro a WebAssembly (clang con el destino wasm32 y lld)
set -e; cd "$(dirname "$0")"
clang --target=wasm32 -O3 -ffast-math -msimd128 -nostdlib -fno-builtin-memset -fno-builtin-memcpy -Wl,--no-entry -Wl,--export-dynamic -Wl,--export=__heap_base -Wl,--strip-all -o fino.wasm fino.c
