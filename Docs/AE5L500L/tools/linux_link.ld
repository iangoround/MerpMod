/* GNU ld layout reproducing the HEW/KPIT section map used by MerpMod.
   Kept in Docs/AE5L500L/tools so a Linux rebuild does not need HEW. */
ENTRY(_ResetHandler)
SECTIONS
{
  .Zero      0x00000000 : { KEEP(*(Zero)) }
  .INTHandler 0x00000100 : { KEEP(*(INTHandler)) }

  /* Custom target sections from Targets/<CALID>.txt */
  .RevLimit  0x0003B644 : AT(0x0003B644) { KEEP(*(RevLimit)) }
  .RomHole   0x000DAE88 : AT(0x000DAE88) {
        KEEP(*(RomHole_Identifier))
        KEEP(*(RomHole_Misc))
        KEEP(*(RomHole_SpeedDensityTables))
        KEEP(*(RomHole_RevLimTables))
        KEEP(*(RomHole_CelFlashTables))
        KEEP(*(RomHole_POLFHackTables))
        KEEP(*(RomHole_BoostHackTables))
        KEEP(*(RomHole_TimingHackTables))
        KEEP(*(RomHole_MapSwitchTables))
        KEEP(*(RomHole_ProgModeTables))
        KEEP(*(RomHole_PortLoggerTables))
        KEEP(*(RomHole_Vin))
        KEEP(*(RomHole_Code))
        KEEP(*(RomHole_Functions))
        KEEP(*(RomHole_RomHoleEndMarker))
  }

  .RSTHandler 0x00E00000 : { KEEP(*(RSTHandler)) }
  .DefinitionData 0x00F00000 : {
        KEEP(*(DefinitionDataHeader))
        KEEP(*(DefinitionData))
        KEEP(*(DefinitionDataEnd))
  }

  . = 0x07001000;
  .text : { KEEP(*(.text)) *(.text.*) }
  .init : { KEEP(*(.init)) }
  .fini : { KEEP(*(.fini)) }
  .got : { *(.got) *(.got.plt) }
  .rodata : { *(.rodata) *(.rodata.*) }
  .eh_frame_hdr : { *(.eh_frame_hdr) }
  .eh_frame : { KEEP(*(.eh_frame)) }
  .jcr : { KEEP(*(.jcr)) }
  .tors : { KEEP(*(.tors)) ___ctors = .; KEEP(*(.ctors)) ___ctors_end = .;
            ___dtors = .; KEEP(*(.dtors)) ___dtors_end = .; }

  .Misc 0x0E005000 : { KEEP(*(Misc)) KEEP(*(SparkHacks)) KEEP(*(SparkHacksData))
                       KEEP(*(Test_Section)) KEEP(*(TestSection1)) }

  . = 0x70000000;
  .data : { _data = .; KEEP(*(.data)) *(.data.*) _edata = .; }
  .gcc_exc : { *(.gcc_exc) }
  .bss (NOLOAD) : { _bss = .; *(.bss) *(.bss.*) *(COMMON) _ebss = .; _end = .; }
  .stack 0x73FFFBF0 (NOLOAD) : { KEEP(*(.stack)) _stack = .; }

  .MetaData 0x80001000 : {
        KEEP(*(MetaDataHeader))
        KEEP(*(MetaData))
        KEEP(*(MetaDataEnd))
  }

  .RamHole 0xFFFFB720 : AT(0xFFFFB720) { KEEP(*(RamHole)) }

  /DISCARD/ : { *(.comment) *(.note*) *(.debug*) *(.rel*) }
}
