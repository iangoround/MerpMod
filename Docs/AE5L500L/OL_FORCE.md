# Force Open Loop — implementation and verification (2026-12-10)

Implements `hew/TODO.md` (SD-Flash) short-term item 2: *"Add switch to force
open loop for tuning"*. A calibration flag in the ROM editor puts the ECU into
full-time open loop fueling without setting DTCs.

Flag: **"Force Open Loop"** (`ForceOpenLoopFlag`, uint8, 0 = stock / 1 = full-time OL),
exposed in the EcuFlash and RomRaider mod definitions under
*MerpMod Fueling* / *MerpMod - Control Panel*. Default 0 — a freshly built ROM
behaves exactly like the previous Flash build until the flag is set.

## Mechanism (verified against the stock ROM with Ghidra + Capstone)

The OEM CL/OL state machine decides open vs closed loop fueling. The relevant
pieces, all verified by decompilation/xref this pass:

| Piece | Address | Role |
|---|---|---|
| `sPolf` | `0x36048` | POLF/fuel-target calculation. Takes the **open-loop branch** when `counter (0xFFFF79BE) >= threshold (0xFFFF79C0)`; otherwise the target is forced to 0 (closed-loop path). |
| sPolf call site | `0x4AAB4` | `mov.l 0x4acdc,r2 / jsr @r2` — the **only** reader of vector slot `0x4ACDC`, the only reference to `sPolf` in the ROM. |
| `sClOlTransition` | `0x36416` | Selects the CL-to-OL delay and writes it to `state+0x20` = `0xFFFF79C0` (the threshold). Delay selection reads four calibration u16 values **through literal pointers**: `[0x367F4]→0xCBC58` (SI-DRIVE, stock 0), `[0x367F8]→0xCBC5E` (main, stock 750), `[0x367FC]→0xCBC5C` (alternate, stock 1250), `[0x369EC]→0xCBC5A` (alt 2, stock 1250). When its own force conditions hit (high load/RPM/EGT/etc., including the counter thresholds at `0xCBC56`/`0xCBC60`) it stores **0** instead (`0x36806: mov #0,r0`). |
| `sClOlDelayCounter` | `0x362FE` | When the delay/threshold is 0 it forces `counter = 0xFFFF` (sentinel) and the delay-in-progress byte `0xFFFF79C4` stays 0. |

So "delay selected = 0" is the ECU's own *force open loop* state: threshold 0,
counter sentinel `0xFFFF`, in-progress 0, `sPolf` always on its OL branch.
The ECU reaches this state naturally under high load, high RPM, EGT events,
etc. — forcing it through the delay inputs produces **the same consistent
state everywhere**, for every consumer (`sPolf`, `FUN_000343AA` in the periodic
task, the `0xFFFF79C4` consumers `s42EB4`/`s44CC6`/`sWgdc0`, diagnostics).

### Why a flag needs code at all

The delay values are ROM calibration bytes; the editor cannot express "switch"
behavior over them (and `counterthreshold1` scalings floor at 1, so even
hand-editing to 0 in some editors is awkward). The flag is a ROM constant the
MOD code reads every cycle; the four literal pointers are repointed at RAM
shadow words that the MOD keeps equal to the OEM calibration values (flag off)
or zero (flag on).

### Patches (all `OpReplace4Bytes`, baseline-validated)

| Slot | OEM value | New value |
|---|---|---|
| `0x4ACDC` (sPolf vector) | `0x00036048` | `OlForcePolfHook` (ROM hole) |
| `0x367F4` (SI-DRIVE delay ptr) | `0x000CBC58` | `&pRamVariables->OlDelayShadowSidrive` |
| `0x367F8` (main delay ptr) | `0x000CBC5E` | `&pRamVariables->OlDelayShadowMain` |
| `0x367FC` (alt delay ptr) | `0x000CBC5C` | `&pRamVariables->OlDelayShadowAlt` |
| `0x369EC` (alt2 delay ptr) | `0x000CBC5A` | `&pRamVariables->OlDelayShadowAlt2` |

Shadow words live in the RamVariables struct (RAM hole, after `celunused`,
before `RamHoleSpace` — no existing offsets move; `CelSignal` stays `+0x68`).
`OlForceUpdateShadow()` runs from `PopulateRamVariables()` (boot) and from
`OlForcePolfHook()` (every POLF cycle, immediately before the original sPolf
is called through `OlPolfHooked`). The hook does nothing else — no
`EcuHacksMain()`, no CEL bookkeeping, no POLF table changes.

### Flag behavior

- `ForceOpenLoopFlag = 0`: shadow words track `0xCBC58/5A/5C/5E` every cycle →
  `sClOlTransition` selects exactly the stock delay → **behavior identical to
  the previous Flash build** (verified: shadow = stock values; the only ROM
  bytes touched are the five pointer slots above + the hook code).
- `ForceOpenLoopFlag = 1`: shadows are zero → delay always 0 → threshold 0 →
  counter `0xFFFF` → `sPolf` OL branch every cycle → **full-time open loop**.
  Fueling = base (VE/MAF) + whatever the stock *Primary Open Loop Fueling*
  tables command at each operating point; closed-loop trims stop correcting.

## DTC analysis (why this should not set codes)

- The forced state is the ECU's **own** force-OL state (the same one its high
  load/RPM force conditions produce), not a spoofed sensor or an inconsistent
  hybrid state. Every consumer of the CL/OL state sees a coherent "OL" picture.
- The front-O2 monitors keep seeing the real sensor signal — nothing about
  fueling mode changes what the O2 hardware reports. (The 2026-11 P0132 was a
  **failed sensor**, per the vehicle log; unrelated to fueling mode.)
- `0xFFFF5C44` (A/F-signal-in-band flag written by `FUN_00012928`) is *not*
  touched; with a healthy sensor it stays 1, so the logged A/F channel keeps
  reporting real lambda instead of the 14.70 substitute.
- OBD fuel-system status (PID 03) will report open loop — a normal operating
  state, not a DTC. Readiness monitors that require closed-loop operation may
  not complete while the flag is on; that is inherent to full-time OL (same
  as Cobb's documented procedure) and clears after returning to stock mode.
- Not verified on a vehicle/bench yet — see Validation below.

## Relationship to the Cobb procedure

Cobb's "Forcing Open Loop Fueling" (SD guide, lines ~479-499) additionally
leans *Minimum Active Primary Open Loop Enrichment* to 14.7:1 and bumps the
14.7:1 POLF cells one step richer. On this ROM that is **optional garnish,
not a requirement**:

- The `0xFFFF79EE` "POLF active" flag is POLF-local only (verified 2026-11-27,
  `AE5L500L_KEY_FUNCTIONS.md`) — nothing downstream gates on it, so richening
  stoich cells is not needed to make OL "count".
- With stock MinActiveOL (0.05) and stock POLF tables, operating points whose
  POLF cell is stoich run OL with **zero** enrichment (fuel = base map);
  points with real POLF values run them through. For VE tuning that is the
  desired behavior.
- If a richer full-time-OL strategy is wanted, edit *Minimum Active Primary
  Open Loop Enrichment* / the POLF tables in the editor as usual — the flag
  only forces the transition state.

## Files changed (this pass)

| File | Change |
|---|---|
| `Flash.h` | `OL_FORCE_HACKS 1` |
| `Targets/AE5L500L.h` / `TargetHeader.h` | hook-slot + delay-calibration defines (`hPolfVector`, `dClOlDelay*`, `hDelaySel*`), `MOD_DATE` bump |
| `Externs.h` | `OlForcePolfHook`/`OlForceUpdateShadow` ROMCODE declarations, `ForceOpenLoopFlag` extern |
| `RamVariables.h` | 4 shadow u16 fields (struct tail; no existing offsets move) |
| `FuelHackTables.c` | `ForceOpenLoopFlag` (FUELDATA, default 0) |
| `FuelHacks.c` | `OlPolfHooked` ptr, `OlForceUpdateShadow()`, `OlForcePolfHook()` |
| `Initializer.c` | boot-time shadow seeding in `PopulateRamVariables()` |
| `Metadata.c` | 5 `MetaReplace` patches (vector + 4 literals) |
| `Definition.c` | `DEFNEW1D("Force Open Loop",ForceOpenLoopFlag)` |
| `Definitions/**` + `SD-Flash/definitions/**` | flag entry in EcuFlash mod XML, RomRaider Switch block, `ForceOpenLoop` bloblist scaling + table def in `32BITBASE.xml` (both trees, in sync) |
| `Docs/AE5L500L/tools/generate_defs.py` | **fix**: 3D tables now emit data-cell address (not the C descriptor) + rewrite nested X/Y axis addresses from the descriptor pointers; ships `Bases/32BITBASE.xml` with the bundle |
| `Docs/AE5L500L/tools/make_handoff.py` | hook table extended with the 5 new slots |

### generate_defs.py fix (pre-existing bug, affects the 2026-11-28 bundle too)

The Nov 28 generated definitions pointed EcuFlash/RomRaider 3D tables at the
**descriptor** struct address and left the nested X/Y axis addresses at stale
Windows-build values. Both editors address 3D tables by *data cells* plus
*axis arrays*. The generator now reads each `ThreeDTable` descriptor out of
the built image and rewrites top-level (cells) + X/Y (colHdr/rowHdr) for both
editors. Verified against the ROM descriptors for all three 3D tables
(VE, Atmo, SD Blending) in both output XMLs.

## Build / reproduce

```bash
cd ~/Documents/GitHub/MerpMod
bash Docs/AE5L500L/tools/make_flash.sh AE5L500L Flash
# -> build_linux/AE5L500L_Flash/patchout/{patched.bin, definitions/, HANDOFF.md}

# transplant the tuned VE table from the current candidate and write the final ROM:
python3 ../SD-Flash/docs/diagnostics/build_ol_force_rom.py \
  build_linux/AE5L500L_Flash/patchout/patched.bin \
  ../SD-Flash/roms/AE5L500L.MeRpMoD.Flash.Testing..SD.Mode.VEfromNovDrives.bin \
  build_linux/AE5L500L_Flash/patchout/definitions/ECUFlash/rommetadata/subaru/0MerpMod/Testing/<newMODID>.xml \
  ../SD-Flash/roms/AE5L500L.MeRpMoD.Flash.Testing.<ver>.VEfromNov.OLForce.bin
```

The transplant script verifies: single 24x24 descriptor per ROM, definition
addresses agree with the ROM descriptor, X/Y axes identical between the two
ROMs, source VE values in range, and that the output differs from the build
*only* inside the VE cells.

## Validation status

- [x] Patch baselines validated + apply/remove round trip PASS (12 patches).
- [x] Vector slot now `OlForcePolfHook`; the four literals point at the shadow
      words; CEL hook remains the validated stock no-op.
- [x] Shadow-word offsets inside the unreferenced RAM gap; no struct offset
      moves for existing variables (`CelSignal` still `+0x68`).
- [x] Generated definitions carry the flag at its real address in both editors;
      3D table/axis addresses match the ROM descriptors.
- [x] VE transplant byte-verified (576 cells, axes identical, nothing else touched).
- [ ] **Bench/vehicle test pending** (no vehicle access from this host):
      1. Flash with flag=0 → confirm identical behavior to the current ROM
         (idle, SD/MAF mode, trims adapting).
      2. Set flag=1 in the editor, save (accept checksum correction), flash.
      3. Log: confirm fueling follows the base/POLF tables, trims stop
         adapting, no new DTCs, AFR channel still reports real lambda.
      4. Return flag to 0 → confirm CL behavior returns.

## Known limitations

- The hook refreshes the shadows every POLF cycle; between the boot
  `PopulateRamVariables()` seed and the first POLF cycle the periodic task
  could read stale (zeroed) shadows for at most one cycle — same exposure
  class as every other MerpMod RAM variable, and harmless (one cycle of
  delay=0 at startup, while the engine is still cranking/initializing).
- Full-time OL removes the trim safety net: do not leave the flag on for
  normal driving (Cobb's warning applies).
- `0xFFFF79C4` remains dual-labelled (OEM delay-in-progress vs MerpMod
  `pWgdc4`); this feature does not write it.
