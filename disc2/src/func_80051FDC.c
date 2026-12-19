/* identical to func_80052004 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800CFB90;
extern s32 D_800CFB94;
extern s8 D_800D5BB8;
extern s8 D_800DF300;
extern s32 D_800DF344;

s32 func_80051FDC(void) {
    D_800DF300 = 1;
    D_800D5BB8 = 0;
    D_800DF344 = D_800CFB94;
    D_800CFB90 |= 0x8000;
    return 0;
}
