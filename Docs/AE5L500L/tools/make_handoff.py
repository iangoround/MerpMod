#!/usr/bin/env python3
"""Write a handoff manifest for the ECUFlash/checksum machine."""
from __future__ import annotations

import argparse
import hashlib
import struct
from pathlib import Path


def u32(b: bytes, a: int) -> int:
    return struct.unpack_from(">I", b, a)[0]


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("patchout")
    ap.add_argument("--rom", default=str(Path(__file__).resolve().parents[3].parent / "SD-Flash" / "roms" / "AE5L500L.bin"))
    args = ap.parse_args()
    out = Path(args.patchout).resolve()
    oem = Path(args.rom).read_bytes()
    patched = (out / "patched.bin").read_bytes()
    info = (out / "modinfo.txt").read_text()
    lines = [
        "# AE5L500L Linux-built MerpMod Flash — handoff",
        "",
        "Generated on Linux with sh-elf-gcc + the SharpTune-compatible Python patch port.",
        "**Not vehicle-tested. Bench/test ECU only.**",
        "",
        "## Build identity",
        "",
        "```",
        info.strip(),
        "```",
        "",
        "## Files (SHA-256)",
        "",
        "| File | Bytes | SHA-256 |",
        "|---|---:|---|",
    ]
    for p in sorted(out.rglob("*")):
        if p.is_file():
            lines.append(f"| {p.relative_to(out)} | {p.stat().st_size} | `{hashlib.sha256(p.read_bytes()).hexdigest()}` |")
    lines += [
        "",
        "## Hook verification (OEM -> patched)",
        "",
        "| Hook | Slot | OEM | Patched |",
        "|---|---|---|---|",
    ]
    for name, a in [("hMafCalc", 0x4A88), ("hCelSignal", 0x7FF04),
                    ("hMemoryReset", 0xFCE8), ("hRevLimDelete", 0x4ACB8),
                    ("hWgdc", 0x4A574), ("hPolfVector", 0x4ACDC),
                    ("hDelaySelSidrive", 0x367F4), ("hDelaySelMain", 0x367F8),
                    ("hDelaySelAlt", 0x367FC), ("hDelaySelAlt2", 0x369EC)]:
        lines.append(f"| {name} | {a:#08x} | {u32(oem, a):#010x} | {u32(patched, a):#010x} |")
    lines += [
        "",
        f"CALID @0x2004: {patched[0x2004:0x200C].decode('ascii', 'replace')}",
        f"ECUID @0xD97EC: {patched[0xD97EC:0xD97F1].hex().upper()}",
        "MODID @0xDAE88: " + patched[0xDAE88:0xDAE88 + 64].split(bytes([0]), 1)[0].decode("ascii", "replace"),
        f"Changed bytes vs OEM: {sum(a != b for a, b in zip(oem, patched))}",
        "",
        "## On the ECUFlash machine",
        "",
        "1. Install `definitions/` as described in `definitions/DEFINITION_HANDOFF.txt`.",
        "2. Open `patched.bin` in ECUFlash. **Accept the checksum correction prompt** —",
        "   SharpTune and this port deliberately do not recompute the Subaru checksum;",
        "   the stored word at 0xFFB88 is still the OEM value.",
        "3. Inspect the 3D tables before saving; all values are placeholders, not a base map.",
        "4. All hacks except SD/rev-limit/memory-reset are off; CEL hook is a validated no-op.",
        "5. Flash a bench/test ECU first. Verify RPM and injector PW during crank.",
        "",
        "## Safety reminder",
        "",
        "Do not repoint hCelSignal (0x7FF04) to pRamVariables+0x68 (0xFFFFB788):",
        "that was the confirmed crank/no-start cause on this ECU.",
    ]
    (out / "HANDOFF.md").write_text("\n".join(lines) + "\n")
    print(f"Wrote {out / 'HANDOFF.md'}")


if __name__ == "__main__":
    main()
