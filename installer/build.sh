#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
python3 generate_recipe.py
gcc -DGUI -O2 -mabi=ms -fshort-wchar -fpie -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-ident -fno-builtin -mno-red-zone -maccumulate-outgoing-args -c native.c -o "$d/native.o"
# Only PC-relative relocations permitted (the PE is relocatable).
if readelf -rW "$d/native.o" | grep 'R_X86_64_' | grep -v 'R_X86_64_PC32'; then exit 1; fi
ld -T linker.ld -o "$d/native.elf" "$d/native.o"
python3 build_pe.py "$d/native.elf" "${1:-../SH4_Deutsch_Installer_0.265.0.exe}"
