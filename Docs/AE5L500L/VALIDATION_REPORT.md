# AE5L500L — validation report (this pass)

All commands were run on this Linux host, 2026-11-28, against the stock ROM
`../SD-Flash/roms/AE5L500L.bin` (SHA-256 `4fe88a9c…c82`). Reports are committed
under `validation/`; scripts under `tools/`.

## 1. Target map and ROM baseline — PASS

```
python3 Docs/AE5L500L/tools/verify_ae5l_map.py --out Docs/AE5L500L/validation/map_validation.txt
```

`map_validation.txt`: **PASS (0 issues)**. Highlights:
- CALID `AE5L500L`, ECUID `8A12584007`.
- All 18 hook slots hold their expected OEM pointer (MAF, rev-limit, memory
  reset/limit, boost/WGDC, timing, POLF KCA, injector scaling, CEL).
- ROM hole at `0xDAE88`: 121,464 (`0x1DA78`) consecutive `0xFF` bytes.
- Target header and generated `TargetHeader.h` agree on all 13 cross-checked
  symbols, including the fixed `pEngineSpeed = 0xFFFF6620`.
- Literal count: `0xFFFF6620` appears 233 times, the RPM delta `0xFFFF6648`
  once (at `0x39C34`, harmless).
- Independent Ghidra MCP xref counts: `0xFFFF6620` 312 refs, `0xFFFF6648` 2 refs.

## 2. Patched ROM CEL-pointer audit — 3 expected REVIEWs

```
python3 Docs/AE5L500L/tools/verify_ae5l_map.py \
  --patched ../SD-Flash/roms/*.bin ../SD-Flash/roms/testing/*.bin \
  --out Docs/AE5L500L/validation/patched_rom_audit.txt
```

`patched_rom_audit.txt`: **FAIL (3 issues)** — by design. All working/test ROMs
have the stock/safe `hCelSignal = 0xFFFFA384`, including the vehicle-tested
SD-mode images. The three flagged files are the experimental CEL scratch/pair
variants (`0xFFFFB800`, `0xFFFFB900`, `0xFFFFB7FC`) with no documented vehicle
test. No image contains the known no-start value `0xFFFFB788`.

## 3. Independent Capstone decode — PASS

```
python3 Docs/AE5L500L/tools/sh4_spot_check.py
```

`capstone_spot_check.txt`: **PASS (0 issues)**. Capstone 5.x with
`CS_MODE_SH4 | CS_MODE_SHFPU | CS_MODE_BIG_ENDIAN` independently found:
- `sMafCalc` loads its hook slot at `0x4A38`: `mov.l 0x4a88,r3`.
- CEL driver (`0x7FE38`) loads `0x7FF04` five times.
- Rev-limit routine loads flag pool `0x3B788` repeatedly.
- `sPolf` loads GBR base pool `0x36264` at `0x36058`.

These agree with the Ghidra literal-pool export.

## 4. Ghidra full map export — success

Fresh import (no reused project) with Ghidra 12.2 / JDK 25:

```
analyzeHeadless /tmp/opencode/ae5l-clean AE5L500L_clean \
  -import ../SD-Flash/roms/AE5L500L.bin -loader-baseAddr 0 \
  -processor SuperH4:BE:32:default -cspec default \
  -scriptPath Docs/AE5L500L/tools \
  -postScript AddRamBlock.java \
  -postScript ExportFullMap.java "$PWD/Docs/AE5L500L/ghidra" \
  "$PWD/Targets/AE5L500L.map" "$PWD/Docs/AE5L500L/tools/decomp_targets.txt"
```

Log results:
- 1,677 map symbols applied; **4,035 functions**; **180,095 references**.
- 34 key-function decompilations written (`ghidra/decomp_*.c`).
- Three decompile targets were not function entries in the clean analysis
  (`0x4A2C` MAF routine, `0x10290` memory reset, `0x9A75B` DTC byte). Their
  addresses are still mapped in `symbols.tsv` / `xrefs_all.tsv`; the first two
  were split differently by the earlier targeted project, whose decompilations
  remain in `SD-Flash/docs/decomp/`.
- 4 small body-range overlaps were detected and are listed in `FUNCTION_INDEX.md`.
  They are Ghidra boundary artifacts, not evidence of overlapping code.
- Generated index: `python3 tools/generate_function_index.py` → 4,035 rows,
  35 named functions, 4 overlaps.

## 5. Definition bundle — PASS

```
python3 Docs/AE5L500L/tools/check_definitions.py
```

`definitions_manifest.txt`: **PASS**. All 12 files under `MerpMod/Definitions/`
are byte-identical to `SD-Flash/definitions/`; every `.xml` parses; the Flash mod
definition resolves `internalidaddress=DAE88`, ECUID `9D9B2CA631`, and the stock
definition resolves `internalidaddress=2004`, ECUID `8A12584007`.

## 6. Source/config edits — host syntax check PASS

The Renesas toolchain is not installed on Linux, so a real HEW build could not
be run. As a proxy:

```
gcc -m32 -fsyntax-only -I/tmp/opencode/ccinc -I. Definition.c Metadata.c
```

Both edited files pass with no errors (only pre-existing warnings). The
`/tmp/opencode/ccinc` directory contains lower-case symlinks for the headers so
the case-sensitive Linux filesystem can resolve the Windows-style includes.

**Not validated:** actual SH-4 code generation, link addresses, SharpTune patch
baseline validation for a *newly built* ROM, checksum correction, ECUFlash /
RomRaider definition generation, and any vehicle or bench-Ecu test.

## 7. Linux firmware rebuild + patch application — PASS

```
bash Docs/AE5L500L/tools/make_flash.sh AE5L500L Flash
```

- `sh-elf-gcc -m2e` compiled 36 source files with no errors; link produced
  `MerpMod.elf` and `MerpMod.mot` with `_ResetHandler` at `0xE00000` and all
  HEW section addresses preserved (`linux_link.ld`).
- Metadata header matches SharpTune's expected cookies; MODID
  `AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02`, ECUID
  `9D9B2CA631`, CALID `AE5L500L`.
- Python `rommod hewbuild` port parsed **7 patches**: CALID, ECUID, ROM-hole
  code (`0xDAE88..0xDC2B4`, 5,165 bytes), CEL hook (no-op), MAF hook, memory
  reset hook, rev-limit hook. **All 7 baselines matched** the OEM ROM; the
  generated `.patch` includes baseline S3 records at `+0xFF000000`.
- Apply→remove→compare: **PASS** — `reverted.bin` is byte-identical to OEM
  (SHA-256 `4fe88a9c…c82`). `patched.bin` changes 5,084 bytes, all in the
  expected slots/ROM hole; reset vector unchanged.
- Hook verification: `hMafCalc 0x4A88 → 0xDC118` (`ComputeMassAirFlow`),
  `hMemoryReset 0xFCE8 → 0xDBC58` (`Initializer`),
  `hRevLimDelete 0x4ACB8 → 0xDba94` (`RevLimHook`),
  `hCelSignal 0x7FF04 → 0xFFFFA384` (stock/safe).
- Definition bundle for the new MODID generated: 33 table addresses updated in
  each of the ECUFlash and RR ECU definitions; all XML parses; stock base
  definitions left untouched.
- Evidence: `validation/linux_build_patch_validation.txt`,
  `validation/linux_build_handoff.md`, `validation/linux_build_modinfo.txt`.
- Cross-check of the Python port against a **real SharpTune-generated patch**
  (`SD-Flash/patches/AE5L500L...19.11.26.16.22.patch`): all 7 baselines OK,
  7,183 bytes changed (exactly matching `AE5L500L_port_notes.md`), apply/remove
  round trip byte-identical. Evidence:
  `validation/historical_patch_port_validation.txt`.
- **Not done here:** Subaru checksum correction (ECUFlash on the Windows
  machine), bench ECU test, vehicle test. SharpTune itself does not compute the
  checksum, and the candidate simple sums do not reproduce the stored word.

## 8. Checklist against the original request

| Question | Status |
|---|---|
| Expand MerpMod for AE5L500L | CEL no-start guard, opt-in diagnostic channels, definitions bundle, full map, Linux build + patch + handoff pipeline; final checksum/flash pending |
| Map all functions / OEM codebase | Answered: 4,035 functions + call graph + xrefs + 34 key decompilations + subsystem documentation |
| Validate/test/sanity-check | Answered where host permits (items 1–6); vehicle and Windows-toolchain checks remain open |
| Pull latest definitions from SD-Flash | Answered: 12 files copied and hash-verified |
| Reference definitions for other OEM ROMs | Answered: SubaruDefs searched (no AE5L500L in working tree; git-history copies noted), sibling AE5F301D present; RomRaider logger/ECU defs cross-referenced |
| Keep docs/findings in MerpMod | Answered: this folder |

## 9. Residual unknowns

See [RESEARCH_FINDINGS.md](RESEARCH_FINDINGS.md) §9. The most consequential are:
exact CEL alias mechanism, global CL/OL gate, P0132 thresholds, runtime status
of `sShortToFloat`, and vehicle validation of any new build.
