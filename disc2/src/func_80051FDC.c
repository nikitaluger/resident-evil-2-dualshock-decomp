/* identical to func_80052004 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gStatusFlag;
extern s32 gSystemFlags;
extern s8 gDoorDemoType;
extern s8 gDoorDemoFlag;
extern s32 gSavedSystemFlags;

s32 func_80051FDC(void) {
    gDoorDemoFlag = 1;
    gDoorDemoType = 0;
    gSavedSystemFlags = gSystemFlags;
    gStatusFlag |= 0x8000;
    return 0;
}
