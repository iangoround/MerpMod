#!/usr/bin/env python3
"""Regenerate AE5L500L ECUFlash / RomRaider definitions for a Linux-built patch.

SharpTune's GUI definition writer cannot run on this host. This tool performs
the deterministic part: clone the current Flash mod definitions, update the
romid block for the newly built MODID/ECUID, and rewrite table addresses from
the DefinitionData blob at 0xF00000 in the freshly built .mot.

Usage:
  python3 generate_defs.py <built MerpMod.mot> <patchout_dir>

Outputs under <patchout_dir>/definitions/... copying the layout of
MerpMod/Definitions. Scalings and base definitions are inherited unchanged.
Review on the ECUFlash machine before flashing.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT.parent / "tooling" / "handoff" / "tools"))

import generate_wideband_defs as defparser  # noqa: E402
import sharp_patch  # noqa: E402


def update_romid(text: str, modid: str, ecuid: str, old: str) -> str:
    internal_hex = modid.encode("ascii").hex().upper()
    # ECUFlash and RomRaider both use these element names.
    text = re.sub(r"(<xmlid>)[^<]*(</xmlid>)", lambda m: m.group(1) + modid + m.group(2), text, count=1)
    text = re.sub(r"(<internalidstring>)[^<]*(</internalidstring>)",
                  lambda m: m.group(1) + modid + m.group(2), text, count=1)
    text = re.sub(r"(<internalidhex>)[^<]*(</internalidhex>)",
                  lambda m: m.group(1) + internal_hex + m.group(2), text, count=1)
    text = re.sub(r"(<ecuid>)[^<]*(</ecuid>)", lambda m: m.group(1) + ecuid + m.group(2), text, count=1)
    # Logger definitions identify channels by ECUID rather than by MODID.
    text = text.replace(f'<ecu id="{old}">', f'<ecu id="{ecuid}">')
    return text


def rewrite_addresses(text: str, addresses: dict[str, int], attr: str) -> tuple[str, int]:
    changed = 0

    def repl(m: re.Match[str]) -> str:
        nonlocal changed
        name, old = m.group(1), m.group(2)
        if name in addresses:
            new = f"{addresses[name]:X}"
            if new != old.upper():
                changed += 1
            return m.group(0).replace(f'{attr}="{old}"', f'{attr}="{new}"')
        return m.group(0)

    pattern = re.compile(r'<table\b[^>]*\bname="([^"]+)"[^>]*\b' + attr + r'="([0-9A-Fa-fx]+)"')
    return pattern.sub(repl, text), changed


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("mot")
    ap.add_argument("patchout")
    args = ap.parse_args()
    mot = Path(args.mot).resolve()
    outroot = Path(args.patchout).resolve() / "definitions"

    mod = sharp_patch.parse_mod(mot)
    img = defparser.mot_image(str(mot))
    meta = bytes(img.get(0xF00000 + i, 0) for i in range(0x3000))
    recs = defparser.parse_meta(meta)
    addresses = {r["name"]: r["address"] for r in recs
                 if r["kind"] in ("table1d", "table2d", "table3d", "ram", "rambit", "ramallbits")}

    srcdir = ROOT / "Definitions"
    oldid = "9D9B2CA631"
    oldmodid = "AE5L500L.MeRpMoD.Flash.Testing..23.11.26.21.02"
    files = [p for p in srcdir.rglob("*.xml") if "AE5L500L" in p.name]
    total_changed = 0
    for src in files:
        rel = src.relative_to(srcdir)
        is_mod = "MeRpMoD" in src.name
        dst = outroot / rel
        if is_mod:
            dst = dst.with_name(dst.name.replace(oldmodid, mod.modident))
        dst.parent.mkdir(parents=True, exist_ok=True)
        text = src.read_text(errors="replace")
        if is_mod:
            text = update_romid(text, mod.modident, mod.final_ecuid, oldid)
            attr = "address" if "ECUFlash" in str(rel) else "storageaddress"
            text, changed = rewrite_addresses(text, addresses, attr)
            total_changed += changed
        else:
            changed = 0  # stock base definitions stay untouched
        dst.write_text(text)
        print(f"{rel.name} -> {dst.name}: {changed} table addresses updated")

    report = outroot / "DEFINITION_HANDOFF.txt"
    report.write_text(
        "Generated definition bundle for the Linux-built AE5L500L Flash patch.\n"
        f"MODID: {mod.modident}\n"
        f"ECUID: {mod.final_ecuid}\n"
        f"MODID address: {mod.modident_addr:#x}\n"
        f"DefinitionData records: {len(recs)}\n"
        f"Table address replacements: {total_changed}\n\n"
        "INSTALL ON THE ECUFLASH MACHINE:\n"
        "1. Copy ECUFlash/rommetadata/subaru/* into ECUFlash's subaru/ tree.\n"
        "   Point metadata at '...\\subaru standard' (not subaru metric).\n"
        "2. Install mod XML in subaru standard\\0MerpMod\\Testing; remove stale dated XML.\n"
        "3. Point RomRaider at the matching ecu/standard/MerpMod/Testing and\n"
        "   logger/MerpMod/Testing XML files.\n"
        "4. Open patched.bin, accept checksum correction, inspect tables, then flash.\n"
        "5. Do not leave Flash and Switch definitions installed simultaneously.\n")
    print(f"Wrote {report}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
