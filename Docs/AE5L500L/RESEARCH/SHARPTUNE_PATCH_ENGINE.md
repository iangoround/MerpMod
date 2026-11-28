# SharpTune `rommod hewbuild` — source map (research record)

Read of `~/Documents/GitHub/SharpTune` (C#) to port the Windows patch path to
`../../tools/sharp_patch.py`. Exact paths, constants and algorithms follow.

## 1. Dispatch and pipeline

`SharpTune/Program.cs:35 Main` → `Run` → `RomMod.Run(availableDevices, args)`
(`RomMod/RomMod.cs:34`); for four args with `args[0]=="hewbuild"` calls
`TryHewBuild(ad, args[1], args[2], args[3], defPath)`.

`TryHewBuild` (`RomMod.cs:225`):
1. `new Mod(patchPath, bc)`, `TryReadPatches()`;
2. `TryPrintBaselines(patchPath, romStream)` → copies `.mot` to
   `<ModIdent>.patch` and appends baseline S3 records at `+0xFF000000`;
3. `TryCheckApplyMod(..., apply:true, commit:true)` → writes patched ROM;
4. copies OEM to `reverted.bin`, applies reverse patches, compares with
   `oem.bin` byte-for-byte;
5. `TryDefinition(ad, defPath)` writes ECUFlash/RR XML;
6. copies completed patch to `<build>\<InitialCalibrationId>\<ModIdent>.patch`.

`Update.bat` calls:
`SharpTune.exe rommod hewbuild partial-patch.mot patched.bin %BUILDCONFIG%`.

## 2. S-records and blobs

`RomMod/SRecordReader.cs`: S0 header, S1 (2 address bytes), S2 (3), S3 (4),
S5 count, S7/S8/S9 entry. Checksum = low byte of (count+address+data), XOR 0xFF.
`RomMod/BlobList.cs:41 ProcessRecord` merges a record into the previous blob
only when `blob.NextByteAddress == record.Address`, otherwise starts a new blob.
`Mod.TryGetPatchBlob` extracts a sub-slice anywhere inside a blob.
Big-endian readers: `Blob.cs:130 TryGetUInt32`, `TryGetUInt16`.

## 3. Metadata at `0x80001000`

Constants (`Mod.cs:68-87`):

```
BaselineOffset 0xFF000000, metadataAddress 0x80001000
0x12340000 required version, 0x12340001 calibrationId, 0x12340002 patch
0x12340012 copyPatch, 0x12340004 newPatch, 0x12340014 copyNewPatch
0x12340003 replace4, 0x12340013 replaceLast2Of4, 0x12340007 modName
0x12340009 modBuild, 0x12340008 modAuthor, 0x00090009 endoffile
0x1234000A jsrHook, 0x1234000B ecuId, 0x1234000C newEcuId
0x1234000D modInfo, 0x1234000F modId
RomMod.Version = 9; AuthVersion = 10009
```

`TryReadMetadata` parses version, header, resets offset to 0, parses patches,
requires ≥3 patches. Strings are consumed in 4-byte groups until the next word
looks like `0x123400xx` or the EOF cookie, split at first NUL (`TryReadMetaString`,
`Mod.cs:1169`). CALIDs are two 16-byte fields (`TryReadCalibrationId`).

CALID `FFFFFFFF` → `initial[:len-3] + "MM" + initial[-1:]`; ECUID hex-ASCII
`FFFFFFFFFF` → version part of MODID (`.v` split, dots removed), padded with F.
Synthesized CALID/ECUID patches use ASCII / hex-decoded bytes with baselines at
`addr + 0xFF000000`.

Producer layout is `Metadata.c:20-112` (MetaHeader struct). Our Linux build's
metadata bytes at `0x80001000` matched a historical SharpTune patch exactly
through the MODID string.

## 4. Patch opcodes and apply/remove

- `Patch` fields (`RomMod/Patch.cs`): `CopyStartAddress`, `StartAddress`,
  `EndAddress`, `Length`, `IsMetaChecked`, `IsNewPatch`, `Baseline`, `Payload`.
- `TryReadPatches` (`Mod.cs:1083`) dispatches by cookie; `AddPatch`
  (`Utils.cs:630`) de-duplicates by name.
- `OpReplace4Bytes`: baseline `oldValue.to_bytes(4,'big')`, payload same for
  new; C# uses `BitConverter.GetBytes(...).Reverse()` (little-endian host →
  big-endian ROM).
- `OpReplaceLast2Of4Bytes`: bytes 2..3 only at `address+2`.
- `OpJSRHook`: payload `F0 48 00 09`; mask `F0 FF 00 00`, check `40 0B 00 00`.
- `IsNewPatch` (ROM hole): baseline bytes are implicitly `0xFF`; on remove the
  payload region is rewritten to `0xFF`.
- `TryValidatePatches` compares ROM bytes to baseline (or 0xFF for new);
  `TryApplyPatch` writes payload at real address; `Verifier` re-reads S-records
  (known quirk: its reader is not rewound, so treat as weak verification).

`Mod.TryPrintBaseline` writes S3 records with `SRecordWriter.Write` (16 data
bytes/line, checksum `count+5+address bytes+data`, complement low byte).

## 5. Checksums / definitions

SharpTune has **no** Subaru checksum implementation: `Core/Checksum/
ChecksumSubaruDBW.cs` only names `"subarudbw"`. ECUFlash/RomRaider corrects on
open/save. Candidate simple sums did not reproduce the stored word at
`0xFFB88`, so we left it untouched.

`Mod.TryDefinition` (`Mod.cs:218`) uses `ModDefinition.TryReadDefs` reading
definition metadata at `0x00F00000` (ops `0x43210000..0x43210011`, end
`0x00090009`), then writes:
- ECUFlash: `<EcuFlashDefRepoPath>/MerpMod/<ModBuild>/<ModIdent>.xml`;
- RR ECU: `<RomRaiderEcuDefPath>/MerpMod/<ModBuild>/<ModIdent>.xml`;
- RR logger: `<RomRaiderLoggerDefPath>/MerpMod/<ModBuild>/<ModIdent>.xml`
  from `.../MerpMod/base.xml`.
`ECUIdentifier.UpdateFromMod` sets `include = InitialCalibrationId`,
`CalibrationIdAddress = ModIdentAddress`, `EcuIdHexString = FinalEcuId`.
`MOD_ECUID` build-time value = first 10 hex chars of
SHA256(ASCII(modid)) (`EcuMapTools/EcuMapTool.cs:245`).

## 6. Port notes

The Python port deliberately skips GUI dialogs, performs real round-trip
verification, regenerates definitions by cloning the existing Flash mod XML
and rewriting addresses from DefinitionData, and writes a handoff manifest
instead of installing XML into Windows paths.
