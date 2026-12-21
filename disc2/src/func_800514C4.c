/* identical to sceAotItemGet in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 gSceWorkVar;
extern s16 D_800D47A6;
extern s32 gOldFatari;
extern s32 gOldUatari;

s32 func_800514C4(void) {
    gSceWorkVar = (s16) gOldFatari;
    D_800D47A6 = (s16) gOldUatari;
    return 0;
}
