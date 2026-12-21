/* identical to func_8008BDD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK biosPrintf(); /* extern */
extern M2C_UNK g_cdDebugHeader;
extern M2C_UNK g_cdCmdStatusFmt;
extern M2C_UNK g_cdLastCmdFmt;
extern M2C_UNK g_cdCmdExecFmt;
extern M2C_UNK g_cdSysTimerFmt;
extern M2C_UNK g_cdCallbackFmt;
extern u8 g_cdCommand;
extern u8 g_cdParam;
extern u8 g_cdCmdData0;
extern u8 g_cdCmdData1;
extern u8 g_cdCmdData2;
extern s32 g_cdState;
extern s32 g_cdResultCode;
extern s32 g_cdParamA;
extern s32 g_cdCommandBusy;
extern s32 g_cdErrorTimer;
extern s32 g_cdErrorTimerReload;
extern s32 g_cdVsyncCallbacks;
extern s32 g_cdResultCallback;
extern s32 g_cdReadyCallbacks;

/* CD debug dump: prints the CD subsystem status banner, command status, last command bytes, execution flag, timer values, and callback counters via biosPrintf. */ void cdDumpDebugStatus(void) {
    biosPrintf(&g_cdDebugHeader);
    biosPrintf(&g_cdCmdStatusFmt, g_cdState, g_cdResultCode, g_cdParamA);
    biosPrintf(&g_cdLastCmdFmt, (s32) g_cdCommand, (s32) g_cdParam, (s32) g_cdCmdData0, (s32) g_cdCmdData1, (s32) g_cdCmdData2);
    biosPrintf(&g_cdCmdExecFmt, g_cdCommandBusy);
    biosPrintf(&g_cdSysTimerFmt, g_cdErrorTimer, g_cdErrorTimerReload);
    biosPrintf(&g_cdCallbackFmt, g_cdVsyncCallbacks, g_cdResultCallback, g_cdReadyCallbacks);
}
