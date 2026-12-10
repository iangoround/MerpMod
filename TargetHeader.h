#define MOD_ECUID 9D9B2CA631
#define MOD_DATE 10.12.26.05.30
#include "Flash.h"
#define MOD_CONFIG Flash
#define MOD_BUILD Testing
#define MOD_RELEASE 0
#define ECU_CALIBRATION_ID AE5L500L
#define ECU_IDENTIFIER 8A12584007
/////////////////////
// NonSpecific Rom Info and Routines
/////////////////////

#define dCalId (0x00002004)
#define dEcuId (0x000D97EC)
#define dRomHoleStart (0x000DAE88)
#define pRamHoleStart (0xFFFFB720)
#define pRamHoleEnd (0xFFFFBF70)
#define sPull2DFloat (0x000BE830)
#define sPull3DFloat (0x000BE8E4)

/////////////////////
// Switch Hacks
/////////////////////

#define pTGVLeftVoltage ((unsigned short*)0xFFFF5C0A)
#define pTGVRightVoltage ((unsigned short*)0xFFFF5C0C)
#define sShortToFloat (0x000BEA6C)
#define hPull2DTipInEnrich (0x0003AA40)
#define tTipInEnrich (0x000CED4C)
#define tCrankingFuelA (0x000CD2E2)
#define tCrankingFuelB (0x000CD302)
#define tCrankingFuelC (0x000CD322)
#define tCrankingFuelD (0x000CD342)
#define tCrankingFuelE (0x000CD362)
#define tCrankingFuelF (0x000CD382)
#define tStartupEnrich2_1A (0x000CF958)
#define tStartupEnrich2_1B (0x000CF8B4)
#define tStartupEnrich2_2A (0x000CC91D)
#define tStartupEnrich2_2B (0x000CF958)
#define tStartupEnrich3_1A (0x000CF8B4)
#define tStartupEnrich3_1B (0x000CF958)
#define tStartupEnrich3_2A (0x000CC91D)
#define tStartupEnrich3_2B (0x000CF8B4)

/////////////////////
// Rev Limit Hack
/////////////////////

#define hRevLimDelete (0x0004ACB8)
#define sRevLimStart (0x0003B644)
#define sRevLimEnd (0x0003D2D8)
#define pFlagsRevLim ((unsigned char*)0xFFFF7CB4)
#define RevLimBitMask (0x00000001)

/////////////////////
// Speed Density Hack
/////////////////////

#define hMafCalc (0x00004A88)
#define sMafCalc (0x00004A2C)

/////////////////////
// Injector Hack
/////////////////////

#define dInjectorScaling ((float*)0x000CBE08)
#define hInjectorScaling (0x0003038C)

/////////////////////
// Cel Hacks
/////////////////////

#define sCelTrigger (0x0007FD9A)
#define hCelSignal (0x0007FF04)
#define pCelSignalOem ((unsigned char*)0xFFFFA384)

/////////////////////
// Boost Hacks
/////////////////////

#define hPullTargetBoost (0x00013AF0)
#define hTableTargetBoost (0x00013AEC)
#define tTargetBoost (0x000AA9B0)
#define tTargetBoostKcaAlt (0x000CFEEC)
#define tTargetBoostKcaBLo (0x000D0240)
#define tTargetBoostKcaBHi (0x000D0400)

/////////////////////
// WGDC Hacks
/////////////////////

#define hPullWgdc (0x00013FD4)
#define sWgdc (0x0001383C)
#define hTableWgdcInitial (0x00013FD0)
#define tWgdcInitial (0x000AA994)
#define hTableWgdcMax (0x00013FF0)
#define tWgdcMax (0x000AA978)
#define tWgdcInitialKcaAlt (0x000CFEEC)
#define tWgdcMaxKcaAlt (0x000CFEEC)

/////////////////////
// Primary Open Loop Fueling Hacks
/////////////////////

#define pPolf4Byte (0xFFFF79A0)
#define hPull3DPolf (0x0003629C)
#define tPolf (0x000D05C0)
#define sPolf (0x00036048)
#define pPolfEnrich (0xFFFF79A0)
#define tPolfKcaAlt (0x000AD634)
#define hTablePolfKcaAlt (0x00036298)
#define tPolfKcaBLo (0x000AD688)
#define hTablePolfKcaBLo (0x000362B0)
#define tPolfKcaBHi (0x000AD6A4)
#define hTablePolfKcaBHi (0x000362B4)

/////////////////////
// Open Loop Force Hack (TODO: switch to force open loop for tuning)
//
// sPolf (0x36048) is called through the OEM vector slot at 0x4ACDC
// (single reader: mov.l 0x4acdc,r2 / jsr @r2 at 0x4AAB4). The CL/OL
// transition (sClOlTransition @ 0x36416) selects the CL-to-OL delay from
// four calibration u16 values through literal pointers, and stores the
// selected delay to state+0x20 (0xFFFF79C0, the threshold sPolf compares
// against the counter at 0xFFFF79BE). When the selected delay is 0,
// sClOlDelayCounter forces the counter to the 0xFFFF sentinel and the
// delay-in-progress byte (0xFFFF79C4) stays 0 - the same state the OEM
// code produces when its own force conditions (high load/RPM/EGT/etc.)
// zero the delay. Redirecting the four literal pointers at RAM shadow
// words lets the ForceOpenLoopFlag calibration select that state at
// runtime without touching any other CL/OL consumer.
/////////////////////
#define hPolfVector (0x0004ACDC)       // OEM vector slot that calls sPolf
#define dClOlDelaySidrive (0x000CBC58) // CL to OL delay, SI-DRIVE (stock 0)
#define dClOlDelayAlt2 (0x000CBC5A)    // CL to OL delay, second alternate (stock 1250)
#define dClOlDelayAlt (0x000CBC5C)     // CL to OL delay, alternate (stock 1250)
#define dClOlDelayMain (0x000CBC5E)    // CL to OL delay, main (stock 750)
#define hDelaySelSidrive (0x000367F4)  // sClOlTransition literal: SI-DRIVE delay pointer
#define hDelaySelMain (0x000367F8)     // sClOlTransition literal: main delay pointer
#define hDelaySelAlt (0x000367FC)      // sClOlTransition literal: alternate delay pointer
#define hDelaySelAlt2 (0x000369EC)     // sClOlTransition literal: second alternate delay pointer

/////////////////////
// Timing Hacks
/////////////////////

#define hBaseTiming (0x0004AD9C)
#define hTableBaseTiming (0x00040334)
#define tBaseTiming (0x000AE2DC)
#define pBaseTiming (0xFFFF7F20)
#define sBaseTiming (0x00040026)
#define hPull3DTiming (0x00040338)
#define tBaseTimingPCruise (0x000D4710)
#define tBaseTimingPNonCruise (0x000D48D0)
#define tBaseTimingRCruiseAvcs (0x000D4A90)
#define tBaseTimingRNonCruiseAvcs (0x000D4C50)
#define pKcaIam (0xFFFF8250)

/////////////////////
// Spark Cut
/////////////////////


/////////////////////
// Flags-Signals
/////////////////////

#define pResumeFlags ((unsigned char*)0xFFFF5FCB)
#define ResumeBitMask ((unsigned char)0x00000001)
#define pCoastFlags ((unsigned char*)0xFFFF5FCA)
#define CoastBitMask ((unsigned char)0x00000001)
#define pBrakeFlags ((unsigned char*)0xFFFF5FCC)
#define BrakeBitMask ((unsigned char)0x00000001)
#define pClutchFlags ((unsigned char*)0xFFFF65F4)
#define ClutchBitMask ((unsigned char)0x00000001)
#define pTestModeFlags ((unsigned char*)0xFFFF69EC)
#define TestModeBitMask ((unsigned char)0x00000020)
#define pDefogFlags ((unsigned char*)0xFFFF69EF)
#define DefogBitMask ((unsigned char)0x00000020)
#define pSSMResetByte ((unsigned char*)0xFFFF2D8E)

/////////////////////
// NonSpecific Engine params
/////////////////////

#define pFbkc1 ((unsigned char*)0xFFFF689F)
#define pFbkc4 ((float*)0xFFFF77FC)
#define pIam1 ((unsigned char*)0xFFFF68A1)
#define pIam4 ((float*)0xFFFF2B3C)
#define pEngineSpeed ((float*)0xFFFF6620)
#define pVehicleSpeed ((float*)0xFFFF6624)
#define pCoolantTemp ((float*)0xFFFF4144)
#define pAtmoPress ((float*)0xFFFF68C4)
#define pManifoldAbsolutePressure ((float*)0xFFFF42FC)
#define pIntakeAirTemp ((float*)0xFFFF4128)
#define pMassAirFlow ((float*)0xFFFF40B4)
#define pMafSensorVoltage ((short*)0xFFFF4042)
#define pEngineLoad ((float*)0xFFFF63FC)
#define pReqTorque ((float*)0xFFFF854C)
#define pThrottlePlate ((float*)0xFFFF62E4)
#define pWgdc4 ((float*)0xFFFF79C4)
#define pCurrentGear ((unsigned char*)0xFFFF6835)
#define pAf1Res ((float*)0xFFFF40C8)

/////////////////////
// OBD Experimental stuff
/////////////////////


/////////////////////
// New Definitions
/////////////////////

#define dLoadSmoothingA (0x000C2D40)
#define dLoadSmoothingB (0x000C2D3C)
#define dLoadSmoothingAlt (0x000C2D38)
#define dLoadSmoothingFinal (0x000C2D48)

/////////////////////
// Memory Reset
/////////////////////

#define sMemoryReset (0x00010290)
#define hMemoryReset (0x0000FCE8)
#define pMemoryResetLimit (0xFFFFBF9F)
#define hMemoryResetLimit (0x00011CE8)

/////////////////////
// Experimental diagnostic RAM channels (AE5L500L)
// Enabled with DIAGNOSTIC_LOGGING=1 in AE5L500LConfig.h. These are OEM
// addresses recovered from the Ghidra map; several are not yet validated
// over SSM (direct RAM A8 reads returned no data on this ECU - see docs).
/////////////////////

#define pDiagFuelStatus ((unsigned char*)0xFFFF5C44)
#define pDiagAfFault ((unsigned char*)0xFFFF65F2)
#define pDiagAfFaultSource ((unsigned char*)0xFFFF415C)
#define pDiagClOlCounter ((unsigned short*)0xFFFF79BC)
#define pDiagClOlDelay ((unsigned short*)0xFFFF79BE)
#define pDiagClOlThreshold ((unsigned short*)0xFFFF79C0)
#define pDiagClOlInProgress ((unsigned char*)0xFFFF79C4)
#define pDiagPolfActive ((unsigned char*)0xFFFF79EE)
#define pDiagAf1ResPreSub ((float*)0xFFFF6538)
#define pDiagAfCurrent ((float*)0xFFFF6350)

