#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
sdk="$PWD/MacKernelSDK-a2ba595133100d5d3bba02c54819b46b792ed6aa"
src="Satellites/VoodooI2CHID/VoodooI2CHID"
mkdir -p objects
flags=(-arch x86_64 -mmacosx-version-min=10.11 -mkernel -fapple-kext -fno-exceptions -fno-rtti -fno-common -fno-builtin -nostdinc -isystem "$sdk/Headers" -isystem "$(clang -print-resource-dir)/include" -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE -DAPPLE -D__APPLE_API_PRIVATE -Os -std=c++14)
for file in "$src"/*.cpp "$src"/*/*.cpp; do
 clang++ "${flags[@]}" -c "$file" -o "objects/$(basename "$file" .cpp).o"
done
