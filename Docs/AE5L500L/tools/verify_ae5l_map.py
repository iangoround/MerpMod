#!/usr/bin/env python3
"""Sanity checks for the AE5L500L MerpMod target against the stock ROM.

Read-only. Usage:
    python3 verify_ae5l_map.py [--rom PATH] [--repo PATH] [--patched PATH ...] [--out PATH]

Defaults resolve the stock ROM to ../SD-Flash/roms/AE5L500L.bin relative to the
MerpMod repository. Every hook baseline below is an OEM literal-pool *slot*, not
a code entry point; this is the convention used by MerpMod's Metadata.c patches.
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]  # .../GitHub/MerpMod

# (slot, expected symbol, expected OEM value, source of the expectation)
HOOKS = [
    (0x00004A88, "hMafCalc", 0x000BE830, "sPull2DFloat"),
    (0x0000FCE8, "hMemoryReset", 0x00010290, "sMemoryReset"),
    (0x00011CE8, "hMemoryResetLimit", 0xFFFFBF9F, "pMemoryResetLimit"),
    (0x00013AEC, "hTableTargetBoost", 0x000AA9B0, "tTargetBoost"),
    (0x00013AF0, "hPullTargetBoost", 0x000BE8E4, "sPull3DFloat"),
    (0x00013D58, "sWgdc0", 0x00000000, "data slot, not a hook (informational)"),
    (0x00013FD0, "hTableWgdcInitial", 0x000AA994, "tWgdcInitial"),
    (0x00013FD4, "hPullWgdc", 0x000BE8E4, "sPull3DFloat"),
    (0x00013FF0, "hTableWgdcMax", 0x000AA978, "tWgdcMax"),
    (0x0003038C, "hInjectorScaling", 0x000CBE08, "dInjectorScaling"),
    (0x00036048, "sPolf", 0x00000000, "code entry, not a hook (informational)"),
    (0x00036298, "hTablePolfKcaAlt", 0x000AD634, "tPolfKcaAlt"),
    (0x000362B0, "hTablePolfKcaBLo", 0x000AD688, "tPolfKcaBLo"),
    (0x000362B4, "hTablePolfKcaBHi", 0x000AD6A4, "tPolfKcaBHi"),
    (0x0003B644, "sRevLimStart", 0x00000000, "code entry, not a hook (informational)"),
    (0x00040334, "hTableBaseTiming", 0x000AE2DC, "tBaseTiming"),
    (0x00040338, "hPull3DTiming", 0x000BE8E4, "sPull3DFloat"),
    (0x0004A574, "hWgdc", 0x0001383C, "sWgdc"),
    (0x0004ACB8, "hRevLimDelete", 0x0003B644, "sRevLimStart"),
    (0x0004ACDC, "hPolf", 0x00036048, "sPolf"),
    (0x0004AD9C, "hBaseTiming", 0x00040026, "sBaseTiming"),
    (0x0007FD9A, "sCelTrigger", 0x00000000, "code entry, not a hook (informational)"),
    (0x0007FF04, "hCelSignal", 0xFFFFA384, "pCelSignalOem"),
]

# RAM targets that are known to be unsafe as a CEL repoint on this ROM.
BAD_CEL_TARGETS = {0xFFFFB788: "pRamVariables+104 (crank/fuel flag alias, no-start)",
                   0xFFFFB74C: "documented in DIAG_NO_REVLIM.md (unvalidated)",
                   0xFFFFB7A8: "Switch-WBo2 CEL target (unvalidated)"}

EXPECTED_HEADER = {
    "dCalId": 0x00002004,
    "dEcuId": 0x000D97EC,
    "dRomHoleStart": 0x000DAE88,
    "pRamHoleStart": 0xFFFFB720,
    "pRamHoleEnd": 0xFFFFBF70,
    "pEngineSpeed": 0xFFFF6620,   # FIXED: sibling header's 0xFFFF6648 is an RPM delta
    "sPull2DFloat": 0x000BE830,
    "sPull3DFloat": 0x000BE8E4,
    "sMafCalc": 0x00004A2C,
    "sWgdc": 0x0001383C,
    "sBaseTiming": 0x00040026,
    "sMemoryReset": 0x00010290,
    "sPolf": 0x00036048,
}


def u32(buf: bytes, off: int) -> int:
    return struct.unpack_from(">I", buf, off)[0]


def parse_header(path: Path) -> dict[str, int]:
    out: dict[str, int] = {}
    text = path.read_text(errors="replace")
    for name, value in re.findall(r"#define\s+(\w+)\s+([^\n]*)", text):
        # Handles (0x...), ((unsigned char*)0x...), plain hex and decimal forms.
        hexes = re.findall(r"0x[0-9A-Fa-f]+", value)
        if hexes:
            out.setdefault(name, int(hexes[-1], 16))
            continue
        m = re.match(r"\(?\s*(\d+)\s*\)?\s*$", value.strip())
        if m:
            out.setdefault(name, int(m.group(1), 10))
    return out


def read_lines(path: Path) -> list[str]:
    lines = []
    for line in path.read_text(errors="replace").splitlines():
        s = line.strip()
        if s and not s.startswith(";"):
            lines.append(s)
    return lines


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=str(ROOT), help="MerpMod repository root")
    ap.add_argument("--rom", help="stock AE5L500L.bin (default: sibling SD-Flash/roms)")
    ap.add_argument("--patched", nargs="*", default=[], help="patched ROMs to audit")
    ap.add_argument("--out", help="write report here instead of stdout")
    args = ap.parse_args()

    repo = Path(args.repo).resolve()
    rom_path = Path(args.rom).resolve() if args.rom else repo.parent / "SD-Flash" / "roms" / "AE5L500L.bin"
    rom = rom_path.read_bytes()
    header = parse_header(repo / "Targets" / "AE5L500L.h")
    generated = parse_header(repo / "TargetHeader.h")
    report: list[str] = []
    failures = 0

    def emit(s: str = "") -> None:
        report.append(s)

    emit("=== AE5L500L MerpMod target sanity check ===")
    emit(f"ROM: {rom_path} ({len(rom)} bytes)")
    emit(f"SHA256: {__import__('hashlib').sha256(rom).hexdigest()}")
    emit()

    emit("--- ROM identity ---")
    calid = rom[0x2004:0x200C].decode("ascii", "replace")
    ecuid = rom[0xD97EC:0xD97F1].hex().upper()
    emit(f"CALID @0x2004 : {calid}  [{'OK' if calid == 'AE5L500L' else 'FAIL'}]")
    emit(f"ECUID @0xD97EC: {ecuid}  [{'OK' if ecuid == '8A12584007' else 'FAIL'}]")
    if calid != "AE5L500L" or ecuid != "8A12584007":
        failures += 1
    emit()

    emit("--- hook slot baselines (OEM literal pools) ---")
    for off, name, expect, src in HOOKS:
        got = u32(rom, off)
        if expect == 0:
            emit(f"{name:24s} @0x{off:06X} = 0x{got:08X}  (info; {src})")
            continue
        ok = got == expect
        emit(f"{name:24s} @0x{off:06X} expect 0x{expect:08X} ({src:18s}) found 0x{got:08X}  [{'OK' if ok else 'FAIL'}]")
        if not ok:
            failures += 1
    emit()

    emit("--- ROM / RAM hole ---")
    hole = header.get("dRomHoleStart")
    if hole is not None:
        ff_run = 0
        while hole + ff_run < len(rom) and rom[hole + ff_run] == 0xFF:
            ff_run += 1
        emit(f"ROM hole @0x{hole:06X}: {ff_run} (0x{ff_run:X}) consecutive 0xFF bytes")
        if ff_run < 0x10000:
            failures += 1
    emit(f"RAM hole: 0x{header.get('pRamHoleStart', 0):08X}..0x{header.get('pRamHoleEnd', 0):08X} (Ghidra gap 0xFFFFB719..0xFFFFBF90)")
    emit()

    emit("--- target header cross-checks ---")
    for name, expect in EXPECTED_HEADER.items():
        got = header.get(name)
        gen = generated.get(name)
        ok = got == expect and gen == expect
        emit(f"{name:22s} expect 0x{expect:08X} target=0x{(got or 0):08X} generated=0x{(gen or 0):08X} [{'OK' if ok else 'FAIL'}]")
        if not ok:
            failures += 1
    # CEL hook safety: the generated patch must not repoint the CEL byte.
    cel_newval = header.get("pCelSignalOem")
    emit(f"CEL OEM byte: 0x{(cel_newval or 0):08X}; CelSignal struct offset = +0x68 -> 0xFFFFB788 (UNSAFE on this ROM)")
    emit()

    emit("--- literal pools referencing engine speed ---")
    for needle, label in ((b"\xff\xff\x66\x20", "pEngineSpeed 0xFFFF6620"),
                          (b"\xff\xff\x66\x48", "RPM delta 0xFFFF6648")):
        hits = [m for m in range(len(rom) - 3) if rom[m:m + 4] == needle]
        emit(f"{label}: {len(hits)} literal occurrences (first: {', '.join('0x%X' % h for h in hits[:8])})")
    emit()

    if args.patched:
        emit("--- patched ROM CEL pointer audit ---")
        for p in args.patched:
            b = Path(p).read_bytes()
            v = u32(b, 0x7FF04)
            note = BAD_CEL_TARGETS.get(v, "")
            if v == 0xFFFFA384:
                status = "stock/safe"
            elif note:
                status = "UNSAFE"
            else:
                status = "REVIEW (non-stock target, unvalidated on vehicle)"
                note = "not one of the known-bad values, but no vehicle test is documented"
            emit(f"{Path(p).name}: hCelSignal=0x{v:08X} [{status}] {note}")
            if status != "stock/safe":
                failures += 1
        emit()

    emit(f"RESULT: {'PASS' if failures == 0 else 'FAIL'} ({failures} issue(s))")
    text = "\n".join(report) + "\n"
    if args.out:
        out = Path(args.out)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(text)
        print(f"Wrote {out} ({'PASS' if failures == 0 else 'FAIL'}, {failures} issue(s))")
    else:
        sys.stdout.write(text)
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
