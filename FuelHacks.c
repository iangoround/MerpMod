/*
	Copyright (C) 2012-2013 Merrill A. Myers III merrillamyersiii@gmail.com
	
    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
*/

#include "EcuHacks.h"

#if SWITCH_HACKS && INJECTOR_HACKS

void InjectorHack(){

pRamVariables->InjectorScalingMultiplier = Pull2DHooked(&InjectorScalingMultiplierTable,pRamVariables->MapBlendRatio);

pRamVariables->InjectorScaling = pRamVariables->InjectorScalingMultiplier * *dInjectorScaling;

}

#endif

#if POLF_HOOK_DEFINED
	void (*PolfHooked)() __attribute__ ((section ("RomHole_Functions"))) = (void(*)()) sPolf;

void POLFHack()
{		

#if POLF_MAIN_HOOK
EcuHacksMain();
#endif

#if POLF_HACKS
	float OutputValue;

	#if POLF_RAM_TUNING
		if(pRamVariables->POLFRamFlag = 0x01)
		{
			OutputValue = Pull3DHooked(&FuelRamTable, *pEngineLoad, *pEngineSpeed);
		}
		else
		{
	#endif
	
		OutputValue	= BlendAndSwitch(FuelTableGroup, *pEngineLoad, *pEngineSpeed);
		
	#if POLF_RAM_TUNING
		}
	#endif
		pRamVariables->LCFuelEnrich = Pull3DHooked(&LCFuelEnrichTable, *pVehicleSpeed, *pEngineSpeed) * pRamVariables->LCFuelEnrichMultiplier;

		if(pRamVariables->LCFuelMode == LCFuelModeCompensated)
		{
			OutputValue += pRamVariables->LCFuelEnrich;
		}
		//Now run existing code!
	
		pRamVariables->PolfTarget = OutputValue;
	
		if(pRamVariables->PolfHackEnabled == HackEnabled)
			pRamVariables->PolfOutput = OutputValue;
		else
			pRamVariables->PolfOutput = Pull3DHooked((void*)PrimaryOEMPolfTable, *pEngineLoad, *pEngineSpeed);	
#endif
		
	PolfHooked();
}
#endif

#if OL_FORCE_HACKS
////////////////////////////
// Open Loop Force (TODO: switch to force open loop for tuning)
//
// Mechanism (verified against Ghidra, see Docs/AE5L500L/OL_FORCE.md):
//   sClOlTransition (0x36416) picks the CL-to-OL delay from four OEM
//   calibration u16 values (0xCBC58/0xCBC5E/0xCBC5C/0xCBC5A) via the
//   literal pointers at 0x367F4/0x367F8/0x367FC/0x369EC, then stores the
//   selected delay to state+0x20 (0xFFFF79C0). sPolf (0x36048) takes its
//   open-loop branch whenever counter (0xFFFF79BE) >= that threshold, and
//   sClOlDelayCounter (0x362FE) forces counter = 0xFFFF and clears the
//   delay-in-progress byte (0xFFFF79C4) whenever the delay is 0.
//
//   The four literal pointers are repointed at the shadow words below and
//   this hook (installed at the sPolf vector slot 0x4ACDC, so it runs in
//   place of every OEM sPolf call) refreshes them each POLF cycle:
//     ForceOpenLoopFlag = 0 -> shadows track the OEM calibration values,
//                              behaviour is identical to stock.
//     ForceOpenLoopFlag = 1 -> shadows are zero, so the OEM transition
//                              logic itself selects delay 0 every cycle:
//                              full-time open loop, in the same consistent
//                              state the ECU produces under its own force
//                              conditions (high load/RPM/EGT/etc.). No DTC
//                              monitor sees an inconsistent state.
//
//   The original sPolf is called through OlPolfHooked, exactly like the
//   other MerpMod hooks; nothing else in the CL/OL or fuel path changes.
////////////////////////////

void (*OlPolfHooked)() __attribute__ ((section ("RomHole_Functions"))) = (void(*)()) sPolf;

void OlForceUpdateShadow()
{
	if (ForceOpenLoopFlag)
	{
		pRamVariables->OlDelayShadowSidrive = 0;
		pRamVariables->OlDelayShadowAlt2    = 0;
		pRamVariables->OlDelayShadowAlt     = 0;
		pRamVariables->OlDelayShadowMain    = 0;
	}
	else
	{
		pRamVariables->OlDelayShadowSidrive = *(volatile unsigned short*)dClOlDelaySidrive;
		pRamVariables->OlDelayShadowAlt2    = *(volatile unsigned short*)dClOlDelayAlt2;
		pRamVariables->OlDelayShadowAlt     = *(volatile unsigned short*)dClOlDelayAlt;
		pRamVariables->OlDelayShadowMain    = *(volatile unsigned short*)dClOlDelayMain;
	}
}

void OlForcePolfHook()
{
	OlForceUpdateShadow();

	OlPolfHooked();
}
#endif
