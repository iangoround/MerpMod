# Tooling available for AE5L500L work

## 1. Installed and used in this pass

| Tool | Path / invocation | Purpose |
|---|---|---|
| Ghidra 12.2 + JDK 25 | `/home/ian/tools/ghidra_12.2_PUBLIC/support/analyzeHeadless`, `JAVA_HOME=/home/ian/tools/jdk-25` | Full SH-4 auto-analysis, function/call/xref export, decompilation |
| Ghidra MCP (HTTP) | `http://127.0.0.1:8082/mcp`, program `/home/ian/Documents/GitHub/SD-Flash/roms/AE5L500L.bin` | Interactive verification of xrefs, function bodies, memory reads |
| Capstone 5.0.7 | system `python3 -c "import capstone"` | Independent SH-4/BE/SHFPU decode spot checks |
| Python 3 stdlib | `/usr/bin/python3` | Validation scripts, XML/hash checks, report generation |
| sh-elf-gcc 13.2 | `/usr/bin/sh-elf-gcc`, `sh-elf-as/ld/objcopy/nm` | Full Linux rebuild of the SH7058 firmware (`-m2e`, big-endian default) |
| SharpTune source | `~/Documents/GitHub/SharpTune` | Reference C# implementation of `rommod hewbuild`; ported to `tools/sharp_patch.py` |
| Python patch port | `Docs/AE5L500L/tools/sharp_patch.py` | S-record parse, metadata cookies, baseline generation, apply/remove/round-trip |
| gcc (32-bit mode) | `gcc -m32 -fsyntax-only` | Host-side syntax proxy for HEW C sources |
| git | — | Repo history / provenance checks |

Export scripts committed here: `tools/ExportFullMap.java`, `tools/AddRamBlock.java`,
`tools/decomp_targets.txt`, `tools/analyst_names.tsv`.
Analysis scripts: `tools/verify_ae5l_map.py`, `tools/sh4_spot_check.py`,
`tools/generate_function_index.py`, `tools/check_definitions.py`.
Build scripts: `tools/build_linux.sh` (target select + compile + link + S-record),
`tools/sharp_patch.py` (SharpTune-compatible patching),
`tools/generate_defs.py` (definition address/MODID rewrite),
`tools/make_handoff.py` (manifest for the ECUFlash machine),
`tools/make_flash.sh` (all of the above),
`tools/linux_link.ld` (GNU ld layout matching the HEW section map).

Full build command:

```bash
cd ~/Documents/GitHub/MerpMod
bash Docs/AE5L500L/tools/make_flash.sh AE5L500L Flash
# OEM_ROM=/path/to/AE5L500L.bin overrides the default SD-Flash stock image
```

Outputs are in `build_linux/AE5L500L_Flash/` (gitignored); the text reports are
copied into `validation/`.

## 2. Existing project tooling (not re-run here)

### Live logging / diagnostics (Windows, 32-bit PowerShell + Tactrix J2534)

- `ECU-Link/ssm_can_log.ps1`, `ssm_tune_log.ps1`, `ssm_full_log.ps1`,
  `ssm_can_stream.ps1` (used by `eculink_gui.py`), `ssm_can.ps1`.
- `ECU-Link/eculink_gui.py` — live dashboard with field selection and ECUID check.
- `ECU-Link/tools/diagnostics/obd_pid.ps1` / `obd_pid.py`, `read_front_o2.ps1`,
  `analyze_p0132.py`, `analyze_rich_episodes.py`, `log_boost_leak_pull.ps1`,
  `analyze_boost_leak.py`, `check_ve_against_boost_log.py`.
- `ECU-Link/lc1_wb.py` — Innovate LC-1/LM-1 ISP wideband decoder (19200 8N1).
- Transport: ISO15765 500 kbit/s, req `0x7E0` / resp `0x7E8`, SSM `A8` reads,
  no ISO-TP PCI byte added by caller, 4-byte CAN-ID flow-control filter.

### Build / patching (Windows only)

- HEW2 + KPIT GNUSH-ELF, project `MerpMod/MerpMod.hwp`, config `Flash_Testing`.
- SharpTune `SD-Flash/hew/SharpTune.exe`: imports `.map`, validates patch
  baselines, applies/removes patches, generates ECUFlash/RomRaider definitions.
- `Targets/TargetSelection.bat`, `TestRom/Update.bat`, `GitVersionUpdate.bat`.
- `tooling/handoff/tools/*` for definition generation/repair, especially
  `generate_wideband_defs.py`, `merge_wideband_rr_ecu.py`,
  `move_rr_mod_block_first.py`, `rebuild_rr_mod_tables.py`, `verify_wideband_build.py`.

### Other RE scripts

- `ECU-Link/diag_step1..8_*.py`, `diag_cel_hook.py`, `build_hook_isolation.py`,
  `build_cel_fix_variants.py`, `verify_engine_speed_ptr.py`, `verify_pull_ptrs.py`.
- `SD-Flash/docs/diagnostics/*` — copies used during the no-start investigation.
- `tooling/freessm/ssm3_tools/*` — SSM3 database/decompilation helpers (Windows DLLs).
- Prior decompilations: `SD-Flash/docs/decomp/*.c`.

See `ECU-Link/DIAGNOSTIC_TOOLING.md`, `ECU-Link/README.md`, `tooling/README.md`
for invocation details and caveats. Most scripts are one-off with hard-coded
`C:\Dev\...` paths.

## 3. Host limitations (observed)

- No `pwsh`/`powershell`, `wine`, `mono`, HEW, SharpTune runtime, ECUFlash or
  J2534 hardware. HEW is not needed any more: `sh-elf-gcc` builds the firmware
  and the Python port handles patching/definitions. Final checksum correction
  and flashing must still happen on the Windows machine with ECUFlash.
- No J2534 driver/hardware path validated from Linux (`op20pt32.dll` absent;
  RomRaider ships Linux `j2534.so` but no vehicle test is documented).
- `capstone` is now installed in system Python; `unicorn` is not, so
  `ECU-Link/emulate_maf.py` cannot run.
- Ghidra's in-session program currently has no `0xFFFF0000` RAM block (the MCP
  session is a plain raw-binary import); our headless export added one.
- Ghidra auto-analysis stops at roughly `0xBF66E` for code; higher addresses are
  calibration tables/data, which is expected for this ROM.
