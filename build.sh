#!/bin/sh
# Compile ulang kode C ke WebAssembly (OPSIONAL, file jurusan.wasm sudah disertakan).
# Butuh LLVM clang dengan target wasm32 dan wasm-ld.
clang --target=wasm32 -nostdlib -O2 -Wall -Wl,--no-entry -o jurusan.wasm src/jurusan.c
echo "Selesai: jurusan.wasm"
