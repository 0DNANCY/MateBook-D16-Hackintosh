#!/bin/bash
set -eu
cd "$(dirname "$0")"
sdk="$PWD/MacKernelSDK-a2ba595133100d5d3bba02c54819b46b792ed6aa"
clang -arch x86_64 -mmacosx-version-min=10.11 -mkernel -nostdinc -isystem "$sdk/Headers" -isystem "$(clang -print-resource-dir)/include" -DKERNEL -Os -c module.c -o objects/module.o
ld -kext -arch x86_64 -platform_version macos 10.11 26.0 -o VoodooI2CHID objects/*.o "$sdk/Library/x86_64/libkmod.a"
