#!/usr/bin/env python3
"""Headless Python port of SharpTune's `rommod hewbuild` patch path.

Implements the behaviour of SharpTune/SharpTune/RomMod/{Mod,Patch,SRecordReader,
SRecordWriter}.cs used by MerpMod/TestRom/Update.bat:

  * S-record parsing (with checksum validation) and blob lookup
  * metadata cookie parsing at 0x80001000 (big-endian 32-bit words)
  * synthesized CALID / ECUID / 4-byte-replace / JSR-hook patches
  * baseline S-record generation at address + 0xFF000000
  * apply -> verify -> remove -> byte-for-byte round-trip check

The Subaru ROM checksum is NOT recomputed (SharpTune does not do it either);
that stays with ECUFlash/RomRaider on the target machine.

Usage:
  python3 sharp_patch.py inspect  <patch.mot>
  python3 sharp_patch.py hewbuild <patch.mot> <oem.bin> <outdir> [--calid AE5L500L]
"""
from __future__ import annotations

import argparse
import hashlib
import re
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

BASELINE_OFFSET = 0xFF000000
META_ADDRESS = 0x80001000
REQUIRED_VERSION = 0x12340000
PATCH_VERSION = 9
ENDCOOKIE = 0x00090009

CALID = 0x12340001
PATCH = 0x12340002
REPLACE4 = 0x12340003
NEWPATCH = 0x12340004
MODAUTHOR = 0x12340008
MODBUILD = 0x12340009
JSRHOOK = 0x1234000A
ECUID = 0x1234000B
NEWECUID = 0x1234000C
MODINFO = 0x1234000D
MODID = 0x1234000F
LAST2OF4 = 0x12340013
COPYPATCH = 0x12340012
COPYNEWPATCH = 0x12340014


@dataclass
class Patch:
    name: str
    start: int
    end: int
    baseline: bytes | None = None
    payload: bytes = b""
    is_new: bool = False
    is_meta_checked: bool = True
    jsr: bool = False

    @property
    def length(self) -> int:
        return self.end + 1 - self.start


def parse_srec(path: Path) -> dict[int, int]:
    mem: dict[int, int] = {}
    for lineno, line in enumerate(path.read_text(errors="replace").splitlines(), 1):
        line = line.strip()
        if not line.startswith("S"):
            continue
        typ = line[1]
        if typ not in "123":
            continue
        try:
            count = int(line[2:4], 16)
            alen = {"1": 2, "2": 3, "3": 4}[typ]
            addr = int(line[4:4 + 2 * alen], 16)
            data_hex = line[4 + 2 * alen:2 + 2 * count]
            data = bytes.fromhex(data_hex)
            checksum = int(line[2 + 2 * count:4 + 2 * count], 16)
        except Exception as exc:
            raise ValueError(f"{path}:{lineno}: bad S-record: {exc}")
        total = (count + sum((addr >> (8 * i)) & 0xFF for i in range(alen)) + sum(data)) & 0xFF
        if (total ^ 0xFF) != checksum:
            raise ValueError(f"{path}:{lineno}: checksum mismatch")
        if len(data) != count - (alen + 1):
            raise ValueError(f"{path}:{lineno}: payload length mismatch")
        for i, b in enumerate(data):
            mem[addr + i] = b
    return mem


class Reader:
    def __init__(self, data: bytes):
        self.data = data
        self.off = 0

    def byte(self) -> int:
        if self.off >= len(self.data):
            raise ValueError("metadata reader underflow")
        b = self.data[self.off]
        self.off += 1
        return b

    def u32(self) -> int:
        b = bytes(self.byte() for _ in range(4))
        return struct.unpack(">I", b)[0]

    def peek_u32(self) -> int | None:
        if self.off + 4 > len(self.data):
            return None
        return struct.unpack(">I", self.data[self.off:self.off + 4])[0]

    def take(self, n: int) -> bytes:
        out = bytes(self.data[self.off:self.off + n])
        self.off += n
        return out


def contiguous(mem: dict[int, int], start: int) -> bytes:
    out = bytearray()
    a = start
    while a in mem:
        out.append(mem[a])
        a += 1
    return bytes(out)


def meta_string(r: Reader) -> str:
    buf = bytearray()
    while r.off + 4 <= len(r.data):
        cookie = r.peek_u32()
        if cookie is not None and ((0x12340000 < cookie < 0x12340010) or cookie == ENDCOOKIE):
            break
        buf.extend(r.take(4))
    return bytes(buf).split(b"\0", 1)[0].decode("ascii", "replace").replace('"', "")


def calid_string(r: Reader) -> str:
    raw = r.take(16)
    return raw.split(b"\0", 1)[0].decode("ascii", "replace")


def hexbytes(s: str) -> bytes:
    s = s.strip()
    if len(s) % 2:
        s += "0"
    try:
        return bytes.fromhex(s)
    except ValueError:
        return b""


@dataclass
class Mod:
    patches: list[Patch] = field(default_factory=list)
    initial_calid: str = ""
    final_calid: str = ""
    modident: str = ""
    modident_addr: int = 0
    initial_ecuid: str = ""
    final_ecuid: str = ""
    ecuid_addr: int = 0
    ecuid_len: int = 0
    author: str = ""
    build: str = ""
    info: str = ""

    def add(self, p: Patch) -> None:
        if p is None:
            return
        if any(x.name == p.name for x in self.patches):
            return
        self.patches.append(p)


def read_patch_blob(mem: dict[int, int], addr: int, length: int) -> bytes | None:
    out = bytearray()
    for a in range(addr, addr + length):
        if a not in mem:
            return None
        out.append(mem[a])
    return bytes(out)


def parse_mod(mot: Path) -> Mod:
    mem = parse_srec(mot)
    meta = contiguous(mem, META_ADDRESS)
    if not meta:
        raise ValueError(f"no metadata blob at {META_ADDRESS:#x}")
    r = Reader(meta)
    ver = r.u32()
    if ver != REQUIRED_VERSION:
        raise ValueError(f"bad version cookie {ver:#x}")
    pv = r.u32()
    if pv not in (PATCH_VERSION, 10000 + PATCH_VERSION):
        raise ValueError(f"unsupported patch version {pv}")

    mod = Mod()

    # ---- header pass ------------------------------------------------------
    while r.off + 8 <= len(r.data):
        cookie = r.u32()
        if cookie == CALID:
            r.u32()  # calibration address (captured again in the second pass)
            r.u32()  # calibration length
            mod.initial_calid = calid_string(r)
            mod.final_calid = calid_string(r)
            # The synthesized CALID patch is built in a second pass below,
            # where the address/length are captured cleanly.
        elif cookie == MODID:
            mod.modident_addr = r.u32()
            mod.modident = meta_string(r)
        elif cookie == ECUID:
            mod.ecuid_addr = r.u32()
            mod.ecuid_len = r.u32()
            mod.initial_ecuid = meta_string(r)
            nxt = r.u32()  # NEWECUID cookie
            if nxt != NEWECUID:
                raise ValueError(f"expected NEWECUID cookie, got {nxt:#x}")
            mod.final_ecuid = meta_string(r)
        elif cookie in (MODAUTHOR, MODBUILD, MODINFO):
            val = meta_string(r)
            if cookie == MODAUTHOR:
                mod.author = val
            elif cookie == MODBUILD:
                mod.build = val
            else:
                mod.info = val
        elif cookie == ENDCOOKIE:
            break
        else:
            # SharpTune ignores cookies it does not recognise in this pass.
            continue

    # The CALID address/length/strings are re-read from the start with a
    # dedicated pass so the synthesized patch uses exact values.
    h = Reader(meta)
    h.u32(); h.u32()  # version cookie + version
    while h.off + 8 <= len(h.data):
        c = h.u32()
        if c == CALID:
            cal_addr = h.u32()
            cal_len = h.u32()
            initial = calid_string(h)
            final = calid_string(h)
            if "ffffffff" in final.lower():
                s = initial
                final = s[:len(s) - 3] + "MM" + s[len(s) - 1:]
            mod.initial_calid, mod.final_calid = initial, final
            mod.add(Patch("Calibration ID Patch", cal_addr, cal_addr + cal_len - 1,
                          initial.encode("ascii"), final.encode("ascii")))
            break
        elif c == ENDCOOKIE:
            break
        else:
            # skip this record conservatively
            while h.off + 4 <= len(h.data) and h.peek_u32() not in (
                CALID, MODID, ECUID, MODAUTHOR, MODBUILD, MODINFO, ENDCOOKIE,
                PATCH, NEWPATCH, COPYPATCH, COPYNEWPATCH, REPLACE4, LAST2OF4, JSRHOOK
            ):
                h.take(4)

    # Synthesized ECUID patch
    if mod.initial_ecuid and mod.final_ecuid:
        final = mod.final_ecuid
        if "ffffffff" in final.lower():
            version = re.split(r"\.v", mod.modident, maxsplit=1)
            if len(version) > 1:
                final = version[1].replace(".", "")
            final = (final + "F" * mod.ecuid_len)[:mod.ecuid_len]
        mod.final_ecuid = final
        mod.add(Patch("ECU ID Patch", mod.ecuid_addr,
                      mod.ecuid_addr + max(0, mod.ecuid_len // 2 - 1),
                      hexbytes(mod.initial_ecuid), hexbytes(final)))

    # ---- patch pass -------------------------------------------------------
    r = Reader(meta)
    while r.off + 8 <= len(r.data):
        cookie = r.u32()
        p: Patch | None = None
        if cookie in (PATCH, NEWPATCH, COPYPATCH, COPYNEWPATCH):
            if cookie in (COPYPATCH, COPYNEWPATCH):
                copy_start = r.u32()
            start = r.u32()
            end = r.u32()
            name = meta_string(r)
            baseline = read_patch_blob(mem, start + BASELINE_OFFSET, end + 1 - start)
            if cookie in (COPYPATCH, COPYNEWPATCH):
                payload = read_patch_blob(mem, copy_start, end + 1 - start)
            else:
                payload = read_patch_blob(mem, start, end + 1 - start)
            if payload is None:
                raise ValueError(f"missing payload blob for {name}")
            p = Patch(name, start, end, baseline, payload,
                      is_new=cookie in (NEWPATCH, COPYNEWPATCH))
        elif cookie in (REPLACE4, LAST2OF4):
            addr = r.u32(); old = r.u32(); new = r.u32(); name = meta_string(r)
            if cookie == REPLACE4:
                p = Patch(name, addr, addr + 3, old.to_bytes(4, "big"),
                          new.to_bytes(4, "big"))
            else:
                p = Patch(name, addr + 2, addr + 3, old.to_bytes(4, "big")[2:],
                          new.to_bytes(4, "big")[2:])
        elif cookie == JSRHOOK:
            addr = r.u32(); name = meta_string(r)
            p = Patch(name, addr, addr + 3, None, bytes.fromhex("F0480009"), jsr=True)
        elif cookie == ENDCOOKIE:
            break
        else:
            # SharpTune ignores unrecognised cookies in the patch pass.
            continue
        mod.add(p)
    return mod


def validate(rom: bytearray, patch: Patch) -> list[str]:
    errs = []
    actual = bytes(rom[patch.start:patch.end + 1])
    if len(actual) != patch.length:
        return [f"{patch.name}: range outside ROM"]
    if patch.jsr:
        mask = bytes.fromhex("F0FF0000")
        check = bytes.fromhex("400B0000")
        masked = bytes(a & m for a, m in zip(actual, mask))
        if masked != check:
            errs.append(f"{patch.name}: JSR hook bytes {actual.hex()} fail mask check")
        return errs
    if patch.is_new:
        bad = sum(1 for b in actual if b != 0xFF)
        if bad:
            errs.append(f"{patch.name}: {bad} non-FF bytes in new-data region")
        return errs
    if patch.baseline is None:
        errs.append(f"{patch.name}: no baseline")
    elif len(patch.baseline) != patch.length:
        errs.append(f"{patch.name}: baseline length {len(patch.baseline)} != {patch.length}")
    else:
        for i, (a, b) in enumerate(zip(actual, patch.baseline)):
            if a != b:
                errs.append(f"{patch.name}: byte {i} at {patch.start + i:#x}: "
                            f"ROM {a:02X} != baseline {b:02X}")
                if len(errs) >= 3:
                    break
    return errs


def write_srec(path: Path, start: int, data: bytes) -> None:
    with path.open("a") as f:
        written = 0
        while written < len(data):
            chunk = data[written:written + 16]
            count = len(chunk) + 5
            addr = start + written
            total = (count + sum((addr >> (8 * i)) & 0xFF for i in range(4)) + sum(chunk)) & 0xFF
            f.write(f"S3{count:02X}{addr:08X}{chunk.hex().upper()}{(total ^ 0xFF):02X}\n")
            written += len(chunk)


def hewbuild(mot: Path, rom_path: Path, outdir: Path) -> int:
    outdir.mkdir(parents=True, exist_ok=True)
    mod = parse_mod(mot)
    print(f"MODID: {mod.modident}")
    print(f"  address {mod.modident_addr:#x}, ECUID {mod.initial_ecuid} -> {mod.final_ecuid}")
    print(f"  CALID  {mod.initial_calid} -> {mod.final_calid}")
    print(f"  patches: {len(mod.patches)}")
    oem = rom_path.read_bytes()
    if len(oem) != 0x100000:
        raise ValueError(f"expected 1 MB ROM, got {len(oem)} bytes")

    # Baseline report + complete patch file with appended baseline records.
    patchfile = outdir / f"{mod.modident}.patch"
    patchfile.write_text(mot.read_text())
    report: list[str] = ["=== SharpTune-compatible patch validation (Python port) ===",
                         f"ROM: {rom_path} SHA256 {hashlib.sha256(oem).hexdigest()}",
                         f"MODID: {mod.modident}", ""]
    failures = 0
    for p in mod.patches:
        errs = validate(bytearray(oem), p)
        if errs:
            failures += len(errs)
            report.append(f"[FAIL] {p.name} @ {p.start:#08x}..{p.end:#08x} ({p.length} bytes)")
            report.extend("    " + e for e in errs)
        else:
            report.append(f"[OK]   {p.name} @ {p.start:#08x}..{p.end:#08x} ({p.length} bytes)")
        if p.baseline is not None:
            write_srec(patchfile, p.start + BASELINE_OFFSET, p.baseline)
    if failures:
        report.append(f"\nRESULT: FAIL ({failures} baseline mismatches); patch not applied")
        (outdir / "patch_validation.txt").write_text("\n".join(report) + "\n")
        print("\n".join(report[-10:]))
        return 1

    # Apply
    patched = bytearray(oem)
    for p in mod.patches:
        patched[p.start:p.end + 1] = p.payload
    (outdir / "patched.bin").write_bytes(patched)

    # Remove from the patched image
    reverted = bytearray(patched)
    for p in mod.patches:
        old = p.payload if p.jsr else (bytes([0xFF]) * p.length if p.is_new else p.baseline)
        if old is None:
            old = bytes([0xFF]) * p.length
        reverted[p.start:p.end + 1] = old
    (outdir / "reverted.bin").write_bytes(reverted)
    ok = reverted == oem
    report.append(f"\nPatched bytes changed: {sum(a != b for a, b in zip(oem, patched))}")
    report.append(f"Reverted == OEM: {ok}")
    report.append(f"RESULT: {'PASS' if ok else 'FAIL'} (apply/remove round trip)")
    (outdir / "patch_validation.txt").write_text("\n".join(report) + "\n")
    (outdir / "modinfo.txt").write_text(
        f"modident={mod.modident}\nmodident_address={mod.modident_addr:#x}\n"
        f"calid={mod.final_calid}\necuid={mod.final_ecuid}\n"
        f"author={mod.author}\nbuild={mod.build}\ninfo={mod.info}\n"
        f"patch_file={patchfile}\n")
    print(f"Wrote {outdir}/patched.bin, reverted.bin, {patchfile.name}, patch_validation.txt")
    print(f"Round trip: {'PASS' if ok else 'FAIL'}")
    return 0 if ok else 1


def inspect(mot: Path) -> int:
    mod = parse_mod(mot)
    print(f"MODID: {mod.modident} @ {mod.modident_addr:#x}")
    print(f"CALID: {mod.initial_calid} -> {mod.final_calid}")
    print(f"ECUID: {mod.initial_ecuid} -> {mod.final_ecuid} @ {mod.ecuid_addr:#x}")
    print(f"Build: {mod.build}, Author: {mod.author}")
    for p in mod.patches:
        print(f"  {p.start:#08x}..{p.end:#08x}  {p.name}"
              f"{' [NEW]' if p.is_new else ''}{' [JSR]' if p.jsr else ''}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("inspect")
    p.add_argument("mot")
    p = sub.add_parser("hewbuild")
    p.add_argument("mot")
    p.add_argument("rom")
    p.add_argument("outdir")
    p.add_argument("--calid", default="AE5L500L")
    args = ap.parse_args()
    try:
        if args.cmd == "inspect":
            return inspect(Path(args.mot))
        return hewbuild(Path(args.mot), Path(args.rom), Path(args.outdir))
    except Exception as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
