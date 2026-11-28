#!/usr/bin/env python3
"""Independent Capstone SH-4 spot-check of AE5L500L hook load sites.

Ghidra and Capstone are separate decoders; agreement here is a useful sanity
check. CS_MODE_SHFPU is required or FPU instructions desynchronise the stream.
"""
from __future__ import annotations

import argparse
from pathlib import Path

from capstone import CS_ARCH_SH, CS_MODE_BIG_ENDIAN, CS_MODE_SH4, CS_MODE_SHFPU, Cs

ROOT = Path(__file__).resolve().parents[3]
DEFAULT_ROM = ROOT.parent / "SD-Flash" / "roms" / "AE5L500L.bin"

# (label, start, end, token that must appear in a mov.l literal-pool load)
CHECKs = [
    ("sMafCalc loads hMafCalc slot", 0x4A2C, 0x4AB0, "4a88"),
    ("CEL driver loads hCelSignal slot", 0x7FE38, 0x7FEB0, "7ff04"),
    ("sRevLimStart loads flag pool", 0x3B644, 0x3B800, "3b788"),
    ("sPolf loads GBR base pool", 0x36048, 0x36200, "36264"),
]


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", default=str(DEFAULT_ROM))
    ap.add_argument("--out", default=str(ROOT / "Docs" / "AE5L500L" / "validation" / "capstone_spot_check.txt"))
    args = ap.parse_args()
    rom = Path(args.rom).read_bytes()
    md = Cs(CS_ARCH_SH, CS_MODE_SH4 | CS_MODE_SHFPU | CS_MODE_BIG_ENDIAN)
    md.detail = False
    lines: list[str] = ["=== Capstone 5.x SH-4/BE/SHFPU spot check (independent of Ghidra) ===",
                        f"ROM: {args.rom}", ""]
    failures = 0
    for label, start, end, token in CHECKs:
        code = rom[start:end]
        hits = []
        for ins in md.disasm(code, start):
            if token in ins.op_str.lower():
                hits.append(f"0x{ins.address:06X}: {ins.mnemonic} {ins.op_str}")
        ok = bool(hits)
        lines.append(f"[{ 'OK' if ok else 'FAIL' }] {label}: expect literal {token}")
        for h in hits[:6]:
            lines.append("    " + h)
        if not ok:
            failures += 1
    lines.append("")
    lines.append(f"RESULT: {'PASS' if failures == 0 else 'FAIL'} ({failures} issue(s))")
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(lines) + "\n")
    print(f"Wrote {out} ({'PASS' if failures == 0 else 'FAIL'})")


if __name__ == "__main__":
    main()
