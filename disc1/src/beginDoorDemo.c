/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gGameStatusFlags;
extern s32 gStopFlags;
extern s8 St_type;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;

/**
 * Starts a door demo/transition: backs up the current stop flags, raises the door-demo flag, clears
 * St_type and sets bit 0x8000 in the global status flags. Always returns 0.
 */
s32 beginDoorDemo(void) {
    gDoorDemoFlg = 1;
    St_type = 0;
    gStopFlagsBak = gStopFlags;
    gGameStatusFlags |= 0x8000;
    return 0;
}
