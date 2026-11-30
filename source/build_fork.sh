#!/bin/bash
# Rebuild lpz_framegen.elf for this fork (Linux).
# - boot3 (source/boot3): rebuilt from source (HDR third-buffer routine from PR #12)
# - injector (source/mihawk): rebuilt from source
# - launcher (source/auto): rebuilt from source, embeds both
#
# Usage: PS5_PAYLOAD_SDK=/path/to/ps5-payload-sdk ./source/build_fork.sh
# Output: install/payload/lpz_framegen.elf
set -e
S="${PS5_PAYLOAD_SDK:?set PS5_PAYLOAD_SDK to your ps5-payload-sdk folder}"
export PATH="$S/bin:$PATH"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="$ROOT/build"
mkdir -p "$OUT"
LIBS="-lSceLibcInternal -lSceNet -lSceNotification"

# 1. boot3 from source (its third-buffer routine changed for HDR, PR #12: cave.h comes from mkcave3.py)
cd "$ROOT/source/boot3"
prospero-clang -Wall -O2 -o "$OUT/boot3.elf" main.c $LIBS

# 2. injector with the fix
cd "$ROOT/source/mihawk"
prospero-clang -Wall -O2 -DMODE=2 -DAUTO -DNO_LSFG -o "$OUT/mihawk.elf" main.c weights.c $LIBS

# 3. launcher (single elf)
cd "$ROOT/source/auto"
prospero-clang -Wall -O2 -DBOOT3_ELF="$OUT/boot3.elf" -DMIHAWK_ELF="$OUT/mihawk.elf" -o "$ROOT/install/payload/lpz_framegen.elf" main.c $LIBS
echo "ok: $ROOT/install/payload/lpz_framegen.elf"
