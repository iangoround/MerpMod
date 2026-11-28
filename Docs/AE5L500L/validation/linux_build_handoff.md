# AE5L500L Linux-built MerpMod Flash — handoff

Generated on Linux with sh-elf-gcc + the SharpTune-compatible Python patch port.
**Not vehicle-tested. Bench/test ECU only.**

## Build identity

```
modident=AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02
modident_address=0xdae88
calid=AE5L500L
ecuid=9D9B2CA631
author=Merp
build=Testing
info=Speed Density load calculation with MAF blending__Launch control and flat foot shifting (static or gear based calculation)__CEL Flash (FBKC, EGT from Front O2 resistance, Coolant Temp)__
patch_file=/home/ian/Documents/GitHub/MerpMod/build_linux/AE5L500L_Flash/patchout/AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02.patch
```

## Files (SHA-256)

| File | Bytes | SHA-256 |
|---|---:|---|
| AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02.patch | 49223 | `274f952e1593a9d9e9ca4fd430ed7909b59898dd475b79d40fa746d25a46b051` |
| definitions/DEFINITION_HANDOFF.txt | 730 | `5e28658fa742f74d8bac66a72bcbed150087ba1701d68c627fd05bc4e3aa7ff5` |
| definitions/ECUFlash/rommetadata/subaru/0MerpMod/Testing/AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02.xml | 3445 | `1284b15b9ea13ac3743ece912ec4145f36abbffbea29a76771352ef42b9b4b36` |
| definitions/ECUFlash/rommetadata/subaru/Impreza WRX/AE5L500L.xml | 35659 | `675eb2ece8fdcc97f4dd71fecee6636819797e090ed2b02a32731baedea38a3e` |
| definitions/RomRaider/ecu/standard/MerpMod/Testing/AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02.xml | 703732 | `9b1c33ecdceea6ab17b7fc38891f1301c59e5def7a8105cc443bd3fc920da5a7` |
| definitions/RomRaider/ecu/standard/RR_AE5L500L.xml | 690253 | `70f2cf40e58f2b08c4cd0d9429d2a7820d33978bd1ccb0cb669797fc3fa564d8` |
| definitions/RomRaider/logger/MerpMod/Testing/AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02.xml | 1580879 | `7e8a63c6028344ff8bd7c44f8647be9ac690203255249418dca7a21e1a134e93` |
| modinfo.txt | 482 | `0296e137821236eb364bee12a2d4ea71962759e8d87f76d7bec97f5fdb416c06` |
| patch_validation.txt | 783 | `cdfd1ffba5661fd7b0f49b1872d69dff9c1aefbca4b5026f0d503d616a353473` |
| patched.bin | 1048576 | `5c820f4415e3599f49eac0bc6333c4443a2bf9d8a84333d128915001673d3587` |
| reverted.bin | 1048576 | `4fe88a9ccef166127b7741dffa583cac015ed8a604f3d71d436a5c35abe8ef82` |

## Hook verification (OEM -> patched)

| Hook | Slot | OEM | Patched |
|---|---|---|---|
| hMafCalc | 0x004a88 | 0x000be830 | 0x000dc118 |
| hCelSignal | 0x07ff04 | 0xffffa384 | 0xffffa384 |
| hMemoryReset | 0x00fce8 | 0x00010290 | 0x000dbc58 |
| hRevLimDelete | 0x04acb8 | 0x0003b644 | 0x000dba94 |
| hWgdc | 0x04a574 | 0x0001383c | 0x0001383c |

CALID @0x2004: AE5L500L
ECUID @0xD97EC: 9D9B2CA631
MODID @0xDAE88: AE5L500L.MeRpMoD.Flash.Testing.6ae0e0ad.23.11.26.21.02
Changed bytes vs OEM: 5084

## On the ECUFlash machine

1. Install `definitions/` as described in `definitions/DEFINITION_HANDOFF.txt`.
2. Open `patched.bin` in ECUFlash. **Accept the checksum correction prompt** —
   SharpTune and this port deliberately do not recompute the Subaru checksum;
   the stored word at 0xFFB88 is still the OEM value.
3. Inspect the 3D tables before saving; all values are placeholders, not a base map.
4. All hacks except SD/rev-limit/memory-reset are off; CEL hook is a validated no-op.
5. Flash a bench/test ECU first. Verify RPM and injector PW during crank.

## Safety reminder

Do not repoint hCelSignal (0x7FF04) to pRamVariables+0x68 (0xFFFFB788):
that was the confirmed crank/no-start cause on this ECU.
