# Definition bundle in MerpMod

`MerpMod/Definitions/` is a byte-identical copy of the current
`SD-Flash/definitions/` tree (12 files, 8.5 MB), taken 2026-11-28.
`validation/definitions_manifest.txt` records SHA-256 for every file and
confirms each one matches the SD-Flash source.

## Contents

| Path | Role |
|---|---|
| `ECUFlash/rommetadata/subaru/Impreza WRX/AE5L500L.xml` | Stock ECUFlash definition (`xmlid AE5L500L`, `internalidaddress 2004`, ECUID `8A12584007`) |
| `ECUFlash/rommetadata/subaru/Bases/32BITBASE.xml` | 32-bit base with all 41 MerpMod table scalings |
| `ECUFlash/rommetadata/subaru/0MerpMod/Testing/AE5L500L.MeRpMoD.Flash.Testing..23.11.26.21.02.xml` | Current Flash mod ECUFlash definition (`internalidaddress DAE88`, ECUID `9D9B2CA631`) |
| `RomRaider/ecu/standard/RR_AE5L500L.xml` | Stock RomRaider ECU definition |
| `RomRaider/ecu/standard/MerpMod/Testing/…23.11.26.21.02.xml` | Current Flash mod RR ECU definition (~704 KB, ~120 mod tables) |
| `RomRaider/logger/MerpMod/Testing/…23.11.26.21.02.xml` | Current Flash mod RR logger definition (~1.58 MB) |
| `RomRaider/logger/standard/logger.xml` | Base logger definition (byte-identical to the validated RomRaider file) |
| `RomRaider/logger/MerpMod/Testing/logger.dtd` | DTD with `transports/transport/module` support |
| `*.bak` | Pre-restore / pre-reorder / pre-transport-fix backups, kept for provenance |

`MerpMod/TestRom/AE5L500L.xml` and `RR_AE5L500L.xml` are older stock copies that
came with the port; prefer `Definitions/` for current work.

## Install-path rules (from the handoff docs)

1. ECUFlash metadata root must be `…/subaru standard` — **not** its parent and
   **not** `subaru metric`. The wrong `Bases/32BITBASE.xml` hides all mod tables.
2. Mod ECUFlash definitions belong in `0MerpMod/Testing` (leading `0`), not
   `MerpMod/Testing`.
3. Remove stale dated XML from that directory; ECUFlash/RomRaider may otherwise
   load an older definition with the same `xmlid`.
4. RomRaider ECU definition should point at the mod file under
   `ecu/standard/MerpMod/Testing/`; logger at the matching file under
   `logger/MerpMod/Testing/`.
5. Flash and Switch mods both use CALID `AE5L500L` and `internalidaddress=DAE88`.
   Never leave both mod definitions installed: the wrong one gives incorrect
   VE addresses (`DB140`/`DB080` instead of `DB158`/`DB098`).
6. Restart ECUFlash after installing, open `patched.bin`, accept checksum
   correction, and inspect the 3D tables *before* saving.

## SubaruDefs reference

`~/Documents/GitHub/SubaruDefs` working tree has **no** AE5L500L definition;
stock ECUFlash/RR/RRV2/YAML versions exist only in git history (commits
`c73f3eb`, `e9c25aa`, branch `origin/RomRaiderV2Definitions`). AE5-family
definitions currently present include `AE5F301D` (Liberty GT). Reference ROMs
`AE5IB00V.hex` and `AE5K700V.hex` live in `MerpMod/Reference Roms/` and were used
as sibling anchors for code-signature matching.

Some RomRaider tables declare `endian="little"` although the underlying ROM data
is big-endian; treat the declared scaling as suspect until checked against bytes.

## Definitions for the new Linux build

`tools/generate_defs.py` clones the current Flash mod definitions for the newly
built MODID, rewrites `xmlid`/`internalidstring`/`internalidhex`/`ecuid` and
updates 33 table addresses from the built `DefinitionData` blob. Output lives
in `build_linux/<target>_<config>/patchout/definitions/` with a
`DEFINITION_HANDOFF.txt` install checklist. Stock base definitions are copied
unchanged; only mod definitions are renamed/rewritten. Install only the
definition matching the ROM being opened (Flash vs Switch share CALID/address).
