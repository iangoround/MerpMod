# Tooling / script / definition inventory (research record)

Inventory of `~/Documents/GitHub/tooling`, `ECU-Link`, `SD-Flash`, `RomRaider`,
`SubaruDefs`, `mafscaling` and installed host tools (2026-11-28).

## 1. Available toolchains (current host after user update)

- `sh-elf-gcc`, `sh-elf-as`, `sh-elf-ld`, `sh-elf-objcopy`, `sh-elf-nm` —
  `/usr/bin`, GCC 13.2. Used by `../../tools/build_linux.sh`.
- Ghidra 12.2 `/home/ian/tools/ghidra_12.2_PUBLIC`, JDK 25
  `/home/ian/tools/jdk-25`, MCP service on `127.0.0.1:8082/mcp`.
- Capstone 5.0.7 in system Python (`CS_MODE_SH4 | CS_MODE_SHFPU |
  CS_MODE_BIG_ENDIAN`).
- SharpTune C# source at `~/Documents/GitHub/SharpTune`; Windows GUI cannot run
  here, but the patch engine was ported to `../../tools/sharp_patch.py`.
- Absent: `pwsh`/`powershell`, `wine`, `mono`, HEW, ECUFlash, ECUFlash-side
  J2534 (`op20pt32.dll`). Final checksum correction + flashing on other machine.

## 2. Live diagnostic/logging tools (Windows, 32-bit PowerShell + J2534)

Paths under `~/Documents/GitHub/ECU-Link/`:
`ssm_can_log.ps1`, `ssm_tune_log.ps1`, `ssm_full_log.ps1`, `ssm_can_stream.ps1`,
`ssm_can.ps1`, `eculink_gui.py`, `baseline_summary.py`, `lc1_wb.py`,
`tools/diagnostics/obd_pid.ps1|.py`, `read_front_o2.ps1`, `log_15s_test.ps1`,
`log_boost_leak_pull.ps1`, `analyze_p0132.py`, `analyze_rich_episodes.py`,
`analyze_afr_rich.py`, `aflearn_timeline.py`, `verify_scaling_channels.py`,
`compare_scaling.py`, `find_table_addresses.py`, `analyze_boost_leak.py`,
`run_tests.py`. Most have hard-coded `C:\Dev\...` paths.

ROM/VE helpers: `inventory_roms.py`, `diff_rom.py`, `verify_checksum.py`,
`derive_checksum.py`, `validate_checksum.py`, `disasm_maf.py`, `debug_maf_hook.py`,
`trace_maf_callers.py`, `diag_step1..8_*.py`, `diag_cel_hook.py`,
`build_hook_isolation.py`, `build_cel_fix_variants.py`, `verify_engine_speed_ptr.py`,
`build_megasquirt_VE.py`, `calc_ve_table.py`, `check_ve_against_boost_log.py`,
`patch_ve_into_bin.py`, `verify_ve_patch.py`.

## 3. Definition generation / repair

`~/Documents/GitHub/tooling/handoff/tools/`: `generate_wideband_defs.py`
(parses `0x432100xx` DefinitionData records), `merge_wideband_rr_ecu.py`,
`move_rr_mod_block_first.py`, `rebuild_rr_mod_tables.py`,
`verify_wideband_build.py`, `install_defs.py`, `cleanup_stale_defs.py`.
`tooling/handoff/bundle_scaling_fixes/`: `fix_axes.py`, `repair_axes.py`,
`fix_bundle_rr.py`, `fix_flash_sd.py`, `fix_sd_states.py`, `diagnose_rr_selection.py`
and many `check_*.py`. Duplicates under `tooling/switch-wbo2/tools/`.

## 4. Definitions available

- SD-Flash/definitions (12 files, copied byte-identical to `MerpMod/Definitions/`):
  stock AE5L500L ECUFlash/RR, Flash mod ECUFlash/RR/logger, 32BITBASE,
  logger.dtd, backups.
- SubaruDefs working tree: **no AE5L500L**; stock versions in git history
  (commits `c73f3eb`, `e9c25aa`, branch `origin/RomRaiderV2Definitions`);
  AE5-family present: `AE5F301D` (Liberty GT).
- MerpMod/TestRom: older stock copies `AE5L500L.xml`, `RR_AE5L500L.xml`.
- `SD-Flash/file_hashes.txt` is stale; do not use as truth.

## 5. ROM images

Stock and variants under `SD-Flash/roms/` and `roms/testing/` (all 1 MB):
`AE5L500L.bin` (4fe88a9c…), `MSveBlend`, `MSveBlend.Scaledfor565cc`,
`VEfromNovDrives`, `P0132-monitor-threshold-test`, `NoCelHook.SD.Mode.VEfromMAF`,
`CELscratch_A/B`, `CELpair`. `ECU-Link/read_image*.bin` are ECU readbacks with
same CALID but different SHA. No `AE5L500L.hex` exists; only sibling
`AE5IB00V.hex`, `AE5K700V.hex` in `MerpMod/Reference Roms/`.
Patches: SD-Flash `*.patch` (Flash, NoRevLim, pEngineSpeedFix).

## 6. Snapshot caveat

`tooling/` is a snapshot of `C:\Dev` (299 files, `MANIFEST.md`), not a
maintained CLI; scripts are one-off with Windows paths. FreeSSM/SSM3 helpers
need Windows DLLs; `emulate_maf.py` needs Unicorn (absent).
