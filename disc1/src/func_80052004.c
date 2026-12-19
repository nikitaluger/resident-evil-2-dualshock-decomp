/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gStatusFlags;
extern s32 gStopFlags;
extern s8 St_type;
extern s8 D_800DF348;
extern s32 D_800DF38C;

s32 func_80052004(void) {
    D_800DF348 = 1;
    St_type = 0;
    D_800DF38C = gStopFlags;
    gStatusFlags |= 0x8000;
    return 0;
}
