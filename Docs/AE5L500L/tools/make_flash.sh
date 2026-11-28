#!/usr/bin/env bash
# Full Linux Flash build: target selection -> compile -> link -> S-record ->
# SharpTune-compatible patch apply/remove validation -> definition update ->
# handoff manifest for the ECUFlash/checksum machine.
set -euo pipefail
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO=$(cd "$HERE/../../.." && pwd)
cd "$REPO"

TARGET=${1:-AE5L500L}
CONFIG=${2:-Flash}
WORK="$REPO/build_linux/${TARGET}_${CONFIG}"
OEM="${OEM_ROM:-$REPO/../SD-Flash/roms/AE5L500L.bin}"

bash "$HERE/build_linux.sh" "$TARGET" "$CONFIG" "$WORK"
python3 "$HERE/sharp_patch.py" hewbuild "$WORK/MerpMod.mot" "$OEM" "$WORK/patchout"
python3 "$HERE/generate_defs.py" "$WORK/MerpMod.mot" "$WORK/patchout"
python3 "$HERE/make_handoff.py" "$WORK/patchout" --rom "$OEM"

echo ""
echo "Handoff ready: $WORK/patchout/HANDOFF.md"
echo "Flash image:  $WORK/patchout/patched.bin"
