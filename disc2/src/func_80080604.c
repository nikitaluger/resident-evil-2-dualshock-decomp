/* identical to func_8008064C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D7610;
extern s16 D_800DCC02;
void func_80083648(s32 arg0);

s16 func_80080604(s16 voice) {
    if (D_800D7610 == 1) {
        return -1;
    }
    D_800D7610 = 1;
    if (voice >= 0 && voice < 0x18) {
        D_800DCC02 = voice;
        func_80083648(0);
        D_800D7610 = 0;
        return 0;
    }
    D_800D7610 = 0;
    return -1;
}
