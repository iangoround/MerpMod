# AE5L500L — OEM codebase map

Derived from a clean Ghidra 12.2 import of the stock ROM
(`4fe88a9c…c82`), language `SuperH4:BE:32:default`, loader base `0x0`,
uninitialized RAM block `0xFFFF0000..0xFFFFFFFF`. Raw exports are in `ghidra/`;
the readable 4,035-row table is [FUNCTION_INDEX.md](FUNCTION_INDEX.md).

## 1. Memory layout

| Region | Address | Size / note |
|---|---|---|
| ROM | `0x00000000..0x000FFFFF` | 1,048,576 bytes, big-endian SH-4 |
| CALID | `0x2004` | `AE5L500L` |
| ECUID | `0xD97EC` | `8A 12 58 40 07` |
| Calibration tables/descriptors | `0x10000..0xD97FF` | ~345 named tables/axes from `AE5L500L.xml` |
| ROM hole | `0xDAE88..0xF8900` | 0x1DA78 bytes, all `0xFF` in OEM |
| Checksum word | `0xFFB88` | routinely stale after patching; accept ECUFlash correction |
| Reset vector | `0xFFFFF0` | byte-identical in validated patched images |
| RAM (modelled) | `0xFFFF0000..0xFFFFFFFF` | 64 KB; uninitialized in Ghidra |
| MerpMod RAM hole | `0xFFFFB720..0xFFFFBF70` | `pRamVariables` ends ~`0xFFFFB798` |
| Largest unreferenced RAM gap | `0xFFFFB719..0xFFFFBF90` | Ghidra, 0x877 bytes |

## 2. Function map summary

**Observed:** 4,035 functions; 8,610 static call edges; 180,095 references.
35 functions have analyst/target-map names; 4,000 remain auto-named but are
fully address-mapped. Four body-range overlaps were detected (small helper
functions at `0x3944`, `0xF542`, `0x11254`, `0x1126C`) — normal Ghidra
boundary artifacts, listed in `FUNCTION_INDEX.md`.

Coarse address buckets (counts from `functions_full.tsv`):

| Region | Meaning | Notes |
|---|---|---|
| `0x00000–0x0FFFF` | Reset vectors, boot | entry vectors, memory reset |
| `0x10000–0x1FFFF` | CALID area, periodic task setup | WGDC `0x1383C`, hook vector table near `0x4AC90` |
| `0x20000–0x2FFFF` | Sensor acquisition, SSM dispatch | front-O2 monitor `0x213F2`, fuel-status substitute `0x21A18`, SSM MAF consumer `0x203B8` |
| `0x30000–0x3FFFF` | Fuel control, POLF, rev limiter | `sPolf 0x36048`, delay `0x362FE`, transition `0x36416`, ramp `0x36824`, rev limit `0x3B644..0x3D2D8` |
| `0x40000–0x4FFFF` | MAF / WGDC / timing core and hook pointers | `sMafCalc 0x4A2C`, `sBaseTiming 0x40026`, pull helpers `0xBE8xx` |
| `0x50000–0xBFFFF` | OEM application code | remaining ~3,000 functions, mostly `FUN_*` |
| `0xC0000–0xD97FF` | Calibration tables and descriptors | VE/boost/timing/POLF tables, DTC enable bytes |
| `0xDAE88–0xF8FFF` | ROM hole | MerpMod code when patched |
| `0xF9000–0xFFFFF` | Tail tables, checksum, reset vector | — |

## 3. Key routines (evidence-backed names)

| Address | Name | Bytes | Callers | Role / evidence |
|---|---|---:|---:|---|
| `0x1383C` | `sWgdc` | 250 | 0¹ | WGDC routine; slot `0x4A574` holds it; "main" periodic hook candidate |
| `0x13D58` | `sWgdc0` | 1012 | 1 | Secondary routine (earlier mis-identified as `sWgdc`) |
| `0x21A18` | `sFuelStatusSubstitute` | 296 | 0¹ | λ=1.0 substitute when `0xFFFF5C44==0` or `0xFFFF65F2==1` |
| `0x213F2` | `sFrontO2Monitor` | 802 | 1 | P0132 monitor body `0x213F2..0x21714` (not split) |
| `0x31CFA` | `sFuelFinalizeRoot` | 102 | 0¹ | Fuel pipeline root; mode gate `0xFFFF65EC` |
| `0x31D90` | `sAf1ResBandCheck` | 302 | 1 | `pAf1Res` 500/550 band check |
| `0x321E0` | `sFuelCombiner_321E0` | 1496 | 1 | Large combiner using `sOutsideBand` |
| `0x332E0` | `sPeriodicTask_332E0` | 114 | 0¹ | Calls CL compensation helpers |
| `0x33C9C` | `sClCompLoadSelector` | 92 | 1 | Writes only `0xFFFF77D8` |
| `0x36048` | `sPolf` | 560 | 0¹ | Primary OL fueling decision, GBR `0xFFFF7988` |
| `0x362FE` | `sClOlDelayCounter` | 280 | 0¹ | CL/OL delay struct `0xFFFF79BC` |
| `0x36416` | `sClOlTransition` | 764 | 1 | Condition flags, delay source selection |
| `0x36824` | `sFuelTargetCompRamp` | 282 | 1 | Fuel target rate limit |
| `0x3B644` | `sRevLimStart` | 226 | 0¹ | Stock rev limiter; hook `0x4ACB8` |
| `0x3D2D8` | `sRevLimEnd` | 350 | 17 | Rev-limit delete / tail-call target |
| `0x40026` | `sBaseTiming` | 430 | 0¹ | Base timing; hook `0x4AD9C` |
| `0x42EB4` | `s42EB4` | 70 | 0¹ | Delay/learning accumulator gated by `0xFFFF79C4` |
| `0x44CC6` | `s44CC6` | 40 | 0¹ | Counter driven by delay-in-progress flag |
| `0x7FD9A` | `sCelTrigger` | 106 | 1 | CEL output trigger; slot `0x7FF04` |
| `0xBE554` | `sBE554` | 20 | 383 | Counter helper |
| `0xBE608` | `sOutsideBand` | 30 | 103 | Float outside-band helper |
| `0xBE830` | `sPull2DFloat` | 46 | 261 | 2D float interpolation |
| `0xBE8AC` | `sPull3DFloatAlt` | 24 | 39 | Delay-counter 3D pull |
| `0xBE8E4` | `sPull3DFloat` | 48 | 105 | 3D float interpolation |
| `0xBE960` | `sMaxFloat` | 16 | 165 | Float max helper |
| `0xBEA6C` | `sShortToFloat` | 38 | 8 | Best candidate for TGV scaling (unvalidated) |

¹ Zero *static* callers means the routine is reached through a literal-pool
function pointer (a MerpMod hook slot or OEM vector table), not that it is unused.
See `ghidra/xrefs_all.tsv` for the exact DATA/COMPUTED_CALL references.

Raw decompilations for 34 of these are in `ghidra/decomp_*.c`; the curated
list of decompile targets is `tools/decomp_targets.txt`.

## 4. RAM / calibration map

### 4.1 Engine parameters (target header, verified where noted)

| Symbol | Address | Type | Evidence |
|---|---|---|---|
| `pEngineSpeed` | `0xFFFF6620` | float | 312 Ghidra refs; rev limit and target boost use it |
| `pVehicleSpeed` | `0xFFFF6624` | float | 6 refs |
| `pCoolantTemp` | `0xFFFF4144` | float | 35 refs |
| `pIntakeAirTemp` | `0xFFFF4128` | float | 14 refs |
| `pManifoldAbsolutePressure` | `0xFFFF42FC` | float | 24 refs |
| `pMassAirFlow` | `0xFFFF40B4` | float | 3 refs |
| `pMafSensorVoltage` | `0xFFFF4042` | u16 | 7 refs; 13107.2 counts/V |
| `pEngineLoad` | `0xFFFF63FC` | float | 8 refs |
| `pReqTorque` | `0xFFFF854C` | float | 12 refs |
| `pThrottlePlate` | `0xFFFF62E4` | float | 7 refs |
| `pWgdc4` | `0xFFFF79C4` | float | ⚠ conflicts with OEM delay-in-progress byte |
| `pKcaIam` | `0xFFFF8250` | float | 3 refs |
| `pAf1Res` | `0xFFFF40C8` | float | 37 refs |

### 4.2 Flags / switches

| Symbol | Address | Note |
|---|---|---|
| `pResumeFlags` / `pCoastFlags` / `pBrakeFlags` | `0xFFFF5FCB` / `0xCA` / `0xCC` | individual 0/1 bytes, not bitfields; bitmasks all `0x01` |
| `pClutchFlags` | `0xFFFF65F4` | 5 refs; compared to 1 |
| `pTestModeFlags` | `0xFFFF69EC` | 68 refs |
| `pFlagsRevLim` | `0xFFFF7CB4` | bit 0 = fuel cut; 11 refs |
| `pCelSignalOem` | `0xFFFFA384` | CEL driver byte; 4 refs in `FUN_0007FE38` |
| `pDefogFlags` / `pSSMResetByte` | `0xFFFF69EF` / `0xFFFF2D8E` | **0 direct xrefs**, sibling-derived; unconfirmed |
| `pFbkc1` / `pIam1` / `pIam4` / `pCurrentGear` | `0xFFFF689F` / `0x68A1` / `0x2B3C` / `0x6835` | 0 direct xrefs; logging only |

### 4.3 Calibration / diagnostics

| Address | Value | Meaning |
|---|---|---|
| `0xCBE08` | `0x4599A000` = 4916.0 | Injector flow scaling (~550.67 cc); 565 cc ROM uses `0x45958D21` |
| `0x21C88` | float `0.75` | Front-O2 rich limit = λ0.75 = 11.025 AFR |
| `0x9A75B` | `0x01` | P0132 enable (P0131 `0x9A75A`, P0133 `0x9A75C`, P0134 `0x9A76D`) |
| `0x21540` | block | P0132 monitor parameters (constants `0xC33EC..0xC3418`) |
| `0xCBC5E` / `0xCBC5C` | u16 750 / 1250 | Main / alternate CL→OL delay |
| `0xCC168` / `0xCC16C` | float 0.35 / 0.05 | POLF IAM threshold / Minimum Active OL enrichment |
| `0xDB070` | `0x01/0x02/0x03` | MerpMod MAF mode: sensor / SD / blend |
| `0xDB080` / `0xDB0E0` / `0xDB140` | 24×24×u16 | VE table MAP axis / RPM axis / data (×0.0000457763672) |
| `0xFFB88` | word | ROM checksum, must be corrected after patching |

## 5. Diagnostic/logging channels available to applications

Working today (SSM A8 over CAN): the 247 addresses catalogued in
`ECU-Link/RAM_ADDRESS_SCAN.md`, including RPM, load, MAF, MAP, A/F correction
and learn, front A/F AFR/current, injector PW, coolant/IAT, TPS, battery, knock,
roughness and switch bytes. Wideband AFR is available separately from LC-1 ISP.

Experimental, opt-in in this repo (`DIAGNOSTIC_LOGGING=1`): `0xFFFF5C44`,
`0xFFFF65F2`, `0xFFFF415C`, `0xFFFF79BC/BE/C0/C4`, `0xFFFF79EE`, `0xFFFF6538`,
`0xFFFF6350`. These are emitted as logger definitions only; **direct RAM reads
returned no data** in the SSM scan, so vehicle logging of them is unproven.
