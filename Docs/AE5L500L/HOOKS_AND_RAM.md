# AE5L500L — hooks, literal pools and RAM safety

All "OEM value" columns below were read directly from the literal-pool slot in
`SD-Flash/roms/AE5L500L.bin` by `tools/verify_ae5l_map.py`
(result: `validation/map_validation.txt`, **PASS, 0 issues**).

MerpMod patches 4-byte pointers stored in literal pools, not code bytes at the
routine entry. That is why a "hook address" such as `0x4A88` contains
`0x000BE830` rather than an opcode.

## 1. Hook slots

| Hook | Slot | OEM value → target | Feature | Safety on AE5L500L |
|---|---|---|---|---|
| `hMafCalc` | `0x4A88` | `0x000BE830` → `ComputeMassAirFlow` (Flash `0xDBA78`) | SD / MAF blend | Vehicle-tested with `pEngineSpeed` fix; required for SD |
| `hRevLimDelete` | `0x4ACB8` | `0x0003B644` → `RevLimHook` (Flash `0xDC6D4`) | Rev limit | Individual isolation ruled it out as the no-start cause |
| `hMemoryReset` | `0xFCE8` | `0x00010290` → `Initializer` | RAM init | Isolation ruled out |
| `hCelSignal` | `0x7FF04` | `0xFFFFA384` → `0xFFFFB788` | CEL flashing | **UNSAFE — crank/no-start. Now disabled by default in source** |
| `0x7FEEC` (paired CEL trigger) | `0x7FEEC` | `0xFFFFA380` (keep stock) | CEL flashing | Must be repointed as a pair with `0x7FF04` if ever enabled |
| `hMemoryResetLimit` | `0x11CE8` | `0xFFFFBF9F` → `pRamHoleStart-1` | RAM persistence | Verified; RAM hole preserved |
| `hWgdc` | `0x4A574` | `0x0001383C` → `WGDCHack` | "main" periodic call | Stock in working Flash build; `BOOST_HACKS=0` |
| `hPolf` | `0x4ACDC` | `0x00036048` → `POLFHack` | POLF | Stock in working Flash build; `POLF_HACKS=0` |
| `hBaseTiming` | `0x4AD9C` | `0x00040026` → `TimingHack` | Timing | Stock in working Flash build |
| `hTableTargetBoost` | `0x13AEC` | `0x000AA9B0` → descriptor | Boost | Baseline verified |
| `hPullTargetBoost` | `0x13AF0` | `0x000BE8E4` → `sPull3DFloat` | Boost | Baseline verified |
| `hTableWgdcInitial` | `0x13FD0` | `0x000AA994` → descriptor | WGDC | Baseline verified |
| `hPullWgdc` | `0x13FD4` | `0x000BE8E4` → `sPull3DFloat` | WGDC | Baseline verified |
| `hTableWgdcMax` | `0x13FF0` | `0x000AA978` → descriptor | WGDC | Baseline verified |
| `hInjectorScaling` | `0x3038C` | `0x000CBE08` → injector float | Injector | Baseline verified |
| `hTableBaseTiming` | `0x40334` | `0x000AE2DC` → descriptor | Timing | Baseline verified |
| `hPull3DTiming` | `0x40338` | `0x000BE8E4` → `sPull3DFloat` | Timing | Baseline verified |
| `hTablePolfKcaAlt/Lo/Hi` | `0x36298` / `0x362B0` / `0x362B4` | `0xAD634` / `0xAD688` / `0xAD6A4` | POLF | Baseline verified (Switch build) |

`hWgdc`, `hPolf` and `hBaseTiming` live in the OEM function-pointer vector table
around `0x4AC90..0x4ADC0` (the "large subroutine vector jump table" of
`README_PORTING.md`).

## 2. CEL hook — why it is disabled

`MerpMod/RamVariables.h` places `CelSignal` at struct offset `+0x68`:
`pRamHoleStart 0xFFFFB720 + 0x68 = 0xFFFFB788`. The original patch in
`Metadata.c` replaces `pCelSignalOem (0xFFFFA384)` with that address:

```c
address: hCelSignal,
oldval:  (int)pCelSignalOem,
newval:  (int)&(pRamVariables->CelSignal),
```

On AE5L500L this makes the engine crank with injector PW = 0. Hook isolation
proved that restoring `0xFFFFA384` alone fixes starting. Static Ghidra analysis
shows zero *direct* references to `0xFFFFB788`, so the failure mechanism is
likely indirect (GBR-relative) or a side effect of the CEL driver's shared
state — **not proven**.

**Implemented guard:**

```c
// Targets/AE5L500LConfig.h
#define CEL_SIGNAL_HOOK_DISABLED 1
```

`Metadata.c` uses `CEL_SIGNAL_HOOK_TARGET` and, with the guard set, emits
`oldval == newval` — a validated no-op patch. The physical CEL lamp then stays
under OEM control; `CelFlash()` bookkeeping still runs but does not drive it.

To re-enable: remove the guard, repoint **both** `0x7FF04` and `0x7FEEC` as a
4-byte-separated pair into unused RAM, and validate on a bench ECU first. The
existing scratch variants are unvalidated:

| ROM | `0x7FF04` | `0x7FEEC` | Status |
|---|---|---|---|
| `CELscratch_A` | `0xFFFFB800` | stock `0xFFFFA380` | not vehicle-tested |
| `CELscratch_B` | `0xFFFFB900` | stock `0xFFFFA380` | not vehicle-tested |
| `CELpair` | `0xFFFFB800` | `0xFFFFB7FC` | pairs the 4-byte relationship, not tested |

`validation/patched_rom_audit.txt` flags all three as **REVIEW**.

## 3. RAM hole

- Ghidra's largest unreferenced RAM gap: `0xFFFFB719..0xFFFFBF90` (0x877 bytes).
- MerpMod reserves `0xFFFFB720..0xFFFFBF70`, 4-byte aligned and fully inside the gap.
- `pRamVariables` ends around `0xFFFFB798`; `MafMode` is at `+0x0D` (`0xFFFFB72D`),
  `MafFromSpeedDensity` `+0x14` (`0xFFFFB734`), `MafFromSensor` `+0x18`
  (`0xFFFFB738`), `CelSignal` `+0x68` (`0xFFFFB788`).
- With RAM persistence enabled, `hMemoryResetLimit` is lowered to
  `pRamHoleStart-1` so the reset loop cannot clear the mod variables.
- ⚠️ "Unreferenced" is static: Ghidra cannot prove no indirect/GBR access. Every
  RAM variable must be checked at each test stage.

## 4. Conflicting labels to watch

- `0xFFFF79C4`: MerpMod `pWgdc4` vs OEM CL/OL delay-in-progress byte.
- `0xFFFF6648`: RPM delta, not engine speed (correct pointer is `0xFFFF6620`).
- `0xFFFF79EE`: POLF-internal ramp flag, not a global CL/OL status byte.
- Switch bitmasks are all `0x01` (individual bytes, not bitfields); `BrakeBitMask`
  was corrected from the sibling value `0x80`.

## 5. Build-mode byte

`0xDB070`: `0x01` = MAF sensor, `0x02` = speed density, `0x03` = blend, `0xFF` =
stock-like. All hacks are off by default in the generated tables, so a freshly
built ROM still runs on OEM MAF logic; the mod tables are **placeholders, not a
base map** (0% WGDC, flat boost/timing/KCA → dangerous if enabled as-is).
