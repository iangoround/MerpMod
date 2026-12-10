# AF Learning #1 — decel integration findings (AE5L500L)

Date: 2026-12-10 · Status: confirmed mechanism, stock firmware · Method: Ghidra decompilation of the stock `AE5L500L.bin` (SD-Flash/roms, md5 `5d6aa288e2d4ed41fe2eed1697fabc2e`) correlated against vehicle log `gui_drive_log.csv` session 2026-12-10 07:46–08:40 (53.3 min, 32,103 samples).

## 1. Question

Chase: unusually large "AF Learning" values (SSM channel P4, `A/F Learning #1`, u8 `(x-128)*100/128 %`) seen across drives and ROMs. Does the ECU ignore its own decel noise when integrating learned fuel correction?

**Answer: No. The only inhibit on AF Learning #1 is the A/F sensor fault flag. There is no decel/DFCO/fuel-cut condition anywhere in the learning path.** The observed ratchet is stock firmware behavior, not a MerpMod artifact.

## 2. Vehicle-log evidence (2026-12-10 drive)

- aflearn ratcheted 0 → **+9.38 %** peak in +0.78 steps (exact multiples of 1/128 % — the u8 trim DAC), **never negative** across 32k samples; bled down −0.78 per ~7 min of steady cruise.
- **357 step-ups (≥ +0.5 %)** classified by sample context:
  | context | steps | notes |
  |---|---|---|
  | fuel cut (`cl_ol=4`, pinned AFR) | 206 | bursts at cut boundaries |
  | decel-with-fuel (throttle closed, mr < −8.5 psi, tps < 10) | 86 | class median +1.56, max +9.38 |
  | power/cruise | 48 | only **6** survive a clean ±12 s window; those sit in acceleration-enrichment transients (target AFR 12.5, STFT slammed +12.5 %), one OEM-only lean reading the wideband did **not** confirm, one mild genuine lean both sensors agreed on |
  | idle / zero-inj | 17 | — |
- During fuel cut the OEM AFR reading pins at **20.33/20.44** (2,711 samples, all `cl_ol=4`, 2,226 with injectors at 0). The AEM wideband corroborates (20.5–24.6 or `error`) — exhaust is air-only; this is range pinning, not a sensor fault.
- During cruise, OEM vs wideband agree **+0.117 ± 0.237 AFR** (n=28,273, r=0.874) *even while aflearn sits high* — the mixture is on target; STFT runs negative (to −11.7 %) compensating the inflated learned value. No real fueling fault.
- Same pattern in older logs (max +10.94, 1,885 samples > 5 %, 5,348 pinned readings) across earlier ROMs → long-standing firmware behavior.

## 3. Firmware mechanism (stock ROM, addresses verified in Ghidra)

### Control block (RAM)
| Address | Role |
|---|---|
| `0xFFFF7874` | **AF Learning #1 accumulator** (only writers: learning family) |
| `0xFFFF787B` | airflow-band index (written by `FUN_00034D2E`) |
| `0xFFFF7880` | learning status/enable byte (written by `FUN_00034754` + `FUN_00071B34`) |
| `0xFFFF7881` | limits-applied flag (written by `FUN_00034AF8`) |
| `0xFFFF789C` | **inhibit/reset flag** (written per-cycle by orchestrator `FUN_00034506` @ `0x34546`) |
| `0xFFFF789D` | state copy from `0xFFFF6254` |
| `0xFFFF78A5` | sustain counter (integrator-private) |
| `0xFFFF316C` | per-band learning record table (8-byte records; consumers `0x24392`, `0x27808`, `0x301C0`, `0x3A20C`, `0x7DC64`) |
| `0x63A38` (ROM) | descriptor: +0xC→7881, +0x10→7880, +0x18→316C, +0x24→78A5, +0x28→7874 |

### Calibration (ROM)
| Address | Content |
|---|---|
| `0xCC060` | `AF_Learning_1_Limits`: ±0.25 limit pairs, rate constants 1/32 and 0.1 |
| `0xCC070` | `AF_Learning_1_Airflow_Ranges`: **1.4 / 10 / 50 / 80 g/s** band edges |
| `0xCBBE3` | sustain-counter threshold (bytes) |
| `0xCBBD4..D7` | fuel-mode band values `{0x00, 0x06, 0x0C, 0x12}` gating the periodic CL-compensation task |
| `0xCC040` region | related constants (0.005, 0.05, ±0.25, ±1.25 %-style bands) |

### Call path
1. Vector-table dispatcher `FUN_00049B80`/`FUN_00049CCC` (~60 indirect calls, table `0x4A04C+`) gated by **one byte: `0xFFFF8ED8 == 0`** (no writer located; effectively "engine tasks enabled"). Slot `0x4A0C4` = learning orchestrator; siblings `0x34ED0`, `0x357E8` (other learning channels?), `0x36416` = `sClOlTransition`, `0x3A20C` = learning-table consumer.
2. `FUN_00034506` (orchestrator, per cycle): snapshots state; calls **gate fn `FUN_00022F6E`** and stores result in inhibit flag `0xFFFF789C`; `FUN_00034D2E` computes band index → `0xFFFF787B`; then `34580`, `34754`, **`34860` (integrator)**, **`34AF8` (limiter)**, `34CA4`, `34BF4`, `34CCA`.
3. `FUN_00022F6E` is three instructions: `return *(0xFFFF65F2) == 1;` — **`0xFFFF65F2` = `pDiagAfFault`** (the A/F sensor fault byte; same byte `sFuelStatusSubstitute 0x21A18` uses for its λ=1.0 substitution). Fault-flag writers: diagnostics cluster `0x1D114`–`0x2051A`.
4. `FUN_00034860` (integrator): if inhibit (`0xFFFF789C`)==1 → sustain counter=0; else if status (`0xFFFF7880`)==1 → counter++ (clamped via `PTR_FUN_00034940`); **integration runs only when status==1 AND counter ≥ threshold (`0xCBBE3`)**. Reads A/F current `0xFFFF6350` upstream via orchestrator.
5. `FUN_00071B34` (status writer, called from `FUN_00071A96`): validity-band checker over A/F current `0xFFFF6350`, `0xFFFF63F8/4`, `0xFFFF6254`, RPM `0xFFFF6620`, with force-on when a state byte is 1/2 → writes `0xFFFF7880`. **Amplitude-based, never state-based.**
6. `FUN_00034AF8` (limiter): converts accumulator via `0xBEAB0`; on inhibit or below-calibration → flag=0 (bypass); else pulls per-band ±0.25 limits + airflow ranges via `0xBEA40`; clamps via `0xBE56C` with ±0.5 float constants; writes accumulator and flag.

### Why decel noise gets learned
- During DFCO the sensor is **not faulted** → inhibit=0. A/F current leaves the validity band → status=0 → counter resets → no integration *during* the cut (log: afcorr/aflearn frozen mid-cut).
- At fuel resumption / decel-with-fuel the current re-enters band → counter climbs → the integrator consumes the **genuine-but-transient lean excursion** (and recovery from the 20.33/20.44 pin) into the accumulator. Log step bursts fire exactly at these boundaries (e.g. t=165–166 s: +4.69→+9.38 as AFR falls 17.0→14.2 post-cut).
- The limiter only bounds magnitude (±0.25/band, ±0.5 clamp, slow rate bleed) — it cannot distinguish real lean from decel transient. The observed one-way ratchet on this drive reflects all-positive transient events.
- **The decel-aware state machine exists but feeds something else**: the CL/OL delay machinery (`sClOlDelayCounter 0x362FE`, `sClOlTransition 0x36416`, struct `0xFFFF79BC`, in-progress byte `0xFFFF79C4`) gates the WGDC/timing accumulator `0x42EB4` — not the fuel-learning family.
- This answers `RESEARCH_FINDINGS.md` §9 open question #2 ("the true global CL/OL gate that actually stops closed-loop correction has not been located"): **for AF Learning #1 there is no such gate.** All five gates (task-enable byte, fault inhibit, validity status, sustain counter, amplitude limiter) are amplitude/duration-based; none is state-based.

## 4. MerpMod involvement: none

- Flashed-ROM modinfo (`8ee2d204`, Testing): SD/MAF-blend, launch control, FFS, CEL flash — no contact with the learning path.
- `OL_FORCE_HACKS` only re-zeroes the four CL→OL delay shadow words when `ForceOpenLoopFlag=1`; the car ran closed loop (flag off) → path untouched.
- The `pWgdc4` (`0xFFFF79C4`) label conflict (HOOKS_AND_RAM §4) is **latent**: zero C-code usages of `pWgdc4` in the tree.

## 5. Implications

- **Diagnostic hygiene**: aflearn is only meaningful after sustained steady cruise (bleeds to ≈ +0.78 baseline here). After decel-heavy driving it encodes decel history, not mixture truth. Never read it as a vacuum-leak/fuel-delivery signal.
- **Driveability**: benign — STFT compensates (±10 % swings observed at end-of-drive idle); wideband confirms on-target mixture throughout. Cost: consumed trim authority.
- **Do not patch without validation**: forcing inhibit during decel is trivial in principle (orchestrator writes `0xFFFF789C` from `FUN_00022F6E`; a hook could OR in a fuel-cut/decel condition), but OEM learning during transients may be deliberate (sensor/heater model adaptation). Bench + A/B logging required.

## 6. Open threads

1. Writer of task-gate byte `0xFFFF8ED8` (no xref found).
2. Exact validity bands/thresholds inside `FUN_00071B34` (calibration pointers `0x71C10+`).
3. Role of second accumulator writer `FUN_00034464` (vector slot `0x480A8`, dispatch `0x47F28`; copies `0xFFFF6254`→`0xFFFF789D`, sets `0xFFFF7896=1`).
4. Which functions live at sibling slots `0x34ED0` / `0x357E8` (AF Learning #2/#3/#4 orchestrators?).
5. Whether the ±0.25 limit pairs are signed per band on other drives (this drive only exercised the positive direction).

## 7. Reproduction

- Ghidra session on `SD-Flash/roms/AE5L500L.bin` (stock; SuperH4 BE). Key artifacts: `ghidra/xrefs_all.tsv`, `functions_full.tsv`, `symbols.tsv`, decomp files under `ghidra/`.
- Functions cited: `0x49B80/0x49CCC` (dispatcher), `0x34506` (orchestrator), `0x22F6E` (fault gate), `0x71B34` (status), `0x34860` (integrator), `0x34AF8` (limiter), `0x34464` (secondary writer), `0x42EB4` (WGDC accumulator, for contrast), `0x22D8C` (fuel-mode band writer).
- Log side: `gui_drive_log.csv` session markers + `cl_ol`/`afr`/`inj`/`tps`/`mr` columns; analysis scripts in ECU-Link (`drive_review*.py`, Dec 2026).

## 8. Sensor alignment note (added 2026-12-10, post-analysis)

The OEM-vs-wideband agreement cited in §2 (Δ ≈ +0.117 ± 0.237, closed loop)
treated both sensors as simultaneous. A follow-up measurement on the same
drive (25,374 clean closed-loop samples) decomposed that scatter into a
constant calibration offset of −0.121 AFR (OEM−WB; the OEM reads richer)
plus a +111 ms logging lag on the wideband side (AEM controller filtering +
10 Hz OBD polling). Lag-aligning the WB halves the residual scatter in
every regime (overall sd 0.223 → 0.122; the pre-alignment scatter was
dominated by time-shifted closed-loop dither, which cancels once aligned):
post-alignment agreement is −0.12 ± 0.12 AFR. See ECU-Link
`DIAGNOSTIC_TOOLING.md` §21 and `tools/diagnostics/wb_align.py`. None of
this affects the firmware findings — neither sensor feeds the AF-learning
path, and the VE inversion never used AFR.

