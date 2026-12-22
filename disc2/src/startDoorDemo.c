/* identical to func_80052004 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gGameStatusFlag;
extern s32 gSysFlags;
extern s8 gDoorDemoType;
extern s8 gDoorDemoFlag;
extern s32 gSavedSystemFlags;

/**
 * Starts the door demo sequence (type 0): marks the door demo active, saves system flags, and sets the
 * game-status door-demo bit.
 */
s32 startDoorDemo(void) {
    gDoorDemoFlag = 1;
    gDoorDemoType = 0;
    gSavedSystemFlags = gSysFlags;
    gGameStatusFlag |= 0x8000;
    return 0;
}
