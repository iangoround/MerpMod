# SD-Flash repository — full notes review (research record)

This is the verbatim research pass over every documentation file in
`~/Documents/GitHub/SD-Flash` (2026-11-28), cross-referenced with ECU-Link and
handoff notes. It is kept as a historical record; the synthesised conclusions
live in [../RESEARCH_FINDINGS.md](../RESEARCH_FINDINGS.md).

## Files read

`README.md`, `file_hashes.txt`, `docs/AE5L500L_KEY_FUNCTIONS.md`,
`docs/CURRENT_STATE.md`, `docs/BUNDLE_README.txt`,
`docs/OPEN_LOOP_FORCING_RESEARCH.md`, `docs/P0132_CL_OL_ANALYSIS.md`,
`docs/P0132_MONITOR_PATCH.md`, `docs/CEL_HOOK_FIX_PLAN.md`,
`docs/DIAG_HOOK_ISOLATION.md`, `docs/DIAG_NO_REVLIM.md`,
`docs/FLASH_REBUILD_HANDOFF.md`, `docs/MEGASQUIRT_VE_BASELINE.md`,
`docs/MS_VE_SMOOTHED.md`, `docs/VE_CANDIDATE_COMPARISON.md`,
`docs/VE_CARBERY_CANDIDATE.md`, `docs/VE_COMBINED_SMOOTHED.md`,
`docs/VE_FROM_ALL_DRIVES.md`, `docs/VE_FROM_NOV_DRIVES.md`,
`hew/README*.md`, `hew/TODO.md`, `hew/TestRom/AE5L500L_port_notes.md`,
`hew/TestRom/AE5L500L_ghidra_verify_report.txt`, all 10 `docs/decomp/*.c`
and all 19 `docs/diagnostics/*` scripts.

## 1. ROM identity / layout

- Stock `roms/AE5L500L.bin`: MD5 `5d6aa288e2d4ed41fe2eed1697fabc2e`,
  SHA-256 `4fe88a9ccef166127b7741dffa583cac015ed8a604f3d71d436a5c35abe8ef82`.
  CALID `AE5L500L` at `0x2004`; ECUID `8A12584007` at `0xD97EC`.
- `file_hashes.txt` still records `3f2c6776…` for this path — stale snapshot.
- Mod CALID string at `0xDAE88` (ROM-hole start); ROM hole `0xDAE88..0xF8900`
  (0x1DA78 all-`0xFF`), mod code ends ~`0xE59F8` in the historical build.
- Checksum word `0xFFB88`: stale after patching; ECUFlash correction required.
- Mode byte `0xDB070` = `0x01` MAF, `0x02` SD, `0x03` blend; `0xDB071 = 0x80`.
- Injector scaling `0xCBE08`: `0x4599A000` = 4916.0 (≈550.67 cc), 565 cc ROM
  uses `0x45958D21` = 4785.6411.
- VE table `0xDB140..0xDBA3F`, 24×24 uint16 BE, ×0.0000457763672;
  axes `0xDB080` (MAP), `0xDB0E0` (RPM).

## 2. Hook slots (verified from Ghidra report and diagnostics scripts)

| Hook | Slot | OEM value | Mod value |
|---|---|---|---|
| `hMafCalc` | `0x4A88` | `0x000BE830` | `0x000DBA78` (Flash) |
| `hRevLimDelete` | `0x4ACB8` | `0x0003B644` | `0x000DC6D4` |
| `hMemoryReset` | `0xFCE8` | `0x00010290` | `0x000DC26C` |
| `hCelSignal` | `0x7FF04` | `0xFFFFA384` | `0xFFFFB788` (**no-start**) |
| `0x7FEEC` paired CEL pointer | `0x7FEEC` | `0xFFFFA380` | normally stock |
| `hMemoryResetLimit` | `0x11CE8` (earlier `0x10370`) | `0xFFFFBF9F` | `pRamHoleStart-1` |
| `hWgdc` | `0x4A574` | `0x1383C` | stock in working Flash |
| `hPolf` | `0x4ACDC` | `0x36048` | stock in working Flash |
| `hBaseTiming` | `0x4AD9C` | `0x40026` | stock in working Flash |

Derived routines: `sPull2DFloat 0xBE830`, `sPull3DFloat 0xBE8E4`,
`sMafCalc 0x4A2C`, `pMafSensorVoltage 0xFFFF4042`, `pMassAirFlow 0xFFFF40B4`,
`sWgdc 0x1383C` (earlier `0x13D58` was `sWgdc0`), `sBaseTiming 0x40026`,
`sRevLimStart 0x3B644`, `sRevLimEnd 0x3D2D8`, `pFlagsRevLim 0xFFFF7CB4`,
`sCelTrigger 0x7FD9A`, `sMemoryReset 0x10290`, `sShortToFloat 0xBEA6C`
(candidate only).

> "The original MerpMod build only repointed the second one to `0xFFFFB788`
> (`pRamVariables + 104`, the mod's CelSignal byte). The two routines are
> designed to share a struct with a 4-byte offset; repointing only one of them
> breaks that shared state." — `docs/CEL_HOOK_FIX_PLAN.md`

## 3. CL/OL and fuel control

`sPolf 0x36048`, GBR base `0xFFFF7988`, counter `0xFFFF79BE`, threshold
`0xFFFF79C0`, MinActiveOL `0xCC16C = 0.05`, IAM threshold `0xCC168 = 0.35`,
POLF-active flag `0xFFFF79EE` written once at `0x362E8`, read once at `0x3621C`.
Full-ROM scan found no other module accessing `0xFFFF79EE` — it is POLF-local,
not a global CL/OL status byte.

`sClOlDelayCounter 0x362FE` (struct `0xFFFF79BC`: counter +0, delay +2,
condition +4, in-progress +8 = `0xFFFF79C4`); `sClOlTransition 0x36416`
(state `0xFFFF79A0`, condition bytes `0xFFFF79F8..0xFFFF7A02`); delay sources
`0xCBC5E = 750`, `0xCBC5C = 1250`, `0xCBC5A`, `0xCBC58 = 0` (SI-DRIVE);
`sFuelTargetCompRamp 0x36824`, rate `0xCC220 = 20`.

Fuel finalisation: `0x31CFA → 0x31D90 → 0x3201E → 0x32088 → 0x321E0`;
mode gate `0xFFFF65EC` against bytes `0xCBBD4..0xCBBD7`; `pAf1Res 0xFFFF40C8`
band check 500/550 (not RPM); `FUN_00032AEC` copies `pAf1Res` to `0xFFFF771C`.

**Disproved:** `sClCompLoadSelector 0x33C9C` writes only `0xFFFF77D8`; it does
not force open loop.

## 4. P0132

Enable `0x9A75B = 0x01` (P0131 `0x9A75A`, P0133 `0x9A75C`, P0134 `0x9A76D`,
P0032 `0x9A761`); DTC #43 at `0x9AB54` → parameter block `0x21540`; monitor
`FUN_000213F2` = `0x213F2..0x21714`. `Front Oxygen Sensor Rich Limit
0x21C88 = 0.75` (λ0.75 = 11.025 AFR). A/F substitute chain:
`0xFFFF5C44 == 0` or `0xFFFF65F2 == 1` → `FUN_00021A18` writes lambda 1.0 to
`0xFFFF6538..0xFFFF6548`; latch `0xFFFF415C → FUN_00022EF8 → 0xFFFF65F2`.
`AE5L500L.P0132-monitor-threshold-test.bin` changes 4 bytes at `0xC33F8`
(0.25f → `-FLT_MAX`) — masks the monitor, not a fix.

## 5. Definitions and handoffs

Definition tree: `ECUFlash/.../Bases/32BITBASE.xml` (696 KB, all 41 MerpMod
tables), `Impreza WRX/AE5L500L.xml` (35,659 B), `0MerpMod/Testing/... Flash
Testing..23.11.26.21.02.xml` (3,413 B), RR ECU (704 KB), RR logger (1.58 MB),
base `logger.xml`. Install pitfalls: ECUFlash root must be `subaru standard`
(not parent / `subaru metric`); mod XML in `0MerpMod/Testing` (leading zero);
stale dated XML shadows new; Flash/Switch share CALID/address.

## 6. Unresolved at time of review

Global CL/OL gate, P0132 thresholds/debounce, runtime `sShortToFloat`,
unconfirmed logging RAM (`0xFFFF69EF`, `0xFFFF2D8E`, `0xFFFF689F`,
`0xFFFF68A1`, `0xFFFF2B3C`, `0xFFFF6835`), `0xFFFF79C4` label conflict,
CEL feature inactive because `hWgdc` stock ⇒ `EcuHacksMain()` not called.
