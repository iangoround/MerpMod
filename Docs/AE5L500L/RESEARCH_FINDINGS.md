# AE5L500L — consolidated research findings

Scope: all notes in `MerpMod`, `SD-Flash`, `ECU-Link`, `SubaruDefs`, `RomRaider`
and `tooling`, cross-checked against the stock ROM and fresh Ghidra analysis.
Each finding is labelled **Observed**, **Inferred** or **Unresolved**.

---

## 1. ROM identity and provenance

**Observed.** `SD-Flash/roms/AE5L500L.bin` is exactly 1,048,576 bytes:
SHA-256 `4fe88a9c…c82`, MD5 `5d6aa288…2e`. CALID `AE5L500L` at `0x2004`,
ECUID `8A 12 58 40 07` at `0xD97EC`. The two `ECU-Link/read_image*.bin` files carry
the same CALID but a different SHA-256 (`7628f981…82`) — treat them as ECU
readbacks, not copies of the SD-Flash stock file.

**Observed.** `SD-Flash/file_hashes.txt` records SHA-256 `3f2c6776…` for
`roms/AE5L500L.bin`; this does **not** match the file in the working tree or git
HEAD. The manifest is a stale 2026-11-20 snapshot. All addresses in this folder
were verified against the on-disk SHA-256 above.

**Inferred.** The mod CALID string lives at `0xDAE88` (ROM-hole start); ECUFlash
and RomRaider mod definitions key on that address, allowing both the stock and
mod definitions to coexist for CALID `AE5L500L`.

---

## 2. No-start root cause (critical, resolved empirically)

**Observed.** Hook isolation on the vehicle (`ECU-Link/DIAG_HOOK_ISOLATION.md`,
`SDFLASH_STILL_NOSTART.md`) produced:

| ROM variant | Hook restored to OEM | Starts? |
|---|---|---|
| AllHooksStock | all four | ✅ |
| NoMafHook (`0x4A88`) | MAF | ❌ RPM=0, injector PW=0 |
| NoResetHook (`0xFCE8`) | memory reset | ❌ |
| NoRevLim (`0x4ACB8`) | rev limit | ❌ |
| **NoCelHook (`0x7FF04`)** | **CEL** | ✅ crank PW ~11.5 ms, fires, idles |
| NoCelHook + SD mode `0x02` | CEL + SD | ✅ runs (RPM 680→1759) |

The single culprit is the CEL hook:

```
hCelSignal @ 0x7FF04 :  OEM 0xFFFFA384  ->  mod 0xFFFFB788 (= pRamVariables + 0x68)
```

`0xFFFFB788` is the mod's `CelSignal` byte in the RAM hole. Restoring the OEM
pointer makes the engine start in both MAF and SD modes. Companion pointer
`0x7FEEC` (CEL trigger at `0xFFFFA380`) was left stock — the two routines are
designed to share a struct four bytes apart, and repointing only one breaks it.

**Observed (static, this pass).** Ghidra xrefs in the stock ROM:
- `0xFFFFA384`: 4 references, all inside `FUN_0007FE38` (the CEL output driver).
- `0x7FF04` (the literal-pool slot): loaded 5 times, all inside `FUN_0007FE38`.
- `0xFFFFB788`: 0 resolved static references (it is in the "unreferenced" RAM gap).

**Inferred.** The failure mechanism is therefore *not* visible as a direct
OEM xref to the RAM-hole byte. It is consistent with an indirect/GBR-relative
access or a side effect of the pointer swap inside the CEL driver. The
**empirical** conclusion (do not repoint `hCelSignal` on this ROM) is solid; the
exact microarchitectural mechanism remains **Unresolved**.

**Change made.** `CEL_SIGNAL_HOOK_DISABLED` is now defined for AE5L500L in
`Targets/AE5L500LConfig.h` / `TargetConfig.h`, and `Metadata.c` uses it to make
the CEL patch a validated no-op (OEM pointer → OEM pointer). Enabling it again
requires pairing both CEL pointers and bench validation.

---

## 3. Engine-speed pointer bug (resolved)

**Observed.** `pEngineSpeed = 0xFFFF6648` (copied from the AE5K700V sibling) is
an RPM **delta**, not engine speed. OEM code at `0x23424` writes
`0xFFFF6648 = [0xFFFF6620] - [0xFFFF67BC]`; `0xFFFF6648` has only two direct
references in the stock image. `0xFFFF6620` has 312 references including the
stock rev limiter (`0x3B652` via pool `0x3B754`) and target boost (`0x13A04` via
pool `0x13AD8`).

**Observed.** Correcting three literal pools in the patched image
(`0xDBBDC`, `0xDBD18`, `0xDC198`; byte offsets `…DF`, `…1B`, `…9B` in some notes)
from `0xFFFF6648` to `0xFFFF6620` was required for SD airflow to compute. The
current `AE5L500L.h` / map already use `0xFFFF6620`; one harmless OEM reference
remains at `0x39C34`.

---

## 4. Fuel control / CL–OL research

### 4.1 `sPolf` (`0x36048`)

**Inferred from Ghidra decompilation** (`SD-Flash/docs/decomp/sPolf_00036048.c`,
corroborated by fresh export):
- GBR base `0xFFFF7988`; counter `0xFFFF79BE` (u16), threshold `0xFFFF79C0` (u16).
- OL branch selected when `counter >= threshold`; `MinActiveOL = 0.05` at `0xCC16C`
  zeroes small targets; POLF IAM threshold `0.35` at `0xCC168`.
- Writes `0xFFFF79EE` once at `0x362E8`, reads it once at `0x3621C`.

**Observed.** Full-ROM scan in SD-Flash found no other module accessing
`0xFFFF79EE`. **Conclusion:** it is a POLF-internal ramp flag, *not* a global
CL/OL status byte; forcing it cannot change fueling.

### 4.2 CL/OL delay and transition

- `sClOlDelayCounter` `0x362FE`, struct `0xFFFF79BC`: `+0` u16 counter, `+2` u16
  delay, `+4` condition, `+8` u8 in-progress (`0xFFFF79C4`).
- `sClOlTransition` `0x36416`, state `0xFFFF79A0`, condition bytes
  `0xFFFF79F8..0xFFFF7A02`; delay sources `0xCBC5E` (750), `0xCBC5C` (1250),
  `0xCBC5A`, `0xCBC58` (SI-DRIVE, already 0).
- `sFuelTargetCompRamp` `0x36824` rate-limits the target (constant `0xCC220`=20).
- `s42EB4` / `s44CC6` consume the delay-in-progress flag.

**Disproved hypothesis:** `sClCompLoadSelector` (`0x33C9C`) only writes the CL
target modifier `0xFFFF77D8`; it never touches CL/OL state or DTC logic.
"CL Fueling Target Compensation (Load) forces OL" is false.

### 4.3 Fuel finalisation

- Pipeline `0x31CFA → 0x31D90 → 0x3201E → 0x32088 → 0x321E0`; mode gate byte
  `0xFFFF65EC` must match bytes at `0xCBBD4..0xCBBD7`.
- `FUN_00031D90` band-checks `pAf1Res` (`0xFFFF40C8`): ≤500 → byte 1, ≤550 →
  byte 0. These are A/F-result bands, **not** RPM.
- `FUN_00032AEC` copies `pAf1Res` to `0xFFFF771C` under the same mode gate.

**Unresolved.** No read of `0xFFFF79EE`, `0xFFFF79BE` or `0xFFFF79C0` exists in
the `0x31xxx`/`0x32xxx` pipeline. The true global CL/OL gate that actually stops
closed-loop correction has not been located. `0xFFFF5C44` is a candidate fuel
status byte (read by `0x21A18` and OBD routines) but no writer was found.

---

## 5. P0132 / front-O2 diagnosis

**Observed** (`SD-Flash/docs/P0132_CL_OL_ANALYSIS.md`, `ECU-Link/DIAGNOSTIC_TOOLING.md`):
- P0132 enable byte `0x9A75B = 0x01`; DTC entry #43 at `0x9AB54` points to
  parameter block `0x21540` consumed inside `sFrontO2Monitor` (`0x213F2..0x21714`).
- Freeze frame matches t=11.81 min of the 20-minute log exactly, at the moment
  A/F froze at 14.70 (lambda 1.0000).
- A/F substitute chain: `0xFFFF5C44 == 0` OR `0xFFFF65F2 == 1` →
  `FUN_00021A18` writes lambda 1.0 into `0xFFFF6538..0xFFFF6548`; latch
  `0xFFFF415C → FUN_00022EF8 → 0xFFFF65F2`.
- `Front Oxygen Sensor Rich Limit` `0x21C88` = float `0.75` = λ0.75 = 11.025 AFR.
  A WOT pull hit 11.03 AFR, which is below the Denso 234-9108's published ~12:1
  lower measurement limit. **Inferred:** sensor saturation plausibly trips P0132.

**Observed.** `AE5L500L.P0132-monitor-threshold-test.bin` changes 4 bytes at
`0xC33F8` from `0.25f` to `-FLT_MAX`; this masks the monitor and is explicitly
a diagnostic, not a fix.

**Unresolved.** Exact voltage/time thresholds and debounce inside
`0x213F2..0x21714`; Ghidra does not split that body. Manual SH-4 disassembly
(with `CS_MODE_SHFPU`) is the next step.

---

## 6. Scanning / logging application status

**Observed** (`ECU-Link/RAM_ADDRESS_SCAN.md`, `README.md`, `DIAGNOSTIC_TOOLING.md`):
- ECU is CAN-based; Tactrix OpenPort 2.0 via J2534, ISO15765 500 kbit/s,
  request `0x7E0` / reply `0x7E8`; SSM `A8 <3-byte address>` → `E8` reply.
- 674 candidate addresses (427 RAM, 247 SSM): **247 responsive, all SSM;
  0 RAM**. Direct-memory logging of the CL/OL candidate addresses is therefore
  blocked on this ECU/kernel with the current tools; SAE Mode 01 PID 03 fuel
  status is the only working CL/OL indicator.
- Validated channels include RPM `0x0E/0x0F`, load `0x07`, MAF `0x13/0x14`,
  MAP `0x0D`, trims `0x09/0x0A`, front A/F AFR `0x46`, current `0x42`,
  injector PW `0x20/0x21`, knock `0x22` (`0xFF` sentinel = no data).
- Innovate LC-1/LM-1 wideband decoder (`lc1_wb.py`, ISP 19200 8N1, null-modem)
  is source-complete and selftested; a real AFR signal is available there.
- GUI/CSV schema is 79 columns; `ssm_can_stream.ps1 -Fields ...` and `-Extra`
  support field selection and experimental addresses.

**Inferred for our build:** 10 experimental OEM RAM channels were added as
pointer defines in the target header and as opt-in `DEFINERAM` entries
(`DIAGNOSTIC_LOGGING=1`). They are for **definition/ROM-level instrumentation**;
do not assume they are loggable over SSM until an A8 path is proven.

---

## 7. Definition-file hazards

**Observed** (`SD-Flash/docs/FLASH_REBUILD_HANDOFF.md`, `ECU-Link/def_compatibility.md`,
`tooling/handoff`):
- ECUFlash must point at `…/subaru standard` (not its parent, not `subaru metric`);
  otherwise the wrong `Bases/32BITBASE.xml` hides all MerpMod tables.
- Mod definitions go in `0MerpMod/Testing` (leading zero). Stale dated XML there
  shadows newer definitions until removed.
- Flash and Switch share CALID `AE5L500L` and mod `internalidaddress=DAE88`;
  RomRaider can select the wrong definition (VE addresses `DB140`/`DB080`
  instead of `DB158`/`DB098`). Keep only the intended definition installed.
- Some RR tables declare `endian="little"` while the ROM data is big-endian.
- The current Flash mod definition is `…23.11.26.21.02`; older Switch/P0132
  definitions exist only in git history.

**Action taken:** the current SD-Flash definition tree (12 files) was copied to
`MerpMod/Definitions/` and verified byte-identical in
`validation/definitions_manifest.txt`.

---

## 8. Documentation conflicts noticed (do not trust blindly)

- `ECU-Link/README.md` still says the car is back on stock and the only modded
  ROM does not start; newer `SDFLASH_STILL_NOSTART.md` / `DIAGNOSTIC_TOOLING.md`
  show a running SD-mode ROM. Treat the README header as stale.
- `ECU-Link/DIAG_NO_REVLIM.md` lists `hMafCalc=0x000DBA28` and
  `hCelSignal=0xFFFFB74C`; other notes and the ROMs agree on `0x000DBA78` and
  `0xFFFFB788`. Verify against ROM bytes (our table uses verified values).
- `REVLIM_POINTER_FINDING.md` gives literal byte offsets `…DF/…1B/…9B`;
  `SDFlash_rebuild_handoff.md` gives word offsets `…DC/…18/…98`. Both describe
  the same three slots; our validator reads the slot values directly.
- `tooling/README.md`: scripts are one-off with hard-coded `C:\Dev` paths;
  most require Windows/HEW/SharpTune and cannot run on this host.

---

## 9. Open questions (explicitly not claimed)

1. What exactly makes `0xFFFFB788` unsafe in the CEL driver (indirect RAM access)?
2. The global CL/OL gate byte that controls closed-loop fuel correction.
3. P0132 threshold/debounce constants inside `sFrontO2Monitor`.
4. Runtime validity of `sShortToFloat = 0xBEA6C` (TGV input scaling).
5. Unconfirmed RAM defines: `pDefogFlags 0xFFFF69EF`, `pSSMResetByte 0xFFFF2D8E`,
   `pFbkc1 0xFFFF689F`, `pIam1 0xFFFF68A1`, `pIam4 0xFFFF2B3C`,
   `pCurrentGear 0xFFFF6835` (0 direct xrefs; logging/definitions only).
6. `0xFFFF79C4` label conflict: MerpMod `pWgdc4` vs OEM delay-in-progress flag.
7. Whether the scratch/paired CEL variants (`0xFFFFB800`, `0xFFFFB900`,
   `0xFFFFB7FC`) are safe: **not vehicle-tested**, and `EcuHacksMain()` is not
   called with `hWgdc` stock, so `CelFlash()` is not actually active in them.
8. Vehicle validation of any patched ROM built from this tree (no bench/vehicle
   access on this host).
