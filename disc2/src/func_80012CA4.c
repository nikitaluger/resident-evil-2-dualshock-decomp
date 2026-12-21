/* identical to func_80012CA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Partial candidate from function #21474836494 in project #5; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gStatusFlag[];
extern s8 gCdXaRtnNo[];
extern s8 D_800D52EC[];
extern s8 gCdTimeCtr[];

void func_80012CA4(void) {
    D_800D52EC[0] = 0;
    gCdXaRtnNo[0] = 0;
    gCdTimeCtr[0] = 0;
    gStatusFlag[0] &= ~0x20;
}
