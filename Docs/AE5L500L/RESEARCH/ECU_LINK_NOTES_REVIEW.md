# ECU-Link repository — full notes review (research record)

Read all 25 root markdown files plus subdirectory inventories in
`~/Documents/GitHub/ECU-Link` (2026-11-28). Conclusions are synthesised in
[../RESEARCH_FINDINGS.md](../RESEARCH_FINDINGS.md).

## Files read

`README.md`, `RAM_ADDRESS_SCAN.md`, `DIAGNOSTIC_TOOLING.md`,
`REVLIM_POINTER_FINDING.md`, `CEL_HOOK_FIX_PLAN.md`, `DIAG_HOOK_ISOLATION.md`,
`DIAG_NO_REVLIM.md`, `SDFLASH_STILL_NOSTART.md`, `LAPTOP_TEST_HANDOFF.md`,
`FLASH_REBUILD_HANDOFF.md`, `SDFlash_rebuild_handoff.md`, `maf_debug_report.md`,
`def_compatibility.md`, `FIELD_SELECTION.md`, `CL_OL_TARGET_AFR_NOTES.md`,
`WIDEBAND_LC1.md`, `SWITCH_WBO2_RISK_REVIEW.md`, `SD_TUNING_TODO.md`,
`MEGASQUIRT_VE_BASELINE.md`, `MS_VE_SMOOTHED.md`, `VE_FROM_MAF.md`,
`VE_TABLE_RESULT.md`, `VE_CARBERY_CANDIDATE.md`, `VE_CANDIDATE_COMPARISON.md`,
`VE_FLASH_HANDOFF.md`.

## 1. ROM provenance

- Stock: `AE5L500L.bin`, ECUID `8A12584007`, CALID `AE5L500L`,
  SHA-256 `3f2c6776…` in the docs (current on-disk file is `4fe88a9c…`).
- First flashed SD image: ECUID `A540E1E0C1`, SHA `51ab5920…`, `0xDB070=0x01`.
- pEngineSpeedFix: ECUID `9D9B2CA631`, MODID `AE5L500L.MeRpMoD.Flash.Testing..23.11.26.21.02`,
  SHA `885b196f…`.
- Working SD ROM: `...NoCelHook.SD.Mode.bin`, mode `0x02`, starts and runs.
- Switch-WBo2: ECUID `FCDE5D596C`, never vehicle-tested.

> "The modded ROMs in `C:\Dev\patched\AE5L500L_MerpMod_Bundle\` are very early
> alpha builds that were never flashed or tested to run a vehicle… reference only."

## 2. Hooks / RAM / calibration

- `sMafCalc 0x4A2C` reads raw MAF `0xFFFF4042`, scales by 1/13107.2, calls
  pointer at `0x4A88`; `sPull2DFloat 0xBE830` has 228 OEM call sites,
  `sPull3DFloat 0xBE8E4` 94, alternative `0xBE8C4` unrelated.
- `ComputeMassAirFlow`: Flash `0xDBA78`, Switch `0xE30D4`; mode at `+0x13`.
- Hooks: `0x4ACB8 → 0xDC6D4 (RevLimHook) → RevLimCode 0xDBEC4 → 0x3D2D8`;
  `0xFCE8 → 0xDC26C`; `0x7FF04 → 0xFFFFB788` (bad CEL target).
- `0xFFFF6620` is real engine speed; `0xFFFF6648 = [0xFFFF6620]-[0xFFFF67BC]`
  is an RPM delta from AE5K700V sibling header. Stock rev limiter uses
  `0xFFFF6620` via pool `0x3B754`; target boost via `0x13AD8`.
- RAM: `0xFFFFB72D` MafMode, `0xFFFFB734` SD MAF, `0xFFFFB738` sensor MAF,
  `0xFFFFB788` bad CEL byte (`pRamVariables+104`), `0xFFFFA380/0xFFFFA384`
  stock CEL pair. `0x39C34` is the one harmless OEM `0xFFFF6648` reference.
- Calibration: DTC-disable bytes `0x9A74D`, `0x9A79B–0x9A7A1`, `0x9A7A3`,
  `0x9A7A7–0x9A7AC`; P0132 enable `0x9A75B`; `0x21C88 = 0.75` λ clamp;
  MAF scaling `0xD8C98` big-endian despite little-endian definition;
  injector `0xCBE08`; checksum `0xFFB88`; VE `0xDB080/0xDB0E0/0xDB140`.

## 3. No-start isolation (decisive)

| Variant | Restored hook | Starts |
|---|---|---|
| AllHooksStock | all | ✅ |
| NoMafHook `0x4A88` | MAF | ❌ RPM=0/PW=0 |
| NoResetHook `0xFCE8` | reset | ❌ |
| NoRevLim `0x4ACB8` | rev limit | ❌ |
| **NoCelHook `0x7FF04`** | CEL | ✅ PW 11.52 ms, fires |
| NoCelHook + SD `0x02` | CEL + SD | ✅ runs |

> "Root cause: the CEL signal hook (`hCelSignal @ 0x7FF04 -> 0xFFFFB788`)
> aliased a fuel/crank-sync RAM flag… With that hook restored to stock, the
> engine starts and runs — in both MAF and SD modes."

Note: `hWgdc` stock ⇒ `EcuHacksMain()` never called ⇒ `CelFlash()` not active
in scratch/pair variants.

## 4. CL/OL and P0132 (vehicle-log side)

- `FUN_00021A18` substitutes λ1.0 when `0xFFFF5C44 == 0` or `0xFFFF65F2 == 1`.
- `sClCompLoadSelector 0x33C9C` only writes `0xFFFF77D8`.
- `0xFFFF79EE` is POLF-internal, not a global CL/OL flag; `0xFFA611` belongs to
  a different ECU (2010 STi) — unvalidated here.
- Freeze frame (2485 rpm, 21.18% load, 60.89 mph, AFR 14.70, fuel status 1)
  matches t=11.81 min of `drive_20min_565cc.csv` exactly. WOT pull hit 11.03
  AFR = the λ0.75 clamp, below Denso 234-9108's ~12:1 lower limit — plausible
  P0132 trigger. Exact thresholds inside `0x21540` unresolved.
- Recommended live channels: `0xFFFF5C44`, `0xFFFF65F2`, `0xFFFF415C`,
  `0xFFFF79BC`, `0xFFFF79C4`, `0xFFFF6538`, `0xFFFF6350`.

## 5. Scanner / logger requirements

- CAN ECU, Tactrix OpenPort 2.0 via J2534, 32-bit PowerShell, ISO15765
  500 kbit/s, request `0x7E0` / reply `0x7E8`, SSM `A8 <3-byte address>`.
- No ISO-TP PCI byte from caller; 4-byte CAN-ID flow-control filter.
- 674 candidate addresses (427 RAM, 247 SSM): 247 responsive, **0 RAM**.
- Valid channels: RPM `0x0E/0x0F`, load `0x07`, MAF `0x13/0x14`, MAP `0x0D`,
  trims `0x09/0x0A`, A/F AFR `0x46`, current `0x42`, PW `0x20/0x21`,
  coolant `0x08`, IAT `0x12`, TPS `0x15`, battery `0x1C`, knock `0x22`.
- GUI CSV schema 79 columns; LC-1 ISP wideband 19200 8N1 null-modem;
  `lc1_wb.py --selftest` verified. `run_tests.py`: 45 tests, 43 pass
  (2 pre-existing failures).

## 6. Open items

Validate CL/OL candidates via `probe_fuel_status.py` (needs ECUFlash closed);
wideband tuning loop; heat-soak flag; MIL/DTC logging; load in g/rev;
P0132 thresholds; permanent CEL fix in source; `0xFFFF6620` live verification;
VE candidates remain unvalidated.
