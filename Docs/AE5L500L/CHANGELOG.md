# Changes in this pass (2026-11-28)

> **2026-12-10 update:** the Force Open Loop flag (`OL_FORCE_HACKS`) was added
> on top of this pass — see [OL_FORCE.md](OL_FORCE.md) and the
> [2026-12-10 section](#2026-12-10--force-open-loop-flag) below.

## 2026-12-10 — Force Open Loop flag

- New `OL_FORCE_HACKS` feature (Flash config, on by default; flag itself
  defaults to 0 = stock behavior): calibration flag **"Force Open Loop"**
  forces full-time open loop fueling for tuning, in the ECU's own force-OL
  state, without DTC-visible inconsistencies. Full design, addresses, DTC
  analysis and validation status: [OL_FORCE.md](OL_FORCE.md).
- Source: `Flash.h`, `Targets/AE5L500L.h`(+`TargetHeader.h`), `Externs.h`,
  `RamVariables.h` (4 shadow u16 at struct tail), `FuelHackTables.c` (flag),
  `FuelHacks.c` (hook), `Initializer.c` (boot seed), `Metadata.c` (5
  baseline-validated patches: sPolf vector `0x4ACDC` + the four
  `sClOlTransition` delay literals `0x367F4/8/C`, `0x369EC`), `Definition.c`
  (`DEFNEW1D`).
- Definitions (both `Definitions/` and `SD-Flash/definitions/`, in sync):
  flag entry in the EcuFlash mod XML, RomRaider `Switch` block (OFF/ON),
  `ForceOpenLoop` bloblist scaling + `MerpMod Fueling` table def in
  `32BITBASE.xml`.
- `generate_defs.py` **bug fix**: 3D tables previously emitted the C descriptor
  address and stale nested X/Y axis addresses; now they emit data-cell +
  descriptor-pointer axis addresses for both editors, and
  `Bases/32BITBASE.xml` ships with the bundle. The 2026-11-28 bundle has the
  same latent bug (its definitions were never opened in EcuFlash).
- `make_handoff.py`: hook verification table extended with the 5 new slots.
- Tooling: `SD-Flash/docs/diagnostics/build_ol_force_rom.py` assembles the
  final ROM (MerpMod build + VE table transplant from the current VE
  candidate, with axis/cell/range verification).

## 2026-11-28 pass (original)

All changes are in the MerpMod working repo. The stock ROM and existing shipped
patch files were not modified; a newly built `patched.bin` is generated under
the gitignored `build_linux/` directory as a handoff artifact.

## Source / config (safety + diagnostics)

| File | Change |
|---|---|
| `Metadata.c` | CEL hook patch target now selected by `CEL_SIGNAL_HOOK_TARGET`. With `CEL_SIGNAL_HOOK_DISABLED`, `oldval == newval` (validated no-op), preventing the AE5L500L crank/no-start. Comment documents the evidence and re-enable requirements. |
| `Targets/AE5L500LConfig.h`, `TargetConfig.h` | Added `CEL_SIGNAL_HOOK_DISABLED 1` and `DIAGNOSTIC_LOGGING 0` with rationale. |
| `Targets/AE5L500L.h`, `TargetHeader.h` | Added 10 experimental OEM diagnostic pointer defines (`pDiagFuelStatus`, `pDiagAfFault`, `pDiagAfFaultSource`, `pDiagClOlCounter/Delay/Threshold/InProgress`, `pDiagPolfActive`, `pDiagAf1ResPreSub`, `pDiagAfCurrent`). |
| `Definition.c` | Added opt-in `DEFINERAM` block (`DIAGNOSTIC_LOGGING=1`) exposing those channels in generated logger definitions. Default off: no change to normal builds. |
| `Metadata.c` | `endoffile` moved to its own `MetaDataEnd` section so newer linkers cannot place the terminator before patch records (SharpTune stops at the first `0x00090009`). |
| `ResetHandler.s` | Added `.global _ResetHandler` so GNU ld can set the ELF entry point. |
| `.gitignore` | Ignore generated `build_linux/` outputs. |

**Build status:** a full Linux rebuild now exists (see below), so a ROM is
generated and its patch baselines validated. Final checksum correction and
flashing still need the Windows/ECUFlash machine.

## Definitions

- Copied `SD-Flash/definitions/` → `MerpMod/Definitions/` (12 files, 8.5 MB).
- Verified byte-identical to source; manifest in `validation/definitions_manifest.txt`.

## Documentation & derived data (all new)

- `Docs/AE5L500L/README.md` — index, quick facts, reproduce commands.
- `Docs/AE5L500L/RESEARCH_FINDINGS.md` — consolidated findings from MerpMod,
  SD-Flash, ECU-Link, SubaruDefs and tooling notes.
- `Docs/AE5L500L/OEM_CODEBASE.md` — ROM layout, function subsystem map, key
  routines, RAM/calibration map, logging channels.
- `Docs/AE5L500L/HOOKS_AND_RAM.md` — hook table, CEL pairing, RAM hole, safety.
- `Docs/AE5L500L/VALIDATION_REPORT.md` — checks run and results.
- `Docs/AE5L500L/TOOLING.md`, `DEFINITIONS.md`, `CHANGELOG.md`.
- `Docs/AE5L500L/FUNCTION_INDEX.md` — all 4,035 functions with sizes, callers,
  callees and subsystem grouping.
- `Docs/AE5L500L/ghidra/` — reproducible TSV exports (functions, call graph,
  180,095 xrefs, 65,475 symbols, data items, memory blocks) and 34 key
  decompilations.
- `Docs/AE5L500L/validation/` — four machine-generated reports.
- `Docs/AE5L500L/tools/` — Ghidra Java exporter, RAM-block helper, decompile
  target list, analyst-name map, and four Python validation scripts.
- Root `README.md` now links to this folder.

## Linux build / patch pipeline (new tools)

- `tools/build_linux.sh` — target selection, `sh-elf-gcc -m2e` compile of all 36
  HEW project sources, link with `tools/linux_link.ld`, S-record output.
- `tools/sharp_patch.py` — headless Python port of SharpTune's `rommod hewbuild`
  (S-record parser, metadata cookies, patch synthesis, baselines, apply/remove,
  round-trip verification).
- `tools/generate_defs.py` — regenerates ECUFlash/RR definitions for the new
  MODID from the built `DefinitionData` blob (33 table addresses updated).
- `tools/make_handoff.py`, `tools/make_flash.sh` — one-command build and a
  handoff manifest with SHA-256 hashes and hook table for the ECUFlash machine.
- Built MODID: `AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02`;
  7/7 baselines valid; apply/remove round trip byte-identical to OEM.
- Evidence copied to `validation/linux_build_*.txt|md`.

## Deliberately NOT changed

- Existing `Targets/AE5L500L.map` / `.h` hook addresses (all verified correct).
- `pEngineSpeed` — already fixed to `0xFFFF6620`.
- Any `.bin`, `.patch`, `.mot`, or definition XML content.
- Feature flags in `Flash.h` (all same as before).
