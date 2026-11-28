#!/usr/bin/env python3
"""Inventory and sanity-check the definition bundle copied from SD-Flash.

Usage: python3 check_definitions.py [--out validation/definitions_manifest.txt]
"""
from __future__ import annotations

import argparse
import hashlib
import xml.etree.ElementTree as ET
from pathlib import Path

BASE = Path(__file__).resolve().parents[1]
ROOT = BASE.parents[1]  # MerpMod
DEF_DIR = ROOT / "Definitions"
SOURCE = ROOT.parent / "SD-Flash" / "definitions"


def sha(p: Path) -> str:
    return hashlib.sha256(p.read_bytes()).hexdigest()


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(BASE / "validation" / "definitions_manifest.txt"))
    args = ap.parse_args()
    lines: list[str] = []
    w = lines.append
    w("=== Definitions bundle: MerpMod/Definitions (copied from SD-Flash/definitions) ===")
    w(f"Bundle root: {DEF_DIR}")
    w(f"Source root: {SOURCE} ({'present' if SOURCE.exists() else 'absent'})")
    w("")
    w("| Path (relative) | Bytes | SHA-256 | XML | Identical to SD-Flash |")
    w("|---|---:|---|---|---|")
    issues = 0
    files = sorted(p for p in DEF_DIR.rglob("*") if p.is_file())
    for p in files:
        rel = p.relative_to(DEF_DIR)
        xml = "-"
        if p.suffix.lower() in (".xml", ".dtd"):
            try:
                ET.parse(p)
                xml = "parsed"
            except Exception as exc:  # DTD files are not XML documents
                xml = f"not-xml ({type(exc).__name__})"
        src = SOURCE / rel
        same = "-"
        if src.exists():
            same = "yes" if sha(src) == sha(p) else "NO"
            if same == "NO":
                issues += 1
        w(f"| {rel} | {p.stat().st_size} | `{sha(p)[:16]}…` | {xml} | {same} |")
    w("")
    w("### AE5L500L identity attributes")
    w("")
    for p in files:
        if "AE5L500L" not in p.name or p.suffix.lower() != ".xml":
            continue
        try:
            root = ET.parse(p).getroot()
        except Exception:
            continue
        keys = ("xmlid", "internalidaddress", "internalidstring", "internalidhex", "ecuid", "make", "model", "year")
        for el in [root] + list(root.iter()):
            attrs = dict(el.attrib)
            for child in el:
                if child.tag in keys and child.text and child.text.strip():
                    attrs[child.tag] = child.text.strip()
            attrs = {k: v for k, v in attrs.items() if k in keys}
            if attrs:
                w(f"- `{p.relative_to(DEF_DIR)}` <{el.tag}>: {attrs}")
                break
    w("")
    w("### Notes / hazards")
    w("")
    w("- ECUFlash must point at `ECUFlash/rommetadata/subaru` (not the parent, not `subaru metric`):")
    w("  otherwise the wrong `Bases/32BITBASE.xml` wins and MerpMod tables disappear.")
    w("- Mod definitions belong in `0MerpMod/Testing` (leading zero); stale dated XML in that")
    w("  directory shadows newer definitions.")
    w("- Flash and Switch mods share CALID `AE5L500L` and `internalidaddress=DAE88`, so RomRaider")
    w("  can select the wrong definition. Keep only the definition for the ROM being opened.")
    w("- Some RomRaider tables declare `endian=\"little\"` although the ROM data is big-endian.")
    w("- `file_hashes.txt` in SD-Flash is a stale 2026-11-20 manifest; do not use it as ground truth.")
    if issues:
        w("")
        w(f"RESULT: FAIL ({issues} file(s) differ from SD-Flash source)")
    else:
        w("")
        w("RESULT: PASS (all files match the SD-Flash source)")
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(lines) + "\n")
    print(f"Wrote {out} ({'PASS' if not issues else 'FAIL'}, {len(files)} files)")


if __name__ == "__main__":
    main()
