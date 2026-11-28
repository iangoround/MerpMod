
//////////////////////////////
//		OPTIONS
//////////////////////////////

#define AUTO_TRANS 0
#define SD_DMAP		0
					
#define ECU_IDENTIFIER_CHARS (10)
#define ECU_CALIBRATION_CHARS (8)
#define MOD_CALIBRATION_ID	AE5L500L
#define MOD_ECU_IDENTIFIER FFFFFFFFFF

#define EXPECTED_MAF_SENSOR 3.3264f
#define EXPECTED_MAF_SD 3.73053f

// AE5L500L safety: the stock CEL signal pointer (hCelSignal -> 0xFFFFA384) must
// NOT be repointed to pRamVariables+0x68 (0xFFFFB788): that causes crank/no-start.
// Default to a validated no-op patch. Remove this define only after both CEL
// pointers (0x7FF04 and 0x7FEEC) have been repointed as a pair and bench-tested.
#define CEL_SIGNAL_HOOK_DISABLED 1

// Optional: expose verified OEM CL/OL + diagnostic RAM bytes in logger definitions.
#define DIAGNOSTIC_LOGGING 0
