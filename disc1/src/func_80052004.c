/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gStatusFlags;
extern s32 gStopFlags;
extern s8 St_type;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;

s32 func_80052004(void) {
    gDoorDemoFlg = 1;
    St_type = 0;
    gStopFlagsBak = gStopFlags;
    gStatusFlags |= 0x8000;
    return 0;
}
