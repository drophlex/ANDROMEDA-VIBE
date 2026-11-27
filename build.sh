#!/bin/sh
# ANDROMEDA · VIBE FM: builds the Vibe – build/andromeda.wasm + .zip (for VIBE FM VST, the Playground and the VIBE).
# The same flags as the VIBE FM SDK's tools/build.sh; the engine is C++ (engine/, shared with the web, the plug-in and the
# FM-1), compiled with zig c++ freestanding (no libc, no heap, no exceptions).
#   SDK=/path/to/vibe-fm-sdk sh build.sh        (Zig 0.13.0; SDK: git clone https://github.com/Vibe-FM-SDK/vibe-fm-sdk.git)
set -e
cd "$(dirname "$0")"
SDK="${SDK:?set SDK to a clone of the VIBE FM SDK}"; ZIG="${ZIG:-zig}"; ID=andromeda; DIR="$ID"
T="build/obj"; rm -rf "$T"; mkdir -p "$T"
F="-target wasm32-freestanding -O2 -ffast-math -fno-builtin-memset -matomics -mbulk-memory -I$SDK/sdk/include -I$SDK/sdk/src -Wall -Wno-unused-function"
for f in "$DIR"/*.c "$SDK/sdk/src/vibe_sdk.c" "$SDK/sdk/src/vibe_font.c"; do "$ZIG" cc $F -c -o "$T/$(basename "$f" .c).o" "$f"; done
"$ZIG" c++ $F -std=c++20 -fno-exceptions -fno-rtti -fno-threadsafe-statics -nostdinc++ -Wno-unused-variable -Wno-unused-but-set-variable -Wno-misleading-indentation -c -o "$T/andro_engine.o" "$DIR/andro_engine.cpp"
"$ZIG" wasm-ld --no-entry --export-dynamic --export=__heap_base --export=__data_end \
  --shared-memory --max-memory=67108864 -z stack-size=262144 -o "build/$ID.wasm" "$T"/*.o
echo "built build/$ID.wasm ($(( $(wc -c < "build/$ID.wasm") / 1024 )) KB)"
cp "$DIR/firmware.json" "build/$ID.json"; rm -f "build/$ID.png"; [ -f "$DIR/icon.png" ] && cp "$DIR/icon.png" "build/$ID.png"
rm -f "build/$ID.zip"
python3 -c "
import zipfile, sys
z = zipfile.ZipFile(sys.argv[1], 'w', zipfile.ZIP_DEFLATED)
for f in sys.argv[2:]: z.write(f, f.split('/')[-1])
" "build/$ID.zip" "build/$ID.wasm" "build/$ID.json" $( [ -f "build/$ID.png" ] && echo "build/$ID.png" )
echo "packed build/$ID.zip"
