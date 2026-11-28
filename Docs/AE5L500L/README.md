# AE5L500L reverse-engineering & MerpMod enablement

This folder is the working knowledge base for the AE5L500L (2013 USDM WRX,
SH7058, 1 MB) port. Everything here was assembled from the repos in
`~/Documents/GitHub` (MerpMod, SD-Flash, ECU-Link, SubaruDefs, RomRaider,
tooling) plus fresh Ghidra 12.2 analysis of the stock ROM.

**Stock ROM analysed:** `../SD-Flash/roms/AE5L500L.bin`
SHA-256 `4fe88a9ccef166127b7741dffa583cac015ed8a604f3d71d436a5c35abe8ef82`
(MD5 `5d6aa288e2d4ed41fe2eed1697fabc2e`). CALID `AE5L500L` at `0x2004`,
ECUID `8A12584007` at `0xD97EC`.

> ⚠️ **Vehicle safety:** do not flash to a road car. The CEL signal hook in the
> original Flash build causes a crank/no-start on this ECU. This work makes the
> safe (stock-pointer) behaviour the default in source. Bench/test ECU only.

## Documents

| File | Contents |
|---|---|
| [RESEARCH_FINDINGS.md](RESEARCH_FINDINGS.md) | Consolidated findings from every repo: no-start RCA, CL/OL, P0132, logging, definition hazards, open questions |
| [OEM_CODEBASE.md](OEM_CODEBASE.md) | ROM layout, 4,035-function map, key routines, RAM/calibration map, diagnostic channels |
| [HOOKS_AND_RAM.md](HOOKS_AND_RAM.md) | Hook slots with OEM values, RAM hole, CEL pairing, safety tiers |
| [VALIDATION_REPORT.md](VALIDATION_REPORT.md) | Checks actually run, with commands and results |
| [TOOLING.md](TOOLING.md) | Tools, commands, host limitations |
| [DEFINITIONS.md](DEFINITIONS.md) | Definition bundle copied from SD-Flash, install paths, collisions |
| [CHANGELOG.md](CHANGELOG.md) | Source/config changes made in this pass |
| [FUNCTION_INDEX.md](FUNCTION_INDEX.md) | Generated full function table (all 4,035 functions) |
| `ghidra/` | Raw reproducible exports: functions, call graph, xrefs, symbols, data items, 34 decompiled key routines |
| `validation/` | Machine-generated verification reports |
| `tools/` | Scripts and Ghidra Java exporter used to regenerate the above |
| `RESEARCH/` | Full multi-repo research records: SD-Flash notes, ECU-Link notes, tooling inventory, SharpTune source map |

## Headline facts

- **4,035 functions** auto-analysed; **180,095 references**; **8,610 static call edges**.
  35 functions carry analyst/target names; the rest remain address-mapped (`FUN_*`).
- Core helpers: `sPull2DFloat` `0xBE830` (261 callers), `sPull3DFloat` `0xBE8E4`
  (105 callers), `sOutsideBand` `0xBE608`, `sMaxFloat` `0xBE960`.
- ROM hole `0xDAE88..0xF8900` (0x1DA78 all-`0xFF` bytes) carries all MerpMod code.
- RAM hole used by MerpMod `0xFFFFB720..0xFFFFBF70`; largest unreferenced RAM gap
  found by Ghidra is `0xFFFFB719..0xFFFFBF90`.
- `pEngineSpeed` must be `0xFFFF6620`; `0xFFFF6648` is an RPM **delta**
  (`[0xFFFF6620]-[0xFFFF67BC]`) with only two OEM references.
- 247 SSM addresses are responsive; **0** direct-RAM A8 addresses responded, so
  experimental CL/OL RAM channels cannot currently be logged over SSM.

## Linux build (new)

The whole Flash build now runs on Linux: `sh-elf-gcc` replaces HEW, and a
Python port of SharpTune's `rommod hewbuild` applies/removes/validates patches.
Definitions for the new MODID are regenerated from DefinitionData metadata,
and a handoff manifest is written for the ECUFlash machine.

```bash
bash Docs/AE5L500L/tools/make_flash.sh AE5L500L Flash
# outputs: build_linux/AE5L500L_Flash/patchout/{patched.bin,HANDOFF.md,definitions/}
```

This pass built MODID `AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02`
from git HEAD `6ae0e0ad`; **all 7 patch baselines validated** and the
apply→remove round trip is byte-identical to OEM. The ROM still needs the
checksum correction and a bench test on the ECUFlash machine.

## Reproduce analysis

```bash
cd ~/Documents/GitHub/MerpMod
python3 Docs/AE5L500L/tools/verify_ae5l_map.py --out Docs/AE5L500L/validation/map_validation.txt
python3 Docs/AE5L500L/tools/generate_function_index.py
python3 Docs/AE5L500L/tools/check_definitions.py
```

Ghidra re-export (needs Ghidra 12.2 + JDK 25; see [TOOLING.md](TOOLING.md):

```bash
export JAVA_HOME=/home/ian/tools/jdk-25
/home/ian/tools/ghidra_12.2_PUBLIC/support/analyzeHeadless \
  /tmp/opencode/ae5l-clean AE5L500L_clean \
  -import ../SD-Flash/roms/AE5L500L.bin -loader-baseAddr 0 \
  -processor SuperH4:BE:32:default -cspec default \
  -scriptPath Docs/AE5L500L/tools \
  -postScript AddRamBlock.java \
  -postScript ExportFullMap.java \
  "$PWD/Docs/AE5L500L/ghidra" \
  "$PWD/Targets/AE5L500L.map" \
  "$PWD/Docs/AE5L500L/tools/decomp_targets.txt"
```

## Confidence labels used throughout

- **Observed** — verified against ROM bytes, Ghidra references, or a machine-generated report.
- **Inferred** — decompilation-based interpretation with stated evidence; not runtime-confirmed.
- **Unresolved** — no evidence yet; explicitly not claimed.
