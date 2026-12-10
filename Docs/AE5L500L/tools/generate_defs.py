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


THREEDTABLE_SIZE = 28  # s16 colCount, s16 rowCount, 3x u32 pointers, u32 type, f32 mult, f32 offset


def descriptor_info(img, desc_addr: int):
    """Read a ThreeDTable descriptor from the linked image.

    Returns (col_header, row_header, cells) addresses, or None when the
    descriptor does not look valid. Both editors address 3D tables by their
    data cells plus explicit X/Y axis arrays - the C descriptor itself is
    only used by the ECU code.
    """
    import struct
    raw = bytes(img.get(desc_addr + i, 0) for i in range(THREEDTABLE_SIZE))
    col_count, row_count = struct.unpack_from(">hh", raw, 0)
    col_hdr, row_hdr, cells, _table_type = struct.unpack_from(">IIII", raw, 4)
    if col_count <= 0 or row_count <= 0:
        return None
    return col_hdr, row_hdr, cells


def rewrite_axes(text: str, axes: dict[str, tuple[int, int]], attr: str) -> tuple[str, int]:
    """Rewrite the nested X/Y axis addresses inside each named 3D table block.

    The DefinitionData records carry no X/Y entries, so a flat name-based
    rewrite cannot disambiguate them; locate each parent block (depth-aware,
    self-closing tags ignored) and replace its first X and Y axis address.
    """
    changed = 0
    tag_pat = re.compile(r"<table\b[^>]*?/>|<table\b[^>]*?>|</table>")
    for name, (x_addr, y_addr) in axes.items():
        open_pat = re.compile(r'<table\b[^>]*\bname="' + re.escape(name) + r'"[^>]*?>')
        m = open_pat.search(text)
        if not m:
            continue
        depth = 1
        pos = m.end()
        end = None
        while depth > 0:
            t = tag_pat.search(text, pos)
            if t is None:
                raise ValueError(f"unbalanced table block for {name!r}")
            s = t.group(0)
            if s.startswith("</"):
                depth -= 1
                if depth == 0:
                    end = t.end()
                    break
            elif not s.endswith("/>"):
                depth += 1
            pos = t.end()
        if end is None:
            continue
        block = text[m.start():end]
        new_block = block
        for axis_name, axis_addr in (("X", x_addr), ("Y", y_addr)):
            apat = re.compile(r'(<table\b[^>]*\bname="' + axis_name +
                              r'"[^>]*\b' + attr + r'=")[0-9A-Fa-fx]+(")')
            new_block, n = apat.subn(
                lambda mm: mm.group(1) + f"{axis_addr:X}" + mm.group(2),
                new_block, count=1)
            changed += n
        if new_block != block:
            text = text[:m.start()] + new_block + text[end:]
    return text, changed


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
    addresses: dict[str, int] = {}
    axes: dict[str, tuple[int, int]] = {}
    for r in recs:
        kind, name, addr = r["kind"], r["name"], r["address"]
        if kind not in ("table1d", "table2d", "table3d", "ram", "rambit", "ramallbits"):
            continue
        if kind == "table3d":
            info = descriptor_info(img, addr)
            if info is not None:
                col_hdr, row_hdr, cells = info
                # Editors address 3D tables by data cells + axis arrays,
                # not by the C descriptor struct.
                addresses[name] = cells
                axes[name] = (col_hdr, row_hdr)
                continue
        addresses[name] = addr

    srcdir = ROOT / "Definitions"
    oldid = "9D9B2CA631"
    oldmodid = "AE5L500L.MeRpMoD.Flash.Testing..23.11.26.21.02"
    files = [p for p in srcdir.rglob("*.xml") if "AE5L500L" in p.name]
    # The shared ECUFlash base carries the MerpMod table/scaling definitions
    # (e.g. ForceOpenLoop for the open-loop-force flag); ship it with the
    # bundle so the ECUFlash machine can install/overwrite it in one step.
    base = srcdir / "ECUFlash" / "rommetadata" / "subaru" / "Bases" / "32BITBASE.xml"
    if base.exists():
        files.append(base)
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
            text, changed_axes = rewrite_axes(text, axes, attr)
            changed += changed_axes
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
        "   Bases/32BITBASE.xml carries the MerpMod table/scaling definitions\n"
        "   (including ForceOpenLoop for the Force Open Loop flag) - let it\n"
        "   overwrite the installed copy.\n"
        "2. Install mod XML in subaru standard\\0MerpMod\\Testing; remove stale dated XML.\n"
        "3. Point RomRaider at the matching ecu/standard/MerpMod/Testing and\n"
        "   logger/MerpMod/Testing XML files.\n"
        "4. Open patched.bin, accept checksum correction, inspect tables, then flash.\n"
        "5. Do not leave Flash and Switch definitions installed simultaneously.\n")
    print(f"Wrote {report}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
