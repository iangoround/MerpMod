#!/usr/bin/env bash
# Linux rebuild of the MerpMod Flash/Switch build for SH7058 targets.
# Reproduces HEW's target-selection + compile + link + S-record steps with
# sh-elf-gcc. Requires sh-elf-gcc (Debian/Ubuntu package gcc-sh-elf).
#
# Usage:  build_linux.sh [TARGETROM] [BUILDCONFIG] [OUTDIR]
#   TARGETROM   default AE5L500L
#   BUILDCONFIG default Flash (the config header basename, e.g. Flash/Switch/Gratis)
#   OUTDIR      default <repo>/build_linux/<TARGETROM>_<BUILDCONFIG>
set -euo pipefail

REPO=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
cd "$REPO"

TARGET=${1:-AE5L500L}
CONFIG=${2:-Flash}
OUT=${3:-"$REPO/build_linux/${TARGET}_${CONFIG}"}
mkdir -p "$OUT/obj" "$OUT/inc"
# Windows sources use case-insensitive includes (e.g. "enums.h" vs Enums.h).
for h in *.h; do
    [[ "$h" == "GitVersion.h" ]] && continue
    ln -sf "$REPO/$h" "$OUT/inc/$(printf '%s' "$h" | tr 'A-Z' 'a-z')"
done

# ---- target selection (HEW first build phase) -----------------------------
cp "Targets/${TARGET}.h"              TargetHeader.h
cp "Targets/${TARGET}Config.h"        TargetConfig.h
cp "Targets/${TARGET}.txt"            LinkerScript.txt
# Hex-only version keeps SharpTune's FFFFFFFFFF ECUID fallback valid hex:
# it derives the final ECUID from the version part of the MODID string.
# Quoted includes search the including file's directory first, so generate in
# place but restore the tracked historical header when the build finishes.
cp GitVersion.h "$OUT/GitVersion.h.orig"
trap 'cp "$OUT/GitVersion.h.orig" GitVersion.h' EXIT
{ printf '#define GITVERSION '; git rev-parse --short=8 HEAD; } > GitVersion.h

# ---- source list (same files as MerpMod.hwp) ------------------------------
mapfile -t SRCS < <(grep -oE '"[^"]+\.(c|s)"' MerpMod.hwp \
                    | sed -E 's/^"//; s/"$//; s/.*\\//' | sort -u)

CFLAGS=(-m2e -nostdinc -fno-builtin -fno-common
        -Wall -O2 -I"$OUT/inc" -I"$OUT" -I. -D__SH2E__)
# sh-elf-gcc defaults to big-endian; -ml selects little-endian.
# SH-2E in this codebase is built without FPU by the Renesas toolchain;
# -m2e gives matching soft-float semantics. Switch to -m4 for an SH-4/FPU
# experiment (not validated against the existing patch baselines).
LDFLAGS=(-m2e -nostartfiles -nodefaultlibs -e _ResetHandler
         -T "$REPO/Docs/AE5L500L/tools/linux_link.ld" -Wl,-Map="$OUT/MerpMod.map")

objs=()
for src in "${SRCS[@]}"; do
    obj="$OUT/obj/${src%.*}.o"
    if [[ "$src" == *.s ]]; then
        sh-elf-gcc "${CFLAGS[@]}" -c "$src" -o "$obj"
    else
        sh-elf-gcc "${CFLAGS[@]}" -c "$src" -o "$obj"
    fi
    objs+=("$obj")
done

sh-elf-gcc "${LDFLAGS[@]}" "${objs[@]}" -lgcc -o "$OUT/MerpMod.elf"
sh-elf-objcopy -O srec "$OUT/MerpMod.elf" "$OUT/MerpMod.mot"

echo "Built: $OUT/MerpMod.elf"
echo "S-records: $OUT/MerpMod.mot"
sh-elf-nm -n "$OUT/MerpMod.elf" | grep -E ' (ResetHandler|_ResetHandler|CelFlash|ComputeMassAirFlow|ModIdentifier|metadataheader)$' || true
